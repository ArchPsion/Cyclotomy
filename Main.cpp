// Custom Libraries
#include "HexErudite.hpp"

int main(void)
{
	auto foo = HexPolynomial{0, 0, 0, 0, 1};
	foo.show("P");
	
	auto bar = HexPolynomial{ 9, 0, -1 };
	bar.show("Q");
	
	const auto hey = foo/bar;
	hey.show("R");
	
	const auto hoy = foo%bar;
	hoy.show("S");
	
	/*
	 *	To know the nth Cyclotomic polynomial, you must first get the prime decomposition of n.
	 *	If n is a prime number, then
	 *
	 *				Φ_n(x) = 1 + x + x² + . . . + x^(n-1)
	 *
	 *	Else if n = 2k is even, then:
	 *
	 *				Φ_n(x) = Φ_k(x²) if k is also even
	 *
	 *					OR
	 *
	 *				Φ_n(x) = Φ_k(-x) if k is odd
	 *
	 *	So the only cyclotomic polynomials that you need are the odd ones.
	 *	Now, if n is odd, we note r its radical and q the integer such that n = rq, then:
	 *
	 *					Φ_n(x) = Φ_r(x^q)
	 *
	 *	So the only cyclotomic polynomials that you -really- need are those coming from odd
	 *	radicals. These are the integers that are the product of odd prime numbers, BUT each
	 *	prime number appearing in the decomposition with a multiplicity of 1 exactly.
	 *
	 * 	HexErudite::showCyclotomicHubs prints only those cyclotomic polynomials. If you want
	 *	a cyclotomic polynomial that is not coming from a radical, like 1000, then just use
	 *
	 *			HexErudite::getCyclotomicPolynomial(1000u).show();
	 */	
	
	auto eru = HexErudite();
	eru.showCyclotomicHubs(12'000u);
	
	return 0;
}
