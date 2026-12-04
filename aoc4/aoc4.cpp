#include <iostream>
#include <string>
#include <vector>

#include <fmt/format.h>

#include "timer.h"

auto get_input()
{
	std::vector<std::string> v;
	std::string ln;
	while (std::getline(std::cin, ln))
		v.emplace_back(std::move(ln));
	return v;
}

inline bool matches(char a, char b)
{
	return  a == b || a == '?' || b == '?';
}

auto concat(auto const& in)
{
	std::string rv;
	for (auto const& e : in)
		rv.append(e);
	return rv;
}

bool test(auto const& expression, int ch, int rv)
{
	size_t eb = ch;
	size_t en = ch + rv;
	char c = '?';
	while (en < expression.size())
	{
		if (c == '?' && expression[eb] != '?')
			c = expression[eb];
		if (!matches(c, expression[en]))
			return false;
		eb += rv;
		en += rv;
	}
	return true;
}

int build(auto const& expression)
{
	int rv = 1;
	while (rv < expression.size())
	{
		for (auto ch = 0; ch < rv; ++ch)
		{
			// check that all chars at ch, ch + rv, ch + 2*rv... are equal or wildcard
			if (!test(expression, ch, rv))
				goto more;
		}
		break;
more:
		++rv;
	}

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

int pt2(auto const& in)
{
	timer t("p2");
	auto bb = concat(in);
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
