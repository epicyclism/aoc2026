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

using int_t = int;

struct inst_t
{
	act_t	act_;
	int_t	v1_;
	int_t	v2_;
};

int64_t apply(inst_t const& i, int_t acc)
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
			v.emplace_back(ADD, i1.to_number<int_t>(), 0);
		else if(auto[m, i1] = ctre::match<R"(acc = (\-?\d+) - acc)">(ln); m)
			v.emplace_back(SUB, i1.to_number<int_t>(), 0);
		else if(auto[m, i1, i2] = ctre::match<R"(acc = acc \+ (-?\d+) if acc < (-?\d+))">(ln); m)
			v.emplace_back(ADD_LT, i1.to_number<int_t>(), i2.to_number<int_t>());
		else if(auto[m, i1, i2] = ctre::match<R"(acc = acc \+ (\-?\d+) if acc > (\-?\d+))">(ln); m)
			v.emplace_back(ADD_GT, i1.to_number<int_t>(), i2.to_number<int_t>());
		else if(auto[m, i1, i2] = ctre::match<R"(acc = (\-?\d+) - acc if acc > (\-?\d+))">(ln); m)
			v.emplace_back(SUB_GT, i1.to_number<int_t>(), i2.to_number<int_t>());
		else if(auto[m, i1, i2] = ctre::match<R"(acc = (\-?\d+) - acc if acc < (\-?\d+))">(ln); m)
			v.emplace_back(SUB_LT, i1.to_number<int_t>(), i2.to_number<int_t>());
		else
			fmt::println("invalid instruction {}", ln);
	}
	return v;
}

auto pt1(auto const& in)
{
	timer t("p1");
	int_t acc = 2026;
	for(auto& i : in)
		acc = apply(i, acc);
	return acc;
}

struct interval_t
{
	int_t start_;
	int_t end_;
};

// the first operand may be unreasonable
//
int_t add(int_t a, int_t b)
{
	int64_t r = static_cast<int64_t>(a) + static_cast<int64_t>(b);
	if (r > std::numeric_limits<int_t>::max())
		return std::numeric_limits<int_t>::max();
	if (r < std::numeric_limits<int_t>::lowest())
		return std::numeric_limits<int_t>::lowest();
	return static_cast<int_t>(r);
}

// the second operand may be unreasonable
//
int_t sub(int64_t a, int64_t b)
{
	int64_t r = static_cast<int64_t>(a) - static_cast<int64_t>(b);
	if (r > std::numeric_limits<int_t>::max())
		return std::numeric_limits<int_t>::max();
	if (r < std::numeric_limits<int_t>::lowest())
		return std::numeric_limits<int_t>::lowest();
	return static_cast<int_t>(r);
}

std::vector<interval_t> proc(auto const& acts)
{
	std::vector<interval_t> vi;
	std::vector<interval_t> vitmp;
	vi.emplace_back(std::numeric_limits<int_t>::lowest(), std::numeric_limits<int_t>::max());

	for (auto ia = acts.begin(); ia != acts.end(); ++ia)
	{
		auto& in = *ia;
		switch (in.act_)
		{
		case ADD:
			for (auto& a : vi)
			{
				a.start_ += in.v1_;
				a.end_ = add(a.start_, in.v1_);
			}
			break;
		case SUB:
			for (auto& a : vi)
			{
				a.start_ = sub(in.v1_, a.start_);
				a.end_ = sub(in.v1_, a.end_);
			}
			break;
		case ADD_LT:
			vitmp.clear();
			for (auto& a : vi)
			{
				if (a.start_ < in.v2_)
				{
					if (a.end_ > in.v2_)
					{
						vitmp.emplace_back(add(a.start_, in.v1_), in.v2_ + in.v1_);
						vitmp.emplace_back(in.v2_, a.end_);
					}
					else
						vitmp.emplace_back(add(a.start_, in.v1_), add(a.end_, in.v1_));
				}
				else
				{
					vitmp.emplace_back(a.start_, a.end_);
				}
			}
			vi.swap(vitmp);
			break;
		case ADD_GT:
			vitmp.clear();
			for (auto& a : vi)
			{
				if (a.start_ < in.v2_)
				{
					if (a.end_ > in.v2_)
					{
						vitmp.emplace_back(a.start_, in.v2_);
						vitmp.emplace_back(in.v2_ + in.v1_, add(a.end_, in.v1_));
					}
					else
						vitmp.emplace_back(add(a.start_, in.v1_), add(a.end_, in.v1_));
				}
				else
				{
					vitmp.emplace_back(a.start_, a.end_);
				}
			}
			vi.swap(vitmp);
			break;
		case SUB_LT:
			vitmp.clear();
			for (auto& a : vi)
			{
				if (a.start_ < in.v2_)
				{
					if (a.end_ > in.v2_)
					{
						vitmp.emplace_back(sub(in.v1_, a.start_), in.v1_ - in.v2_);
						vitmp.emplace_back(in.v2_, a.end_);
					}
					else
						vitmp.emplace_back(sub(in.v1_, a.start_), sub( in.v1_, a.end_));
				}
				else
				{
					vitmp.emplace_back(a.start_, a.end_);
				}
			}
			vi.swap(vitmp);
			break;
		case SUB_GT:
			vitmp.clear();
			for (auto& a : vi)
			{
				if (a.start_ < in.v2_)
				{
					if (a.end_ > in.v2_)
					{
						vitmp.emplace_back(a.start_, in.v2_);
						vitmp.emplace_back(sub(in.v1_, in.v2_), sub(in.v1_, a.end_));
					}
					else
						vitmp.emplace_back(sub(in.v1_, a.start_), sub(in.v1_, a.end_));
				}
				else
				{
					vitmp.emplace_back(a.start_, a.end_);
				}
			}
			vi.swap(vitmp);
			break;
		default:
			break;
		}
		for (auto& i : vi)
			if (i.end_ < i.start_)
				std::swap(i.end_, i.start_);
		for (auto& interval : vi)
			fmt::print("{} -> {}, ", interval.start_, interval.end_);
		fmt::println("");
	}
	return vi;
}

auto pt2(auto const& in)
{
	timer t("p2");
	int_t r = 0;
	std::vector<interval_t> vi = proc(in);
	for (auto& interval : vi)
	{
		if(interval.start_ <= 2026 && interval.end_>= 2026)
			++r;
	}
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

// pt2 2755557626 too low
//.    9622583923