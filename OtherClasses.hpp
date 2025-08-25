#ifndef __ERUDITE_HPP__
#define __ERUDITE_HPP__

// Custom Libraries
#include "Using.hpp"

struct HexPrimeDivisor
{
	u32		primeNumber = 0u;
	u32		multiplicity = 1u;
	
	inline		HexPrimeDivisor(u32);
};

HexPrimeDivisor::HexPrimeDivisor(u32 p) : primeNumber(p)
{
}

struct HexDivisor
{
	u32		divisor = 1u;
	i32		mu = 1;
	
	inline		HexDivisor(u32, i32);
};

HexDivisor::HexDivisor(u32 p, i32 m) : divisor(p), mu(m)
{
}

namespace HexFunction
{
	std::string Subscript(u32 foo)
	{
		const auto str = std::to_string(foo);
		auto result = ""s;
		
		for (const auto& c : str)
		{
			switch (c)
			{
				case '0':
					result += "₀"s;
					break;
				case '1':
					result += "₁"s;
					break;
				case '2':
					result += "₂"s;
					break;
				case '3':
					result += "₃"s;
					break;
				case '4':
					result += "₄"s;
					break;
				case '5':
					result += "₅"s;
					break;
				case '6':
					result += "₆"s;
					break;
				case '7':
					result += "₇"s;
					break;
				case '8':
					result += "₈"s;
					break;
				case '9':
					result += "₉"s;
					break;
			}
		}
		
		return result;
	}

	std::string Superscript(u32 foo)
	{
		const auto str = std::to_string(foo);
		auto result = ""s;
		
		for (const auto& c : str)
		{
			switch (c)
			{
				case '0':
					result += "⁰"s;
					break;
				case '1':
					result += "¹"s;
					break;
				case '2':
					result += "²"s;
					break;
				case '3':
					result += "³"s;
					break;
				case '4':
					result += "⁴"s;
					break;
				case '5':
					result += "⁵"s;
					break;
				case '6':
					result += "⁶"s;
					break;
				case '7':
					result += "⁷"s;
					break;
				case '8':
					result += "⁸"s;
					break;
				case '9':
					result += "⁹"s;
					break;
			}
		}
		
		return result;
	}
}

#endif
