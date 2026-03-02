#include <any>
#include <chrono>
#include <cmath>
#include <complex>
#include <functional>
#include <iostream>
#include <thread>
import meta;

std::complex<double> sin1(std::complex<double> x) { return std::sin(x); }
std::complex<double> cos1(std::complex<double> x) { return std::cos(x); }
std::complex<double> tan1(std::complex<double> x) { return std::tan(x); }

double sin2(double x) { return std::sin(x); }
#if 0
int main(void) {
#if 0
  std::vector<std::function<std::complex<double>(std::complex<double>)>> functions;
  functions.push_back(sin1);
  functions.push_back(cos1);
  functions.push_back(tan1);


  std::vector<std::function<double(double)>> derivatives;
  for(const std::function<std::complex<double>(std::complex<double>)> &function : functions) {
    derivatives.push_back(derivative(function));
  }
  std::cout << derivatives[0](10) << '\n';
  std::function<double(double)> deriv2{derivative(sin2)};
  std::cout << deriv2(10) << '\n';
  std::cout << std::string(80, '=') << '\n';
  using my_types = type_list<int, double, char>;

  using result =
      fold_left<sum_size_t, 0, my_types>;
  std::cout << result::value << '\n';
#endif 
  auto deriv = derivative(sin1);
  std::cout << deriv(10) << '\n';

    using my_types = type_list<int, double, char>;

  using result =
      fold_left<sum_size_t, 0, my_types>;
  std::cout << result::value << '\n';

  return 0;
}
#endif

#if 0

template <typename T>
std::function<std::complex<double>(std::tuple<double>)> derivative1(T f, double h = 1e-10) {
  return std::function<std::complex<double>(std::tuple<double>)>{[h, f](std::tuple<double> args) {
    // std::tuple<M...> a{args};
    // std::get<0>(a) += h;
    // std::tuple<M...> b{args};
    // std::get<0>(b) -= h;
    return (f(args) - f(args)) / (2 * h);
  }};
}

#endif

#if 0
std::complex<double> sin3(std::tuple<double> x) { return std::sin(std::get<0>(x)); }


template <typename T>
struct PrintAction {
    static void work() {
        std::cout << "Action for " << typeid(T).name() << "\n";
    }
};

int main() {
  // auto f = derivative1(sin3);
  type_list<double, int, std::string> list;
  do_work<PrintAction>(list);
  return 0;
}
#endif

#if 0
int main() {
  using namespace std::chrono_literals;
  std::vector<LazyBox<int>> lazy_vector;
  for (int i = 0; i != 100; ++i) {
    LazyBox a{std::function<int()>{[i]() {
      int j{};
      for (; j != i; ++j) {
        std::this_thread::sleep_for(50ms);
      }
      return j;
    }}};
    lazy_vector.push_back(a);
  }
  std::cout << lazy_vector[50].get();
}
#endif

#if 0
int main() {
  using namespace std::chrono_literals;
  LazyVector<int> lazy_vector;
  for (int i = 0; i != 100; ++i) {
    lazy_vector.push_back(std::function<int()>{[i]() {
      int j{};
      for (; j != i; ++j) {
        std::this_thread::sleep_for(50ms);
      }
      return j;
    }});
  }
  std::cout << lazy_vector[50];
}
#endif

struct Car {
  Car() { std::cout << "Car()\n"; }
};

using Factory = type_list<Car>;

template <typename T>
concept CarFactory = requires(const T &t) { t.template create<Car>(); };

template <CarFactory T> void factory_user(const T &factory) {
  Car *car{factory.template create<Car>()};
  std::cout << "created car: " << (void *)car << '\n';
  delete car;
}

struct RedCar : public Car {
  RedCar() : Car() { std::cout << "RedCar()\n"; }
};

struct RedFactory : public Factory {
  template <typename E> [[nodiscard]] E *create() const {
    return Factory::create<E>();
  }

  template <> [[nodiscard]] Car *create<Car>() const { return new RedCar; }
};

void test_exp() { std::cout << "exp1(50): " << exp1<70>(50) << '\n'; }

template <unsigned n>
std::enable_if<(n == 0), void>::type test_exp1(double x) {}

template <unsigned n> std::enable_if<(n != 0), void>::type test_exp1(double x) {
  std::cout << n << ':' << std::abs(std::exp(x) - exp1<n>(x)) << '\n';
  test_exp1<n - 1>(x);
}

void test_exp_() {
  for (int i = 100; i != 110; ++i) {
    std::cout << i << ':' << std::abs(std::exp(i) - exp_(i)) << '\n';
  }
}
int main1() {
  std::cout.precision(15);
  std::cout << "f: " << factorial<20>() << '\n';
  // test_exp();
  // test_exp1<150>(100);
  test_exp_();
  // Factory f{};
  // RedFactory rf{};
  // factory_user(f);
  // factory_user(rf);
}


// int main() {
//     PatternMatcher<int> matcher;
    
//     matcher.addPattern(1, []() { std::cout << "Matched 1\n"; });
//     matcher.addPattern(2, []() { std::cout << "1123 2\n"; });
//     matcher.addPattern(3, []() { std::cout << "Matched 3\n"; });
//     matcher.addPattern([](int v) { return v < 10; }, []() { std::cout << "Matched '<10'\n"; });

//     matcher.setDefault([]() { std::cout << "No match found\n"; });
    
//     matcher.match(2);
//     matcher.match(4);
//     matcher.match(11);

//     return 0;
// }

int  main() {
  TypeMatcher<> matcher;
  matcher.push_back_pattern<int>([](std::any any) {
    std::cout << "int: " << *std::any_cast<int>(&any);
  });
    matcher.push_back_pattern<std::string>([](std::any any) {
    std::cout << "string: " << *std::any_cast<std::string>(&any);
  });
  matcher(5);
}