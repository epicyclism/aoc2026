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

int64_t pt2(auto const& in)
{
	timer t("p2");
	int64_t r = 0;
//	int64_t n = 199801473;
	int64_t n = 199801472;
	int64_t first = 0;
	int64_t last  = 0;
	while(n < 10000000000)
	{
		int64_t acc = n;
		for(auto& i : in)
			acc = apply(i, acc);
		if(acc == 2026)
		{
			if (first == 0)
				first = n;
			last = n;
//			fmt::println("{} = {}", n, acc);
			++r;
		}
		++n;
	}
	fmt::println("{} -> {} == {}, {}", first, last, last - first, r);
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