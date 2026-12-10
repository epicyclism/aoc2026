#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <numeric>
#include <ranges>

#include <fmt/format.h>
#include <fmt/ranges.h>

#include "ctre_inc.h"
#include "timer.h"
#include "graph.h"


auto get_input()
{
	std::vector<std::pair<std::vector<char>, size_t>> vv;
	std::vector<char> v;
	size_t stride;
	std::string ln;
	while(std::getline(std::cin, ln))
	{
		if(ln.empty())
		{
			vv.emplace_back(std::move(v), stride);
			v.clear();
		}
		else
		{
			stride = ln.size();
			v.append_range(ln);
		}
	}
	if(!v.empty())
		vv.emplace_back(std::move(v), stride);

	return vv;
}

std::vector<int16_t> find(auto const& v, char f)
{
	std::vector<int16_t> pts;
	for(size_t n = 0; n < v.size(); ++n)
		if(v[n] == f)
			pts.emplace_back(int16_t(n)); // we know the graphs are relatively tiny...

	return pts;
}

int64_t proc_graph1(auto const& v, size_t stride)
{
	auto robots = find(v, '@');
	auto shelters = find(v, 'S');
	grid_direct_border g(v, stride, [&](auto p){ return v[p] == '.' || v[p] == 'S';});
	int64_t rt = 0;
	for(auto r : robots)
	{
		int64_t rr = stride * stride;
		auto d = bfs(g, r);
		for(auto S: shelters)
		{
			if( d[S] > 0 && d[S] < rr)
				rr = d[S];
		}
		rt += rr;
	}
	return rt;
}

void step(auto robots, auto const& shelters, auto& cache, auto& g, int16_t move, int steps, int& result)
{
	// move the robots
	for (auto& r : robots)
		if (g.can_do(r + move))
			r += move;
	if (cache.contains(robots) && cache[robots] <= steps)
		return;
	cache[robots] = steps;
	if (robots == shelters)
	{
		if(steps < result)
			result = steps;
		return;
	}

	step(robots, shelters, cache, g, -1, steps + 1, result);
	step(robots, shelters, cache, g, -g.stride(), steps + 1, result);
	step(robots, shelters, cache, g, 1, steps + 1, result);
	step(robots, shelters, cache, g, g.stride(), steps + 1, result);
	fmt::println("{}", steps);
}

int64_t proc_graph2a(auto const& v, size_t stride)
{
	auto robots = find(v, '@');
	auto shelters = find(v, 'S');
	grid_direct_border g(v, stride, [&](auto p){ return v[p] == '.' || v[p] == 'S';});
	std::map<std::vector<int16_t>, int> cache;
	int rt = 65536;
	cache.emplace(robots, 0);
	// try each next step
	step(robots, shelters, cache, g, -1, 1, rt);
	step(robots, shelters, cache, g, -g.stride(), 1, rt);
	step(robots, shelters, cache, g, 1, 1, rt);
	step(robots, shelters, cache, g, g.stride(), 1, rt);
	return rt;
}

void step2(auto robots, auto const& shelters, auto& cache, auto& g, int16_t move, int steps, int& result)
{
	// move the robots
	for (auto& r : robots)
		if (g.can_do(r + move))
			r += move;
	if (cache.contains(robots) && cache[robots] <= steps)
		return;
	cache[robots] = steps;
	if (robots == shelters)
	{
		if (steps < result)
			result = steps;
		return;
	}
	step2(robots, shelters, cache, g, -1, steps + 1, result);
	step2(robots, shelters, cache, g, -g.stride(), steps + 1, result);
	step2(robots, shelters, cache, g, 1, steps + 1, result);
	step2(robots, shelters, cache, g, g.stride(), steps + 1, result);
}

int64_t proc_graph2(auto const& v, size_t stride)
{
	auto robots = find(v, '@');
	auto shelters = find(v, 'S');
	grid_direct_border g(v, stride, [&](auto p) { return v[p] == '.' || v[p] == 'S'; });
	std::map<std::vector<int16_t>, int> cache;
	int rt = 65536;
	// try each next step
	step2(robots, shelters, cache, g, 0, 0, rt);

	return rt;
}

int64_t pt1(auto const& in)
{
	timer t("p1");
	int64_t r = 1;
	for(auto& g: in)
		r *= proc_graph1(g.first, g.second);
	return r;
}

int64_t pt2(auto const& in)
{
	timer t("p2");
	int64_t r = 1;
	for(auto& g: in)
		r *= proc_graph2(g.first, g.second);
	return r;
}

int main()
{
	auto in = get_input();
	auto p1 = pt1(in); 
	auto p2 = pt2(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}
