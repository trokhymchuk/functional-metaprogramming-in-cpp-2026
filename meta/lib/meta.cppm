module;
#include <complex>
#include <functional>
#include <iostream>
#include <limits>
#include <string_view>
#include <utility>

export module meta;
export import :lazy;
export import :type_list;
export import :pattern_matcher;

// TODO: код і статтю ВВ
/////////////////////Derivative
template <typename T, typename E = double>
concept FunctionAcceptsComplex =
    requires(T f) { std::complex<E>{f(std::complex<E>{})}; };

export template <typename T, typename E = double>
  requires FunctionAcceptsComplex<T>
std::function<E(E)> derivative(T f, double h = 1e-10) {
  return std::function<double(double)>{
      [h, f](double x) { return f(std::complex<E>{x, h}).imag() / h; }};
}
export template <typename T, typename E = double>
std::function<E(E)> derivative(T f, double h = 1e-10) {
  return std::function<E(E)>{
      [h, f](E x) { return (f(x + h) - f(x - h)) / (2 * h); }};
}

#if 1

export template <typename T, typename E, typename... M>
std::function<E(std::tuple<M...>)> derivative1(T f, double h = 1e-10) {
  return std::function<E(std::tuple<M...>)>{[h, f](std::tuple<M...> args) {
    // std::tuple<M...> a{args};
    // std::get<0>(a) += h;
    // std::tuple<M...> b{args};
    // std::get<0>(b) -= h;
    return (f(args) - f(args)) / (2 * h);
  }};
}

#endif

///////////////////Functional
export template <typename T, typename E> auto compose(T f1, E f2) {
  return [f1, f2](auto arg) { return f1(f2(arg)); };
}

export template <typename T, typename... E> auto compose(T f, E... functions) {
  return [f, functions...](auto arg) { return f(compose(functions...)(arg)); };
}

export template <typename T, typename E> auto pipe(T f1, E f2) {
  return [f1, f2](auto arg) { return f2(f1(arg)); };
}

export template <typename T, typename... E> auto pipe(T f, E... functions) {
  return [f, functions...](auto arg) { return pipe(functions...)(f(arg)); };
}

//                   EXP
template <int n, typename T>
typename std::enable_if<(n < 0), T>::type pow(T x) {
  return 1 / pow<-n>(x);
}

template <int n, typename T>
typename std::enable_if<(n == 0), T>::type pow(T x) {
  return T{1};
}

template <int n, typename T>
typename std::enable_if<(n > 0) && !(n % 2), T>::type pow(T x);

template <int n, typename T>
typename std::enable_if<(n > 0) && (n % 2), T>::type pow(T x) {
  return x * pow<n - 1>(x);
}

template <int n, typename T>
typename std::enable_if<(n > 0) && !(n % 2), T>::type pow(T x) {
  return pow<n / 2>(x * x);
}

export template <unsigned n>
std::enable_if<(n == 0), double>::type factorial() {
  return 1;
}
export template <unsigned n> std::enable_if<(n > 0), double>::type factorial() {
  return n * factorial<n - 1>();
}

export template <unsigned n>
std::enable_if<(n == 0), double>::type exp1(double x) {
  return 1;
}

export template <unsigned n>
std::enable_if<(n != 0), double>::type exp1(double x) {
  return (pow<n>(x)) / (factorial<n>()) + exp1<n - 1>(x);
}

export constexpr double exp_(double x) {
  if (x < 0)
    return 1 / exp1<135>(x);
  else if (std::abs(x) < std::numeric_limits<double>::epsilon())
    return 1;
  else
    return exp1<135>(x);
}
