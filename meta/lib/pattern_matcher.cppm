module;

#include <any>
#include <format>
#include <functional>
#include <regex>
#include <stdexcept>
#include <string>
#include <typeindex>
#include <vector>

export module meta:pattern_matcher;

export template <typename MatcherType, typename PatternActionArgumentType = const MatcherType &,
                 typename PatternActionReturnType = void>
class PatternMatcher {

public:
  using PatternAction = std::function<PatternActionReturnType(PatternActionArgumentType)>;
  using PatternPredicate = std::function<bool(const MatcherType &)>;
  using PatternOperator = std::function<bool(const MatcherType &, const MatcherType &)>;

private:
  std::vector<std::pair<PatternPredicate, PatternAction>> patterns_;

public:
  virtual ~PatternMatcher() = default;
  PatternAction default_action = nullptr; // default action is part of public int

  void push_back_pattern(MatcherType value, PatternAction action) {
    patterns_.emplace_back(
        std::function<bool(const MatcherType &)>{[value](const MatcherType &v) { return value == v; }}, action);
  }
  void push_back_pattern(MatcherType value, PatternOperator op, PatternAction action) {
    patterns_.emplace_back(PatternPredicate{[value, op](const MatcherType &v) { return op(v, value); }}, action);
  }

  void push_back_pattern(PatternPredicate pattern, PatternAction action) { patterns_.emplace_back(pattern, action); }

  PatternActionReturnType operator()(const MatcherType &value) {
    PatternAction action;
    for (const auto &[p, a] : patterns_) {
      if (p(value)) {
        action = a;
        break;
      }
    }
    if (!action) {
      if (default_action) {
        action = default_action;

      } else {
        throw std::runtime_error{std::format("Cannot find pattern")};
      }
    }
    if constexpr (std::is_same<PatternActionReturnType, void>::value) {
      if constexpr (std::is_same<PatternActionArgumentType, void>::value) {
        action();
      } else {
        action(value);
      }
    } else {
      if constexpr (std::is_same<PatternActionArgumentType, void>::value) {
        return action();
      } else {
        return action(value);
      }
    }

    return;
  }
  PatternAction operator[](const MatcherType &value) {
    for (const auto &[pattern, action] : patterns_) {
      if (pattern(value)) {
        return action;
      }
    }
    if (default_action) {
      return default_action;
    }
    throw std::runtime_error{std::format("Cannot find pattern")};
  }
};

export template <typename PatternActionArgumentType, typename PatternActionReturnType>
class PatternMatcher<std::string, PatternActionArgumentType, PatternActionReturnType> {
public:
  using PatternAction = std::function<PatternActionReturnType(PatternActionArgumentType)>;
  using PatternPredicate = std::function<bool(const std::string &)>;
  using PatternOperator = std::function<bool(const std::string &, const std::string &)>;

private:
  std::vector<std::pair<PatternPredicate, PatternAction>> patterns_;

public:
  virtual ~PatternMatcher() = default;
  PatternAction default_action = nullptr; // default action is part of public int

  void push_back_pattern(std::string value, PatternAction action, bool regex = false) {
    if (regex) {
      patterns_.emplace_back(
          std::function<bool(const std::string &)>{
              [regex = std::regex{value}](const std::string &v) { return std::regex_match(v, regex); }},
          action);

    } else {
      patterns_.emplace_back(
          std::function<bool(const std::string &)>{[value](const std::string &v) { return value == v; }}, action);
    }
  }
  void push_back_pattern(std::string value, PatternOperator op, PatternAction action) {
    patterns_.emplace_back(PatternPredicate{[value, op](const std::string &v) { return op(v, value); }}, action);
  }

  void push_back_pattern(PatternPredicate pattern, PatternAction action) { patterns_.emplace_back(pattern, action); }

  PatternActionReturnType operator()(const std::string &value) {
    PatternAction action;
    for (const auto &[p, a] : patterns_) {
      if (p(value)) {
        action = a;
        break;
      }
    }
    if (!action) {
      if (default_action) {
        action = default_action;

      } else {
        throw std::runtime_error{std::format("Cannot find pattern")};
      }
    }

    if constexpr (std::is_same<PatternActionReturnType, void>::value) {
      if constexpr (std::is_same<PatternActionArgumentType, void>::value) {
        action();
      } else {
        action(value);
      }
    } else {
      if constexpr (std::is_same<PatternActionArgumentType, void>::value) {
        return action();
      } else {
        return action(value);
      }
    }
    return;
  }
  PatternAction operator[](const std::string &value) {
    for (const auto &[pattern, action] : patterns_) {
      if (pattern(value)) {
        return action;
      }
    }
    if (default_action) {
      return default_action;
    }
    throw std::runtime_error{std::format("Cannot find pattern")};
  }
};

export template <typename PatternActionReturnType = void, typename PatternActionArgumentType = std::any>
class TypeMatcher : public PatternMatcher<std::type_index, PatternActionArgumentType, PatternActionReturnType> {

  using Matcher = PatternMatcher<std::type_index, PatternActionArgumentType, PatternActionReturnType>;

public:
  template <typename T> void push_back_pattern(typename TypeMatcher::PatternAction action) {
    Matcher::push_back_pattern(std::type_index(typeid(T)), action);
  }
  template <typename T> PatternActionReturnType operator()() {
    if constexpr (std::is_same<PatternActionReturnType, void>::value) {
      (*this)[std::type_index(typeid(T))]();

    } else {
      return (*this)[std::type_index(typeid(T))]();
    }
  }
  template <typename T> PatternActionReturnType operator()(PatternActionArgumentType value) {
    if constexpr (std::is_same<PatternActionReturnType, void>::value) {
      Matcher::operator[](std::type_index(typeid(T)))(value);
    } else {
      return Matcher::operator[](std::type_index(typeid(T)))(value);
    }
  }
  template <typename T> PatternActionReturnType operator()(T value) {
    if constexpr (std::is_same<PatternActionReturnType, void>::value) {
      Matcher::operator[](std::type_index(typeid(T)))(PatternActionArgumentType{value});

    } else {
      return Matcher::operator[](std::type_index(typeid(T)))(PatternActionArgumentType{value});
    }
  }
#if 0
  template <typename T> typename TypeMatcher::PatternAction operator[]() {
    return PatternMatcher<std::type_index, PatternActionArgumentType, PatternActionReturnType>::operator[](
        std::type_index(typeid(T)));
  }
#endif
};