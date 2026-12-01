#include <iostream>
#include <string>
#include <algorithm>
#include <numeric>
#include <ranges>
#include <vector>

#include <fmt/format.h>

#include "ctre_inc.h"
#include "timer.h"

auto get_input()
{
	std::vector<int> v;
	std::string ln;
	while(std::getline(std::cin, ln))
	{
		v.emplace_back(s_to_t<int>(ln));
	}
	return v;
}

std::pair<int, int> pt12(auto const& in)
{
	timer t("p12");
	std::vector<std::pair<int, int>> v;
	v.resize(1000);
	int n = 0;
	for(int i = 0; i < 1000; ++i)
		v[i] = std::make_pair(i, 0);
	for(auto x: in)
		++v[x].second;
	std::ranges::sort(v, std::greater{}, &std::pair<int, int>::second);
	int p1 = v[0].first * v[1].first * v[2].first;
	auto l = std::distance(v.begin(), std::ranges::find_if(v, [](auto const& a) { return a.second == 0; }));
	int p2 = v[l-3].first * v[l-2].first * v[l-1].first;
	return std::make_pair(p1, p2);
}

int main()
{
	auto in = get_input();
	auto [p1, p2] = pt12(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}
