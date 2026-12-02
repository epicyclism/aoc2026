#include <iostream>
#include <string>
#include <algorithm>
#include <numeric>
#include <ranges>
#include <vector>
#include <array>
#include <fmt/format.h>

#include "ctre_inc.h"
#include "timer.h"

auto get_input()
{
	std::vector<int> v;
	std::string ln;
	while(std::getline(std::cin, ln))
	{
		v.resize(ln.size());
		std::transform(ln.begin(), ln.end(), v.begin(), [](char c) {
			switch(c)
			{
				case 'r': return 0;
				case 'o': return 1;
				case 'y': return 2;
				case 'g': return 3;
				case 'b': return 4;
				case 'v': return 5;
				default:
					fmt::print(stderr, "Unknown colour: {}\n", c);
					break;
			}
			return -1;
		});
	}
	return v;
}

int pt1(auto const& in)
{
	timer t("p1");
	int pos = 0;
	int cnt = 0;
	for(auto x: in)
	{
		if(x == pos)
			cnt += 6;
		cnt += (x + 6 - pos) % 6;
		pos = x;
	}
	return cnt;
}

int pt2(auto const& in)
{
	timer t("p2");
	std::array<int, 6> v;
	v.fill(0);
	for(auto x: in)
		++v[x];
	int pos = 0;
	int cnt = 0;
	while(std::ranges::any_of(v, [](auto x) { return x > 0; }))
	{
		for(int d = 6; d > 0; --d)
		{
			int p = (pos + d) % 6;
			if(v[p] > 0)
			{
				cnt += d;
				--v[p];
				pos = p;
				break;
			}
		}
	}
	return cnt;
}

int main()
{
	auto in = get_input();
	auto p1 = pt1(in);
	auto p2 = pt2(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}
