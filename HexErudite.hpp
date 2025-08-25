#ifndef __HexErudite_HPP__
#define __HexErudite_HPP__

// Standard Libraries
#include <cmath>

// Custom Libraries
#include "OtherClasses.hpp"
#include "HexPolynomial.hpp"

class HexErudite
{
	private:
		
		const std::vector<u32>			spots = { 1u, 7u, 11u, 13u, 17u, 19u, 23u, 29u };
		std::vector<u32>			primeNumbers = { 2u, 3u, 5u, 7u, 11u, 13u, 17u, 19u, 23u, 29u };
		u32					limit = 1u;
		
		std::vector<HexDivisor>			listOfOddMoebiusDivisors(const std::vector<HexPrimeDivisor>&);
		std::vector<HexPrimeDivisor>		listOfPrimeDivisors(u32);
		HexPolynomial<i32>			quotient(const std::vector<HexPrimeDivisor>&);
	
	public:
		
		HexPolynomial<i32>			getCyclotomicPolynomial(u32);
		void					lookForPrimeNumbersUntil(u32);
		void					showCyclotomicHubs(u32);
};

HexPolynomial<i32> HexErudite::getCyclotomicPolynomial(u32 nb)
{
	switch (nb)
	{
		case 0u:
			return HexPolynomial<i32>{ 1 };
		
		case 1u:
			return HexPolynomial<i32>{-1, 1};
		
		default:
			break;
	}
	
	const auto primeDivisors = HexErudite::listOfPrimeDivisors(nb);
	
	if (primeDivisors.size() < 2u)
	{
		const auto primeNumber = primeDivisors[0u].primeNumber;
		return HexPolynomial<i32>::Ones(primeNumber - 1u).composedWithPower(nb/primeNumber);
	}
	
	auto radical = 1u;
	
	for (const auto& prdv : primeDivisors)
		radical *= prdv.primeNumber;
	
	const auto bestPhi = HexErudite::quotient(primeDivisors);
	return (radical % 2u == 0u ? bestPhi.composedWithMinus() : bestPhi).composedWithPower(nb/radical);
}

std::vector<HexDivisor> HexErudite::listOfOddMoebiusDivisors(const std::vector<HexPrimeDivisor>& vect)
{	
	if (vect.empty())
		return {};	
	
	const auto twoIsThere = (vect[0u].primeNumber == 2u);
	const auto numberOfOddDivisors = (twoIsThere ? (1u << (vect.size() - 1u)) : (1u << vect.size()));
	
	std::vector<HexDivisor> foo;
	foo.reserve(numberOfOddDivisors);
	foo.emplace_back(1u, 1);
	
	for (const auto& prdv : vect)
	{
		if (prdv.primeNumber == 2u)
			continue;
		
		const auto formerSize = foo.size();
		
		for (auto i = 0u; i < formerSize; ++i)
			foo.emplace_back(foo[i].divisor*prdv.primeNumber, -foo[i].mu);
	}
	
	return foo;
}

std::vector<HexPrimeDivisor> HexErudite::listOfPrimeDivisors(u32 nb)
{
	if (nb < 2u)
		return { };
	
	const auto newLimit = nb/30u + 1u;
	
	if (newLimit > HexErudite::limit)
		HexErudite::lookForPrimeNumbersUntil(nb);
	
	auto root = static_cast<u32>(std::sqrt(nb));
	std::vector<HexPrimeDivisor> foo;
	
	for (auto it = HexErudite::primeNumbers.cbegin(); (*it) <= root; ++it)
	{
		if (nb % (*it) == 0u)
		{
			nb /= *it;
			foo.emplace_back(*it);
			
			while (nb % (*it) == 0u)
			{
				++(foo.back().multiplicity);
				nb /= *it;
			}
			
			root = static_cast<u32>(std::sqrt(nb));
		}
	}
	
	if (nb != 1u)
		foo.emplace_back(nb);
	
	return foo;
}

void HexErudite::lookForPrimeNumbersUntil(u32 nb)
{
	const auto newLimit = nb/30u + 1u;
	
	if (newLimit <= HexErudite::limit)
		return;
		
	HexErudite::limit = newLimit;
	
	for (auto i = 1u; i < newLimit; ++i)
	{
		for (const auto& add : HexErudite::spots)
		{
			const auto test = 30*i + add;
			const auto root = static_cast<u32>(std::sqrt(test));
			auto isPrime = true;
			
			for (auto it = primeNumbers.cbegin() + 3u; (*it) <= root ; ++it)
			{
				if (test % (*it) == 0u)
				{
					isPrime = false;
					break;
				}
			}
			
			if (isPrime)
				HexErudite::primeNumbers.push_back(test);
		}
	}
}

HexPolynomial<i32> HexErudite::quotient(const std::vector<HexPrimeDivisor>& primeDivisors)
{
	const auto divisors = HexErudite::listOfOddMoebiusDivisors(primeDivisors);
	const auto finalMu = divisors.back().mu;
	
	const auto generic = HexPolynomial<i32>{ -1, 1 };
	auto numerator = HexPolynomial<i32>{ 1 };
	auto denominator = HexPolynomial<i32>{ 1 };
	
	for (const auto& dv : divisors)
	{
		const auto mu = dv.mu*finalMu;
		
		if (mu > 0)
			numerator = numerator*generic.composedWithPower(dv.divisor);
		else if (mu < 0)
			denominator = denominator*generic.composedWithPower(dv.divisor);
	}
	
	return numerator/denominator;
}

void HexErudite::showCyclotomicHubs(u32 nb)
{
	if (nb < 2u)
		return;
	
	const auto newLimit = nb/30u + 1u;
	
	if (newLimit > HexErudite::limit)
		HexErudite::lookForPrimeNumbersUntil(nb);
	
	const auto root = static_cast<u32>(std::sqrt(nb));
	std::vector<u32> evilDivisors = { 2u };
	
	for (auto it = HexErudite::primeNumbers.cbegin() + 1u; *it <= root; ++it)
		evilDivisors.push_back((*it)*(*it));
	
	auto itp = HexErudite::primeNumbers.cbegin();
	
	for (auto i = 2u; i <= nb; ++i)
	{
		if (i == *itp)
		{
			++itp;
			continue;
		}
		
		auto goodToGo = true;
		
		for (const auto& edv : evilDivisors)
		{
			if (i % edv == 0u)
			{
				goodToGo = false;
				break;
			}
		}
		
		if (goodToGo)
			HexErudite::getCyclotomicPolynomial(i).show("Φ"s + HexFunction::Subscript(i));
	}
}

#endif
