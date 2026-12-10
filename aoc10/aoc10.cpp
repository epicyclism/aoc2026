#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <queue>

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

struct step_t
{
	std::vector<int16_t> robots_;
	int steps_;
	int mx_dist_;
	step_t(auto const& r, int s, int m) : robots_(r), steps_(s), mx_dist_(m)
	{}
};

bool operator<(step_t const& l, step_t const& r)
{
	return r.mx_dist_ < l.mx_dist_;
}

int max_dist(auto const& robots, auto const& dists)
{
	int mx_dist = dists[0][robots[0]];
	for(int n = 1; n < robots.size(); ++n)
	{
		auto d = dists[n][robots[n]];
		if(d == -1)
			fmt::println("tilt");
		if(d > mx_dist)
			mx_dist = d;
	}
	return mx_dist;
}

step_t create_step(auto const& prev_step, int16_t move, auto const& g, auto const& dists)
{
	step_t st(prev_step);
	for(auto& r: st.robots_)
	{
		if(g.can_do(r + move))
			r = r + move;
	}
	++st.steps_;
	st.mx_dist_ = max_dist(st.robots_, dists) + st.steps_;

	return st;
}

int64_t proc_graph2(auto const& v, size_t stride)
{
	auto robots = find(v, '@');
	auto shelters = find(v, 'S');
	std::vector<std::vector<int>> s_d;
	grid_direct_border g(v, stride, [&](auto p){ return v[p] == '.' || v[p] == 'S' || v[p] == '@'; });
	for (auto S : shelters)
		s_d.emplace_back(bfs(g, S));
	std::map<std::vector<int16_t>, int> cache;
	std::priority_queue<step_t> pq;
	int rt = 65536;
	cache.emplace(robots, 0);
	pq.emplace(robots, 0, max_dist(robots, s_d));
	while(!pq.empty())
	{
		auto st = pq.top();
		pq.pop();
		if(st.robots_ == shelters)
		{
			if(st.steps_ < rt)
				rt = st.steps_;
		}
		else
		if(st.mx_dist_ < rt)
		{
			auto stn = create_step(st, -1, g, s_d);
			if(!cache.contains(stn.robots_) || cache[stn.robots_] > stn.mx_dist_)
			{
				pq.push(stn);
				cache.emplace(stn.robots_, stn.mx_dist_);
			}
			stn = create_step(st, -g.stride(), g, s_d);
			if(!cache.contains(stn.robots_)|| cache[stn.robots_] > stn.mx_dist_)
			{
				pq.push(stn);
				cache.emplace(stn.robots_, stn.mx_dist_);
			}
			stn = create_step(st, 1, g, s_d);
			if(!cache.contains(stn.robots_)|| cache[stn.robots_] > stn.mx_dist_)
			{
				pq.push(stn);
				cache.emplace(stn.robots_, stn.mx_dist_);
			}
			stn = create_step(st, g.stride(), g, s_d);
			if(!cache.contains(stn.robots_)|| cache[stn.robots_] > stn.mx_dist_)
			{
				pq.push(stn);
				cache.emplace(stn.robots_, stn.mx_dist_);
			}
		}
	}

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