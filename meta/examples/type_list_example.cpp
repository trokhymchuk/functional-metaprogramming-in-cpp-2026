#include <cmath>
#include <initializer_list>
#include <iostream>
#include <numbers>
#include <numeric>

#include <cmath>
#include <memory>
#include <string>
#include <vector>

import meta;

struct Figure {
protected:
  std::vector<double> sides_;

  Figure(std::initializer_list<double> il) : sides_{il} {}

  [[nodiscard]] const std::vector<double> &sides() const noexcept { return sides_; }

public:
  [[nodiscard]] virtual std::string name() const = 0;
  [[nodiscard]] virtual double S() const noexcept = 0;
  [[nodiscard]] virtual double P() const noexcept {
    return std::accumulate(sides().begin(), sides().end(), 0.);
  }

  virtual void draw() const {
    std::cout << name() << ':';
    for (double side : sides())
      std::cout << ' ' << side;

    std::cout << "\n\tS: " << S() << "\n\tP: " << P() << '\n';
  }

  virtual ~Figure() = default;
};

template <typename T> class RedColor : public T {
public:
  using T::T;

  [[nodiscard]] std::string name() const override {
    return "Red " + T::name();
  }
};


class Triangle : public Figure {
public:
  Triangle(double a, double b, double c) : Figure{a, b, c} {}

  [[nodiscard]] std::string name() const override { return "Triangle"; }

  [[nodiscard]] double a() const noexcept { return sides()[0]; }
  [[nodiscard]] double b() const noexcept { return sides()[1]; }
  [[nodiscard]] double c() const noexcept { return sides()[2]; }

  [[nodiscard]] double S() const noexcept override {
    double p = P() / 2.;
    return std::sqrt(p * (p - a()) * (p - b()) * (p - c()));
  }
};

class Rectangle : public Figure {
public:
  Rectangle(double a, double b) : Figure{a, b, a, b} {}

  [[nodiscard]] std::string name() const override { return "Rectangle"; }

  [[nodiscard]] double a() const noexcept { return sides()[0]; }
  [[nodiscard]] double b() const noexcept { return sides()[1]; }

  [[nodiscard]] double S() const noexcept override { return a() * b(); }
};

class Square : public Rectangle {
public:
  explicit Square(double a) : Rectangle{a, a} {}

  [[nodiscard]] std::string name() const override { return "Square"; }
};

class Circle : public Figure {
public:
  explicit Circle(double r) : Figure{r} {}

  [[nodiscard]] std::string name() const override { return "Circle"; }

  [[nodiscard]] double r() const noexcept { return sides()[0]; }

  [[nodiscard]] double P() const noexcept override { return 2 * std::numbers::pi * r(); }

  [[nodiscard]] double S() const noexcept override { return std::numbers::pi * std::pow(r(), 2); }
};

class Trapezium : public Figure {
public:
  Trapezium(double a, double b, double c, double d) : Figure{a, b, c, d} {}

  [[nodiscard]] std::string name() const override { return "Trapezium"; }

  [[nodiscard]] double a() const noexcept { return sides()[0]; }
  [[nodiscard]] double b() const noexcept { return sides()[1]; }
  [[nodiscard]] double c() const noexcept { return sides()[2]; }
  [[nodiscard]] double d() const noexcept { return sides()[3]; }

  [[nodiscard]] double S() const noexcept override {
    return ((a() + b()) / 2) *
           std::sqrt(std::pow(c(), 2) -
                     std::pow((std::pow(a() - b(), 2) + std::pow(c(), 2) - std::pow(d(), 2)) / (2 * (a() - b())), 2));
  }
};

using RedTriangle = RedColor<Triangle>;
using RedRectangle = RedColor<Rectangle>;
using RedSquare = RedColor<Square>;
using RedCircle = RedColor<Circle>;
using RedTrapezium = RedColor<Trapezium>;

template <typename T>
concept FigureFactory = requires(const T &t) {
  t.template create<Triangle>(double{}, double{}, double{});
  t.template create<Rectangle>(double{}, double{});
  t.template create<Trapezium>(double{}, double{}, double{}, double{});
  t.template create<Circle>(double{});
  t.template create<Square>(double{});
};

template <FigureFactory T> void consumer(const T &factory) {
  auto read_double = [](const char *prompt) -> double {
    double v{};
    for (;;) {
      std::cout << prompt;
      if (std::cin >> v)
        return v;
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "  !  Please enter a valid number.\n";
    }
  };

  auto unknown_shape = []() { std::cout << "  !  Unknown shape name. Try again.\n\n"; };

  while (true) {
    std::unique_ptr<Figure> f{};
    std::cout << "Enter shape (triangle, rectangle, trapezium, "
                 "circle, square) or 'exit': ";

    std::string input;
    if (!(std::cin >> input))
      break;

    if (input == "triangle") {
      double a, b, c;
      do {
        a = read_double("  a = ");
        b = read_double("  b = ");
        c = read_double("  c = ");
        if (a > 0 && b > 0 && c > 0 && a + b > c && a + c > b && b + c > a)
          break;
        std::cout << "  !  Violates triangle inequality. Re-enter.\n";
      } while (true);

      f.reset(factory.template create<Triangle>(a, b, c));
    }
    else if (input == "rectangle") {
      double a = read_double("  a = ");
      double b = read_double("  b = ");
      if (a <= 0 || b <= 0) {
        std::cout << "  !  Sides must be positive.\n\n";
        continue;
      }
      f.reset(factory.template create<Rectangle>(a, b));
    }
    else if (input == "trapezium") {
      double a = read_double("  a = ");
      double b = read_double("  b = ");
      double c = read_double("  c = ");
      double d = read_double("  d = ");

      if (a <= 0 || b <= 0 || c <= 0 || d <= 0 || std::abs(a - b) >= c + d)
      {
        std::cout << "  !  Impossible trapezium. Re-enter.\n\n";
        continue;
      }
      f.reset(factory.template create<Trapezium>(a, b, c, d));
    }
    else if (input == "circle") {
      double r = read_double("  r = ");
      if (r <= 0) {
        std::cout << "  !  Radius must be positive.\n\n";
        continue;
      }
      f.reset(factory.template create<Circle>(r));
    }
    else if (input == "square") {
      double a = read_double("  a = ");
      if (a <= 0) {
        std::cout << "  !  Side must be positive.\n\n";
        continue;
      }
      f.reset(factory.template create<Square>(a));
    }
    else if (input == "exit") {
      std::cout << "Bye-bye!\n";
      break;
    } else {
      unknown_shape();
      continue;
    }

    std::cout << "\nCreated:\n";
    f->draw();
    std::cout << '\n';
  }
}

struct RedFactory {
  template <typename T, typename... E> T *create(E... args) const { return new T(args...); }
  template <> Triangle *create<Triangle>(double x, double y, double z) const { return new RedTriangle(x, y, z); }
  template <> Rectangle *create<Rectangle>(double x, double y) const { return new RedRectangle(x, y); }
  template <> Trapezium *create<Trapezium>(double x, double y, double z, double m) const {
    return new RedTrapezium(x, y, z, m);
  }
  template <> Circle *create<Circle>(double x) const { return new RedCircle(x); }
  template <> Square *create<Square>(double x) const { return new RedSquare(x); }
};

int main_type_list() {
  type_list<Triangle, Rectangle, Trapezium, Circle, Square> factory{};
  RedFactory redFactory;
#if 1
    consumer(factory);
#else
  consumer(redFactory);
#endif
  return 0;
}
