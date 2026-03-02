#include <iostream>

int gcd(const int m, const int n)
{
	return (n == 0) ? m : gcd(n, m % n);
}


template<int M, int N> struct GCD
{
	static const int gcd()
	{
		return GCD<N, M% N>::gcd();
	}
};
template<int M> struct GCD<M, 0>
{
	static const int gcd()
	{
		return M;
	}
};

int main()
{
	std::cout << "recursion: " << gcd(144, 21) << '\n';
	std::cout << "templates: " << GCD<144, 21>::gcd() << '\n';
}