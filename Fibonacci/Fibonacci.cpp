#include <iostream>

#if 0
template<int n> struct Fibonacci
{
	static consteval int fib()
	{
		return Fibonacci<n - 1>::fib() + Fibonacci<n - 2>::fib();
	}

};

template<> struct Fibonacci<1>
{
	static consteval int fib()
	{
		return 1;
	}
};

template<> struct Fibonacci<0>
{
	static consteval int fib()
	{
		return 0;
	}
};

int main() {
    std::cout << "Fibonacci(5): ";
    std::cout << Fibonacci<5>::fib() << '\n';
}
#else
template<int n>
struct Fibonacci
{
    static constexpr std::size_t value
    { Fibonacci<n - 1>::fib() + Fibonacci<n - 2>::fib() };
    static consteval std::size_t fib()
    {
        return value;
    }
};
template<>
struct Fibonacci<1>
{
    static constexpr std::size_t value{ 1 };
    static consteval std::size_t fib()
    {
        return value;
    }
};
template<>
struct Fibonacci<0>
{
    static constexpr std::size_t value{ 0 };
    static consteval std::size_t fib()
    {
        return value;
    }
};

int main() {
    std::cout << "Fibonacci(80): ";
    std::cout << Fibonacci<80>::fib() << '\n';
}
#endif

