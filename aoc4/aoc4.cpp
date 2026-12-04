#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ranges>

#include <fmt/format.h>
#include <fmt/ranges.h>

#include "ctre_inc.h"
#include "timer.h"

auto get_input()
{
	std::vector<std::vector<uint8_t>> v;
	std::string ln;
	while (std::getline(std::cin, ln))
	{
		v.emplace_back((std::vector<uint8_t>(ln.size())));
		std::transform(ln.begin(), ln.end(), v.back().begin(), [](char c) {
			switch (c)
			{
			case 'r': return 0;
			case 'o': return 1;
			case 'y': return 2;
			case 'g': return 3;
			case 'b': return 4;
			case 'v': return 5;
			case '?': return 0xf;
			default:
				fmt::print(stderr, "Unknown colour: {}\n", c);
				break;
			}
			return -1;
			});
	}
	return v;
}

inline auto inc(auto& v, auto it)
{
	++it;
	if (it == v.end())
		it = v.begin();
	return it;
}

inline bool matches(uint8_t a, uint8_t b)
{
	return a == 0xf || a == b;
}

// tests whether val fits the pattern
//
bool test(auto const& expression, auto const& val)
{
	auto eb = expression.begin();
	auto vb = val.begin();
	while (eb != expression.end())
	{
		if (!matches(*eb, *vb))
			return false;
		++eb;
		vb = inc(val, vb);
	}
	return true;
}

void extend(auto const& expression, auto& val, int& rv)
{
	if (val.size() >= rv)
		return;
	if (test(expression, val) && val.size() < rv)
	{
		fmt::print(stderr, "expression = {}, val = {}\n", expression, val);
		rv = val.size();
		return;
	}
	for (uint8_t c = 0; c < 6; ++c)
	{
		val.push_back(c);
		extend(expression, val, rv);
		val.pop_back();
	}
}

int build(auto const& expression)
{
	std::vector<uint8_t> val;
	val.reserve(expression.size());
	int rv = expression.size();

	for (uint8_t c = 0; c < 6; ++c)
	{
		val.push_back(c);
		extend(expression, val, rv);
		val.pop_back();
	}
//	fmt::println("expression = {}, rv = {}", expression, rv);
	return rv;
}

int pt1(auto const& in)
{
	timer t("p1");
	int rv = 0;
	for (auto const& e : in)
		rv += build(e);
	return rv;
}

auto concat(auto const& in)
{
	std::vector<uint8_t> rv;
	for (auto const& e : in)
		rv.insert(rv.end(), e.begin(), e.end());
	return rv;
}

int pt2(auto const& in)
{
	timer t("p2");
	auto bb = concat(in);
	fmt::println("bb.size() = {}", bb.size());
	return build(bb);
}

int main()
{
	auto in = get_input();
	auto p1 = pt1(in);
	auto p2 = pt2(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}
