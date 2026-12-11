#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ranges>

#include <fmt/format.h>

#include "ctre_inc.h"
#include "timer.h"

enum act_t { ADD, SUB, ADD_LT, ADD_GT, SUB_LT, SUB_GT};

struct inst_t
{
	act_t	act_;
	int64_t	v1_;
	int64_t	v2_;
};

int64_t apply(inst_t const& i, int64_t acc)
{
	switch(i.act_)
	{
		case ADD:
			return acc + i.v1_;
		case SUB:
			return i.v1_ - acc;
		case ADD_LT:
			return acc < i.v2_ ? acc + i.v1_ : acc;
		case ADD_GT:
			return acc > i.v2_ ? acc + i.v1_ : acc;
		case SUB_LT:
			return acc < i.v2_ ? i.v1_ - acc : acc;
		case SUB_GT:
			return acc > i.v2_ ? i.v1_ - acc : acc;
		default:
			break;
	}
	return acc;
}

void print(inst_t const& i)
{
	switch(i.act_)
	{
		case ADD:
			fmt::println("acc = acc + {}", i.v1_);
			break;
		case SUB:
			fmt::println("acc = {} - acc", i.v1_);
			break;
		case ADD_LT:
			fmt::println("acc = acc + {} if acc < {}", i.v1_, i.v2_);
			break;
		case ADD_GT:
			fmt::println("acc = acc + {} if acc > {}", i.v1_, i.v2_);
			break;
		case SUB_LT:
			fmt::println("acc = {} - acc if acc < {}", i.v1_, i.v2_);
			break;
		case SUB_GT:
			fmt::println("acc = {} - acc if acc > {}", i.v1_, i.v2_);
			break;
		default:
			fmt::println("bogus instruction");
			break;
	}
}

auto get_input()
{
	std::vector<inst_t> v;
	std::string ln;
	while(std::getline(std::cin, ln))
	{
		if(auto[m, i1] = ctre::match<R"(acc = acc \+ (-?\d+))">(ln); m)
			v.emplace_back(ADD, i1.to_number<int64_t>(), 0);
		else if(auto[m, i1] = ctre::match<R"(acc = (\-?\d+) - acc)">(ln); m)
			v.emplace_back(SUB, i1.to_number<int64_t>(), 0);
		else if(auto[m, i1, i2] = ctre::match<R"(acc = acc \+ (-?\d+) if acc < (-?\d+))">(ln); m)
			v.emplace_back(ADD_LT, i1.to_number<int64_t>(), i2.to_number<int64_t>());
		else if(auto[m, i1, i2] = ctre::match<R"(acc = acc \+ (\-?\d+) if acc > (\-?\d+))">(ln); m)
			v.emplace_back(ADD_GT, i1.to_number<int64_t>(), i2.to_number<int64_t>());
		else if(auto[m, i1, i2] = ctre::match<R"(acc = (\-?\d+) - acc if acc > (\-?\d+))">(ln); m)
			v.emplace_back(SUB_GT, i1.to_number<int64_t>(), i2.to_number<int64_t>());
		else if(auto[m, i1, i2] = ctre::match<R"(acc = (\-?\d+) - acc if acc < (\-?\d+))">(ln); m)
			v.emplace_back(SUB_LT, i1.to_number<int64_t>(), i2.to_number<int64_t>());
		else
			fmt::println("invalid instruction {}", ln);
	}
	return v;
}

auto pt1(auto const& in)
{
	timer t("p1");
	int64_t acc = 2026;
	for(auto& i : in)
		acc = apply(i, acc);
	return acc;
}

struct interval_t
{
	int64_t start_;
	int64_t end_;

	auto operator<=>(this interval_t const&, interval_t const&) = default;
};

auto condense_intervals (std::vector<interval_t>& vi) 
{
    std::vector<interval_t> out;
    std::ranges::sort(vi);

	auto it = vi.begin();
	while(it != vi.end())
	{
		interval_t i(*it);
		auto nxt = it + 1;
		while(nxt != vi.end())
		{
			if((*nxt).start_ <= i.end_ + 1)
			{
				i.end_ = (*nxt).end_;
				++nxt;
			}
			else
				break;
		}
		it = nxt;
		out.emplace_back(i);
	}
	return out;
}

bool is_sub(act_t a)
{
	return a == SUB || a == SUB_LT || a == SUB_GT;
}

std::vector<interval_t> proc(auto const& acts)
{
	std::vector<interval_t> vi;
	std::vector<interval_t> vitmp;
	vi.emplace_back(2026, 2026);

	for (auto ia = acts.rbegin(); ia != acts.rend(); ++ia)
	{
		auto& in = *ia;
		for(auto& a : vi)
		{
			auto nxt_start = a.start_ - in.v1_;
			auto nxt_end = a.end_ - in.v1_;
			if(is_sub(in.act_))
			{
				nxt_start = -nxt_start;
				nxt_end = -nxt_end;
				std::swap(nxt_start, nxt_end);
			}
			switch (in.act_)
			{
			case ADD:
			case SUB:
				vitmp.emplace_back(nxt_start, nxt_end);
				break;
			case ADD_LT:
			case SUB_LT:
				if (nxt_start < in.v2_)
					vitmp.emplace_back(nxt_start, std::min(in.v2_ - 1, nxt_end));
				if (a.end_ >= in.v2_)
					vitmp.emplace_back(std::max(a.start_, in.v2_), a.end_);
				break;
			case ADD_GT:
			case SUB_GT:
				if (nxt_end > in.v2_)
					vitmp.emplace_back(std::max(in.v2_ + 1, nxt_start), nxt_end);
				if (a.start_ <= in.v2_)
					vitmp.emplace_back(a.start_, std::min(in.v2_, a.end_));
				break;
			default:
				break;
			}
		}
		vi = condense_intervals(vitmp);
		vitmp.clear();
	}
	return vi;
}

auto pt2(auto const& in)
{
	timer t("p2");
	int64_t r = 0;
	std::vector<interval_t> vi = proc(in);
	return std::accumulate(vi.begin(), vi.end(), 0LL, [](auto l, auto& r){ return l + r.end_ - r.start_ + 1;});
}

int main()
{
	auto in = get_input();
	auto p1 = pt1(in);
	auto p2 = pt2(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}