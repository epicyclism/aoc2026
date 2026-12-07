#include <iostream>
#include <string>
#include <vector>
#include <map>

#include <fmt/format.h>
#include <fmt/ranges.h>

#if defined (USE_Z3)
#include <z3++.h>
#endif

#include "ctre_inc.h"
#include "timer.h"

enum ACT { AT, FROM, BETWEEN};

struct action_t
{
	std::string id_;
	std::string id2_;
	std::string id3_;
	ACT act_;
	int x_;
	int y_;
};

auto get_input()
{
	std::vector<action_t> v;
	std::string ln;
	while(std::getline(std::cin, ln))
	{
		if(auto[m, id, x, y] = ctre::match<R"((\w+) is at (\d+),(\d+))">(ln); m)
		{
			v.emplace_back(id.to_string(), "", "", AT, x.to_number<int>(), y.to_number<int>());
		}
		else
		if(auto[m, id, x, y, id2] = ctre::match<R"((\w+) is (.\d*),(.\d*) from (\w+))">(ln); m)
		{
			// FFS
			auto xx = x.to_view();
			if(xx[0] == '+')
				xx.remove_prefix(1);
			auto yy = y.to_view();
			if(yy[0] == '+')
				yy.remove_prefix(1);
			v.emplace_back(id.to_string(), id2.to_string(), "", FROM, sv_to_int(xx), sv_to_int(yy));
		}
		else
		if(auto[m, id, id2, id3] = ctre::match<R"((\w+) is between (\w+) and (\w+))">(ln); m)
		{
			v.emplace_back(id.to_string(), id2.to_string(), id3.to_string(), BETWEEN, 0, 0);
		}
		else
			fmt::println("PARSE fail : {}", ln);
	}
	return v;
}

#if defined(USE_Z3)
// after a Python solution found on the Reddit Solutions thread.
// 
auto pt12(auto const& in)
{
	timer t("p12");
	std::pair<std::pair<int, int>, std::pair<int, int>> r;
	z3::context ctx;
	z3::solver solver(ctx);
	
	std::map<std::string, std::pair<z3::expr, z3::expr>> mp;
	auto get_for = [&](std::string const& id)
	{
		if(!mp.contains(id))
			mp.emplace(id, std::make_pair(ctx.real_const((id + "_x").c_str()), ctx.real_const((id + "_y").c_str())));
		return mp.at(id);
	};
	for(auto& a: in)
	{
		switch(a.act_)
		{
			case AT:
				{
					auto const& id = get_for(a.id_);
					solver.add(id.first == a.x_);
					solver.add(id.second == a.y_);
				}
				break;
			case FROM:
				{
					auto const& id   = get_for(a.id_);
					auto const& id2 = get_for(a.id2_);
					solver.add(id.first == id2.first + a.x_);
					solver.add(id.second == id2.second + a.y_);
				}
			break;
			case BETWEEN:
				{
					auto const& id  = get_for(a.id_);
					auto const& id2 = get_for(a.id2_);
					auto const& id3 = get_for(a.id3_);
					solver.add(id.first == (id2.first + id3.first) / 2);
					solver.add(id.second == (id2.second + id3.second) / 2);
				}
				break;
			default:
				break;
		}
	}
	solver.check();
	auto model = solver.get_model();
	auto p1 = get_for("SHOVEL");
	auto p2 = get_for("X");
	r.first.first = model.eval(p1.first).as_int64();
	r.first.second = model.eval(p1.second).as_int64();
	r.second.first = model.eval(p2.first).as_int64();
	r.second.second = model.eval(p2.second).as_int64();
	return r;
}
#else
auto pt12(auto const& in)
{
	std::pair<std::pair<int, int>, std::pair<int, int>> r;
	fmt::println("This solution requires Z3");
	return r;
}
#endif

int main()
{
	auto in = get_input();
	auto p12 = pt12(in);
	fmt::println("pt1 = {}", p12.first);
	fmt::println("pt2 = {}", p12.second);
}
