#ifndef __POLYNOMIAL_HPP__
#define __POLYNOMIAL_HPP__

// Standard Libraries
#include <iostream>
#include <vector>

// Custom Libraries
#include "Using.hpp"

using std::string_literals::operator""s;

template<typename Type>
class HexPolynomial
{
	private:
		
		inline static HexPolynomial<Type>		OtherMultiply(const HexPolynomial<Type>&, const HexPolynomial<Type>&);
		inline static HexPolynomial<Type>		SameDegreeMultiply(const HexPolynomial<Type>&, const HexPolynomial<Type>&);
		
		std::vector<Type>				values;
		void						cleanUp(void);
	
	public:
		
		inline static HexPolynomial<Type>		Ones(u32);
		
		inline						HexPolynomial(void);
		inline						HexPolynomial(std::initializer_list<Type>&&);
		
		HexPolynomial<Type>				ascended(u32, Type = static_cast<Type>(1)) const;
		HexPolynomial<Type>				composedWithMinus(void) const;
		HexPolynomial<Type>				composedWithPower(u32) const;
		const std::vector<Type>&			getValues(void) const;
		void						show(const std::string& = "P"s) const;
		
		HexPolynomial<Type>				operator+(const HexPolynomial<Type>&) const;
		HexPolynomial<Type>				operator-(const HexPolynomial<Type>&) const;
		HexPolynomial<Type>				operator*(const HexPolynomial<Type>&) const;
		HexPolynomial<Type>				operator/(const HexPolynomial<Type>&) const;
		HexPolynomial<Type>				operator%(const HexPolynomial<Type>&) const;
		
		void						operator+=(const HexPolynomial<Type>&);
		void						operator-=(const HexPolynomial<Type>&);
};

template<typename Type>
HexPolynomial<Type>::HexPolynomial(std::initializer_list<Type>&& foo) : values(foo)
{
	HexPolynomial<Type>::cleanUp();
}

template<typename Type>
HexPolynomial<Type>::HexPolynomial(void) : values({ static_cast<Type>(0) })
{
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::Ones(u32 degree)
{
	HexPolynomial<Type> foo{ static_cast<Type>(1) };
	foo.values.reserve(degree + 1u);
	
	for (auto i = 0u; i < degree; ++i)
		foo.values.push_back(static_cast<Type>(1));
	
	return foo;
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::OtherMultiply(const HexPolynomial<Type>& lower, const HexPolynomial<Type>& upper)
{
	const auto smallerDegree = lower.values.size() - 1u;
	const auto higherDegree = upper.values.size() - 1u;
	const auto finalDegree = smallerDegree + higherDegree;
	
	HexPolynomial<Type> result;
	result.values.reserve(finalDegree + 1u);
	
	for (auto i = 0u; i <= smallerDegree; ++i)
	{
		auto it1 = lower.values.cbegin();
		auto it2 = upper.values.cbegin() + i;
		auto sum = (*it1)*(*it2);
		
		for (auto j = 0u; j < i; ++j)
		{
			++it1;
			--it2;
			sum += (*it1)*(*it2);
		}
		
		result.values.push_back(sum);
	}
	
	for (auto i = smallerDegree + 1u; i <= finalDegree - smallerDegree; ++i)
	{
		auto it1 = lower.values.cbegin();
		auto it2 = upper.values.cbegin() + i;
		auto sum = (*it1)*(*it2);
		
		for (auto j = 0u; j < smallerDegree; ++j)
		{
			++it1;
			--it2;
			sum += (*it1)*(*it2);
		}
		
		result.values.push_back(sum);
	}
	
	for (auto i = 1u; i <= smallerDegree; ++i)
	{
		auto it1 = lower.values.cbegin() + i;
		auto it2 = upper.values.cend() - 1u;
		auto sum = (*it1)*(*it2);
		
		for (auto j = 0u; j < smallerDegree - i; ++j)
		{
			++it1;
			--it2;
			sum += (*it1)*(*it2);
		}
		
		result.values.push_back(sum);
	}
	
	return result;
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::SameDegreeMultiply(const HexPolynomial<Type>& P1, const HexPolynomial<Type>& P2)
{
	const auto degree = P1.values.size() - 1u;
	const auto finalDegree = 2u*degree;
	
	HexPolynomial<Type> result;
	result.values.reserve(finalDegree + 1u);
	
	for (auto i = 0u; i <= degree; ++i)
	{
		auto it1 = P1.values.cbegin();
		auto it2 = P2.values.cbegin() + i;
		auto sum = (*it1)*(*it2);
		
		for (auto j = 0u; j < i; ++j)
		{
			++it1;
			--it2;
			sum += (*it1)*(*it2);
		}
		
		result.values.push_back(sum);
	}
	
	for (auto i = 1u; i <= degree; ++i)
	{
		auto it1 = P1.values.cbegin() + i;
		auto it2 = P2.values.cend() - 1u;
		auto sum = (*it1)*(*it2);
		
		for (auto j = 0u; j < degree - i; ++j)
		{
			++it1;
			--it2;
			sum += (*it1)*(*it2);
		}
		
		result.values.push_back(sum);
	}
	
	return result;
}

template<typename Type>
void HexPolynomial<Type>::cleanUp(void)
{
	auto crit = HexPolynomial<Type>::values.crbegin();
	auto size = HexPolynomial<Type>::values.size();
	
	while (size != 0u and *crit == static_cast<Type>(0))
	{
		--size;
		++crit;
	}
	
	HexPolynomial<Type>::values.resize(size);
	
	if (HexPolynomial<Type>::values.empty())
		HexPolynomial<Type>::values.push_back(static_cast<Type>(0));
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::operator*(const HexPolynomial<Type>& P) const
{
	if (HexPolynomial<Type>::values.size() > P.values.size())
		return HexPolynomial<Type>::OtherMultiply(P, *this);
	else if (HexPolynomial<Type>::values.size() < P.values.size())
		return HexPolynomial<Type>::OtherMultiply(*this, P);
	
	return HexPolynomial<Type>::SameDegreeMultiply(P, *this);
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::operator+(const HexPolynomial<Type>& P) const
{
	const auto& upper = (HexPolynomial<Type>::values.size() > P.values.size() ? *this : P);
	const auto& lower = (HexPolynomial<Type>::values.size() > P.values.size() ? P : *this);
	
	auto result = upper;
	auto it = result.values.begin();
	
	for (const auto& v : lower.values)
	{
		*it += v;
		++it;
	}
	
	result.cleanUp();
	return result;
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::operator-(const HexPolynomial<Type>& P) const
{
	const auto& upper = (HexPolynomial<Type>::values.size() > P.values.size() ? *this : P);
	const auto& lower = (HexPolynomial<Type>::values.size() > P.values.size() ? P : *this);
	
	auto result = upper;
	auto it = result.values.begin();
	
	for (const auto& v : lower.values)
	{
		*it -= v;
		++it;
	}
	
	result.cleanUp();
	return result;
}

template<typename Type>
void HexPolynomial<Type>::operator+=(const HexPolynomial<Type>& P)
{
	const auto end = P.values.cend();
	auto it = P.values.cbegin();
	
	for (auto& v : HexPolynomial<Type>::values)
	{
		if (it == end)
			break;
		
		v += *it;
		++it;
	}
	
	while (it != end)
	{
		HexPolynomial<Type>::values.push_back(*it);
		++it;
	}
	
	HexPolynomial<Type>::cleanUp();
}

template<typename Type>
void HexPolynomial<Type>::operator-=(const HexPolynomial<Type>& P)
{
	const auto end = P.values.cend();
	auto it = P.values.cbegin();
	
	for (auto& v : HexPolynomial<Type>::values)
	{
		if (it == end)
			break;
		
		v -= *it;
		++it;
	}
	
	while (it != end)
	{
		HexPolynomial<Type>::values.push_back(-(*it));
		++it;
	}
	
	HexPolynomial<Type>::cleanUp();
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::operator/(const HexPolynomial<Type>& P) const
{
	const auto dominantFactor = P.values.back();
	const auto pSize = P.values.size();
	
	if (HexPolynomial<Type>::values.size() < pSize)
		return HexPolynomial<Type>();
	
	const auto degreeOfQuotient = HexPolynomial<Type>::values.size() - pSize;
	
	auto result = HexPolynomial<Type>();
	result.values.resize(degreeOfQuotient + 1u);
	
	auto it = result.values.rbegin();
	auto copy = *this;
	
	while (copy.values.size() >= pSize)
	{
		const auto factor = copy.values.back()/dominantFactor;
		
		if (factor == static_cast<Type>(0))
			break;
		
		const auto oldSize = copy.values.size();
		copy -= P.ascended(oldSize - pSize, factor);
		*it = factor;
		
		const auto newSize = copy.values.size();
		it += oldSize - newSize;
	}
	
	result.cleanUp();
	return result;
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::operator%(const HexPolynomial<Type>& P) const
{
	const auto dominantFactor = P.values.back();
	const auto pSize = P.values.size();
	auto copy = *this;
	
	while (copy.values.size() >= pSize)
	{
		const auto factor = copy.values.back()/dominantFactor;
		
		if (factor == static_cast<Type>(0))
			break;
		
		const auto differenceOfDegree = copy.values.size() - pSize;
		copy -= P.ascended(differenceOfDegree, factor);
	}
	
	return copy;
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::ascended(u32 degree, Type factor) const
{
	HexPolynomial<Type> result;
	
	result.values.clear();
	result.values.reserve(HexPolynomial<Type>::values.size() + degree);
	
	for (auto i = 0u; i < degree; ++i)
		result.values.push_back(static_cast<Type>(0));
	
	for (const auto& v : HexPolynomial<Type>::values)
		result.values.push_back(v*factor);
	
	return result;
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::composedWithMinus(void) const
{
	auto copy = *this;
	auto count = 0u;
	
	for (auto& v : copy.values)
	{
		if (count % 2u != 0u)
			v = -v;
		
		++count;
	}
	
	return copy;
}

template<typename Type>
HexPolynomial<Type> HexPolynomial<Type>::composedWithPower(u32 exponent) const
{
	switch (exponent)
	{
		case 0u:
		{
			auto sum = static_cast<Type>(0);
			
			for (const auto& v : HexPolynomial<Type>::values)
				sum += v;
			
			return HexPolynomial<Type>{ sum };
		}
		
		case 1u:
			return *this;
		
		default:
			break;
	}
	
	const auto end = HexPolynomial<Type>::values.cend();
	auto result = HexPolynomial<Type>{ HexPolynomial<Type>::values[0u] };
	result.values.reserve(HexPolynomial<Type>::values.size()*exponent + 1u);
	
	for (auto it = HexPolynomial<Type>::values.cbegin() + 1u; it != end; ++it)
	{
		for (auto j = 1u; j < exponent; ++j)
			result.values.push_back(static_cast<Type>(0));
		
		result.values.push_back(*it);
	}
	
	return result;
}

template<typename Type>
const std::vector<Type>& HexPolynomial<Type>::getValues(void) const
{
	return HexPolynomial<Type>::values;
}

template<typename Type>
void HexPolynomial<Type>::show(const std::string& name) const
{
	const auto end = HexPolynomial<Type>::values.crend();
	auto degree = HexPolynomial<Type>::values.size() - 1u;
	auto str = name + "(x) = "s;
	
	for (auto it = HexPolynomial<Type>::values.crbegin(); it != end; ++it)
	{
		if (it != HexPolynomial<Type>::values.crbegin())
		{
			if (*it > 0)
				str += " + " + std::to_string(*it);
			else if (*it < 0)
				str += " - " + std::to_string(-(*it));
		}
		else
			str += std::to_string(*it);
		
		if (*it != 0 and degree != 0u)
		{
			if (*it == 1 or *it == -1)
				str.pop_back();
			
			str += 'x';
			
			if (degree != 1u)
				str += HexFunction::Superscript(degree);
		}
		
		--degree;
	}
	
	std::cout << str << std::endl;
}

#endif
