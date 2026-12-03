#include <iostream>
#include <string>
#include <optional>
#include <utility>
#include <vector>

#include <fmt/format.h>

#include "timer.h"

auto get_input()
{
	std::vector<char> v;
	int stride = 0;
	std::string ln;
	while (std::getline(std::cin, ln))
	{
		if (stride == 0)
			stride = ln.size();
		v.append_range(ln);
	}
	return std::make_pair(std::move(v), stride);
}

struct quadp_t
{
	int a_;
	int b_;
	int c_;
	int d_;
};

int x_from_p(int p, int stride)
{
	return p % stride;
}

int y_from_p(int p, int stride)
{
	return p / stride;
}

// r for rotation, represents the difference between the across and down for a given w
//
std::optional<quadp_t> check_pos_rot(std::vector<char> const& v, int stride, int p, int w, int r)
{
	quadp_t q;
	q.a_ = p;
	auto x = x_from_p(p, stride);
	auto y = y_from_p(p, stride);
	auto xd = w - r;
	auto yd = r;
	// check right, left, down.
	if (x + xd >= stride)
		return std::nullopt;
	if(x < yd)
		return std::nullopt;
	if (p + w * stride >= v.size())
		return std::nullopt;
	q.b_ = p + xd + yd * stride;
	q.c_ = p + w * stride + (xd - yd);
	q.d_ = p + xd * stride - yd;
	return q;
}

auto pt12(auto const& in)
{
	timer t("p21");
	auto& v = in.first;
	auto stride = in.second;
	int cnt1 = 0;
	int cnt2 = 0;
	for (int p = 0; p < v.size(); ++p)
	{
		if (v[p] != '#')
			continue;
		for (int w = 1; w < stride; ++w)
		{
			for (int r = 0; r < w; ++r)
			{
				auto q = check_pos_rot(v, stride, p, w, r);
				if (!q)
					continue;
				if (v[q->a_] == '#' && v[q->b_] == '#' && v[q->c_] == '#' && v[q->d_] == '#')
				{
					if (r == 0)
						cnt1++;
					cnt2++;
				}
			}
		}
	}
	return std::make_pair(cnt1, cnt2);
}

int main()
{
	auto in = get_input();
	auto [p1, p2] = pt12(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}
