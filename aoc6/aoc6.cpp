#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>
#include <numeric>
#include <ranges>
#include <optional>

#include <fmt/format.h>
#include <fmt/ranges.h>

#include "ctre_inc.h"
#include "timer.h"

struct node_t
{
	std::array<int, 4> vv_;
	bool visited_;

	node_t(){ vv_.fill(-1); visited_ = false;}
	bool contains(int v)
	{
		return std::ranges::find(vv_, v) != vv_.end();
	}
	void set(int to)
	{
		if(!contains(to))
		{
			auto i = std::ranges::find(vv_, -1);
			*i = to;
		}
	}
	void unset(int to)
	{
		auto i = std::ranges::find(vv_, to);
		if(i != vv_.end())
			*i = -1;
	}
	int size() const
	{
		return vv_.size() - std::ranges::count(vv_, -1);
	}
};
using graph_t = std::vector<node_t>;

void set(graph_t& g, int f, int t)
{
	auto m = std::max(f, t);
	if(g.size() <= m)
		g.resize(m + 1);
	g[f].set(t);
	g[t].set(f);
}

void unset(graph_t& g, int n)
{
	for(auto t : g[n].vv_)
		g[t].unset(n);
	g[n].vv_.fill(-1);
}

void populate(graph_t& g, auto const& a)
{
	for(auto t = 1; t < a.size(); ++t)
	{
		if(a[t] == -1)
			break;
		set(g, a[0], a[t]);
	}
}

auto get_input()
{
	graph_t g;
	std::string ln;
	while(std::getline(std::cin, ln))
	{
		std::array a {-1, -1, -1, -1, -1};
		int cnt = 0;
		for(auto m : ctre::search_all<R"(\d+)">(ln))
		{
			a[cnt] = m.to_number<int>();
			++cnt;
		}
		populate(g, a);
	}
	return g;
}

int pt1(auto const& g)
{
	timer t("p1");
	int cnt = 0;
	auto gg = g;
	auto gg2 = g;
	int last = 0;
	while(cnt < g.size() - 1)
	{
		for(auto n = 0; n < g.size(); ++n)
		{
			if(!gg[n].visited_ && gg[n].size() < 4)
			{
				last = n;
				for( auto t : gg[n].vv_)
					unset(gg2, t);
				gg2[n].visited_ = true;
				++cnt;
			}
		}
		gg = gg2;
	}
	return last;
}

std::array<int, 4> find_the_corners(auto const& g)
{
	std::array<int, 4> r;
	int cnt = 0;
	for(auto idx = 0; idx < g.size(); ++idx)
		if(g[idx].size() == 2)
		{
			r[cnt] = idx;
			++cnt;
		}

	return r;
}
 
auto bfs(graph_t const& g, int id_from) 
{
	std::vector<int> d(g.size(), -1);
    std::vector<bool>       visited(g.size());
    std::queue<int> q;
    q.push(id_from);
    d[id_from] = 0;
    visited[id_from] = true;
    while (!q.empty())
    {
        auto u = q.front(); q.pop();
        for (auto e : g[u].vv_)
        {
            if (e != -1 && !visited[e])
            {
                visited[e] = true;
				d[e] = d[u] + 1;
                q.push(e);
            }
        }
    }
    return d;
} 

int x_from_d(int d0, int d1)
{
	return (d0 - d1 + 40) / 2;
}

int y_from_d(int d0, int d1)
{
	return (d1 - 40 + d0) / 2;
}

std::optional<std::pair<int, int>> test(int x1, int y1, int x2, int y2, int x3, int y3, int xx, int yy)
{
	int xd = 47 - x1;
	int yd = 30 - y1;
	if(x2 + xd == 29 && y2 + yd == 59 && x3 + xd == 56 && y3 + yd == 35)
		return std::make_pair(xx + xd, yy + yd);
	return std::nullopt;
}

auto pt2(auto const& g)
{
	timer t("p2");
	auto corners = find_the_corners(g);
	auto dd = bfs(g, corners[0]);
	auto d01 = dd[1];
	auto d02 = dd[2];
	auto d03 = dd[3];
	auto d0x = dd[2026];
	dd = bfs(g, corners[1]);
	auto d11 = dd[1];
	auto d12 = dd[2];
	auto d13 = dd[3];
	auto d1x = dd[2026];
	if(auto o = test(x_from_d(d01, d11), y_from_d(d01, d11), x_from_d(d02, d12), y_from_d(d02, d12), x_from_d(d03, d13), y_from_d(d03, d13), x_from_d(d0x, d1x), y_from_d(d0x, d1x)); o)
		return o.value();
	if(auto o = test(x_from_d(d01, d11), y_from_d(d11, d01), x_from_d(d12, d02), y_from_d(d12, d02), x_from_d(d13, d03), y_from_d(d13, d03), x_from_d(d1x, d0x), y_from_d(d1x, d0x)); o)
		return o.value();
	d01 = d11;
	d02 = d12;
	d03 = d13;
	d0x = d1x;
	dd = bfs(g, corners[2]);
	d11 = dd[1];
	d12 = dd[2];
	d13 = dd[3];
	d1x = dd[2026];
	if(auto o = test(x_from_d(d01, d11), y_from_d(d01, d11), x_from_d(d02, d12), y_from_d(d02, d12), x_from_d(d03, d13), y_from_d(d03, d13), x_from_d(d0x, d1x), y_from_d(d0x, d1x)); o)
		return o.value();
	if(auto o = test(x_from_d(d01, d11), y_from_d(d11, d01), x_from_d(d12, d02), y_from_d(d12, d02), x_from_d(d13, d03), y_from_d(d13, d03), x_from_d(d1x, d0x), y_from_d(d1x, d0x)); o)
		return o.value();
	d01 = d11;
	d02 = d12;
	d03 = d13;
	d0x = d1x;
	dd = bfs(g, corners[3]);
	d11 = dd[1];
	d12 = dd[2];
	d13 = dd[3];
	d1x = dd[2026];
	if(auto o = test(x_from_d(d01, d11), y_from_d(d01, d11), x_from_d(d02, d12), y_from_d(d02, d12), x_from_d(d03, d13), y_from_d(d03, d13), x_from_d(d0x, d1x), y_from_d(d0x, d1x)); o)
		return o.value();
	if(auto o = test(x_from_d(d01, d11), y_from_d(d11, d01), x_from_d(d12, d02), y_from_d(d12, d02), x_from_d(d13, d03), y_from_d(d13, d03), x_from_d(d1x, d0x), y_from_d(d1x, d0x)); o)
		return o.value();
	d01 = d11;
	d02 = d12;
	d03 = d13;
	d0x = d1x;
	dd = bfs(g, corners[0]);
	d11 = dd[1];
	d12 = dd[2];
	d13 = dd[3];
	d1x = dd[2026];
	if(auto o = test(x_from_d(d01, d11), y_from_d(d01, d11), x_from_d(d02, d12), y_from_d(d02, d12), x_from_d(d03, d13), y_from_d(d03, d13), x_from_d(d0x, d1x), y_from_d(d0x, d1x)); o)
		return o.value();
	if(auto o = test(x_from_d(d01, d11), y_from_d(d11, d01), x_from_d(d12, d02), y_from_d(d12, d02), x_from_d(d13, d03), y_from_d(d13, d03), x_from_d(d1x, d0x), y_from_d(d1x, d0x)); o)
		return o.value();

	return std::make_pair(0, 0);
}

int main()
{
	auto in = get_input();
//	dump(in);
	auto p1 = pt1(in);
	auto p2 = pt2(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}
