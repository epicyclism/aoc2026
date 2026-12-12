#include <iostream>
#include <string>
#include <optional>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ranges>

#include <fmt/format.h>
#include <fmt/ranges.h>

#include "timer.h"
#include "graph.h"

auto get_input()
{
	std::vector<char> v;
	size_t stride = 0;
	std::string ln;
	while(std::getline(std::cin, ln))
	{
		v.append_range(ln);
		stride = ln.size();
	}
	return std::make_pair(stride, v);
}

void print (size_t stride, auto const& v)
{
	size_t p = 0;
	while(p < v.size())
	{
		std::string_view s(v.data() + p, stride);
		fmt::println("{}", s);
		p += stride;
	}
}

int64_t tile_to_value(char c)
{
	switch(c)
	{
		case '|': return 2;
		case '-': return 3;
		case 'F': return 5; 
		case '7': return 7;
		case 'L': return 11;
		case 'J': return 13;
		default:
			break;
	}
	return 0;
}

int64_t rc_to_val(size_t r, size_t c)
{
	return 1 + r + c * 1000;
}

int64_t cost(size_t stride, std::vector<char> const& v)
{
	int64_t val = 0;
	size_t r = 0;
	size_t c = 0;
	size_t p = 0;
	while(p < v.size())
	{
		val += tile_to_value(v[p]) * rc_to_val(r, c);
		++c;
		if(c == stride)
		{
			++r;
			c = 0;
		}
		++p;
	}
	return val;
}

#if 0
. is a damaged trace. A trace clearly was supposed to be here, but you can't tell what shape it needs to be.
| is a vertical trace. It connects to the tiles above and below it.
- is a horizontal trace. It connects to its left and right.
The last four types of tiles are all corner-shaped traces:
F connects to the tile below it and the tile to the right.
7 connects to the tile below it and the tile to the left.
L connects to the tile above it and the tile to the right.
J
#endif

bool from_left(char c)
{
	return c == '-' || c == 'F' || c == 'L';
}

bool from_right(char c)
{
	return c == '-' || c == '7' || c == 'J';
}

bool from_above(char c)
{
	return c == '|' || c == 'F' || c == '7';
}

bool from_below(char c)
{
	return c == '|' || c == 'L' || c == 'J';
}

// can assume we're unknown
// 				
// left, up, right, down
char find_fit(std::array<char, 4> const& ns)
{
	bool fl = from_left(ns[0]);
	bool fa = from_above(ns[1]);
	bool fr = from_right(ns[2]);
	bool fb = from_below(ns[3]);
//	fmt::print(" ({} {} {} {}) ", fl, fa, fr, fb);
	if(fl)
	{
		if(fa)
			return 'J';
		if(fr)
			return '-';
		if(fb)
			return '7';
	}
	if(fa)
	{
		if(fr)
			return 'L';
		if(fb)
			return '|';
	}
	if(fr)
	{
		if(fb)
			return 'F';
	}
	int dots = std::ranges::count(ns, '.');
	if(dots == 1)
	{
		if(ns[0] == '.')
		{
		if(fa)
			return 'J';
		if(fr)
			return '-';
		if(fb)
			return '7';			
		}
		if(ns[1] == '.')
		{
			if(fl)
				return 'J';
			if(fr)
				return 'L';
			if(fb)
				return '|';
		}
		if(ns[2] == '.')
		{
			if(fl)
				return '-';
			if(fa)
				return 'L';
			if(fb)
				return 'F';
		}
		if(ns[3] == '.')
		{
			if(fl)
				return '7';
			if(fa)
				return '|';
			if(fr)
				return 'F';
		}
	}
	if(dots == 2 && !(fl || fa || fr || fb))
	{
		if(ns[0] == '.')
		{
			if(ns[1] == '.')
				return 'J';
			if(ns[2] == '.')
				return '-';
			if(ns[3] == '.')
				return '7';
		}
		if(ns[1] == '.')
		{
			if(ns[2] == '.')
				return 'L';
			if(ns[3] == '.')
				return '|';
		}
		if(ns[2] == '.')
		{
			if(ns[3] == '.')
				return 'F';
		}
	}

	return '.';
}

char find_fit2(std::array<char, 4> const& ns)
{
	return '.';
}

bool is_connected( size_t stride, auto const& v)
{
	std::vector<bool> vb(v.size());
	grid_4_direct g(v, stride);
	int vtx = 0;
	vb[vtx] = true;
	int cnt = 0;
//	while(v[vtx] == '#')
//		++vtx;
	while(1)
	{
		++cnt;
		auto vs = g[vtx];
		int vnxt = -1;
		char l = vs[0] == -1 ? ' ' : v[vs[0]];
		char a = vs[1] == -1 ? ' ' : v[vs[1]];
		char r = vs[2] == -1 ? ' ' : v[vs[2]];
		char b = vs[3] == -1 ? ' ' : v[vs[3]];
		switch(v[vtx])
		{
			case '-':
				if( !vb[vs[0]] && (l == '-' || l == 'F' || l == 'L'))
					vnxt = vs[0];
				else
				if(!vb[vs[2]] && (r == '-' || r == 'J' || r == '7'))
					vnxt = vs[2];
				break;
			case '|':
				if( !vb[vs[1]] && (a == '|' || a == 'F' || a == '7'))
					vnxt = vs[1];
				else
				if(!vb[vs[3]] && (b == '|' || b == 'L' || b == 'J'))
					vnxt = vs[3];
				break;
			case 'F':
				if( !vb[vs[2]] && (r == '-' || r == 'J' || r == '7'))
					vnxt = vs[2];
				else
				if(!vb[vs[3]] && (b == '|' || b == 'L' || b == 'J'))
					vnxt = vs[3];
				break;
			case 'J':
				if( !vb[vs[0]] && (l == '-' || l == 'L' || l == 'F'))
					vnxt = vs[0];
				else
				if(!vb[vs[1]] && (a == '|' || a == '7' || a == 'F'))
					vnxt = vs[1];
				break;
			case 'L':
				if( !vb[vs[1]] && (a == '|' || a == '7' || a == 'F'))
					vnxt = vs[1];
				else
				if(!vb[vs[2]] && (r == '-' || r == '7' || r == 'J'))
					vnxt = vs[2];
				break;
			case '7':
				if( !vb[vs[0]] && (l == '-' || l == 'L' || l == 'F'))
					vnxt = vs[0];
				else
				if(!vb[vs[3]] && (b == '|' || b == 'J' || b == 'L'))
					vnxt = vs[3];
				break;
		}
//		fmt::println("{} -> {}", vtx, vnxt);
		if(vnxt == -1)
			return cnt == 34;
		vtx = vnxt;
		vb[vtx] = true;
	}
	return false;
}

void pt1_wkr(auto& v, auto& g)
{
	bool mod = true;
	while(mod)
	{
		mod = false;
		for(auto vt = 0; vt < g.size(); ++vt)
		{
			if(v[vt] == '.')
			{
				auto vn = g[vt];
				// left, up, right, down
				auto o = find_fit(vn);
				if(o != '.')
				{
					v[vt] = o;
					mod = true;
				}
			}
		}
	}
}

void pt2_wkr(auto& v, auto& g)
{
	bool mod = true;
	while(mod)
	{
		mod = false;
		for(auto vt = 0; vt < g.size(); ++vt)
		{
			if(v[vt] == '.')
			{
				auto vn = g[vt];
				// left, up, right, down
				auto o = find_fit2(vn);
				if(o != '.')
				{
					v[vt] = o;
					mod = true;
				}
			}
		}
	}
}

auto pt12(auto const& in)
{
	timer t("p12");
	auto[stride, v] = in;
	grid_4_contents g(v, stride);
	pt1_wkr(v, g);
	auto p1 = cost(stride, v);
	pt2_wkr(v, g);
	auto p2 = cost(stride, v);
	return std::make_pair(p1, p2);
}

int64_t pt2(auto const& in)
{
	timer t("p2");
	return 0;
}

int main()
{
	auto in = get_input();
	auto [p1, p2] = pt12(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}
