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

void print(action_t const& a)
{
	switch(a.act_)
	{
		case AT:
			fmt::println("{} is AT {} {}", a.id_, a.x_, a.y_);
			break;
		case FROM:
			fmt::println("{} is {} {} FROM {}", a.id_, a.x_, a.y_, a.id2_);
			break;
		case BETWEEN:
			fmt::println("{} is BETWEEN {} {}", a.id_, a.id2_, a.id3_);
			break;
		default:
			fmt::println("action_t TILT");
			break;
	}
}

void dump(auto const& v)
{
	for(auto& a: v)
		print(a);
}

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

void condense(std::vector<action_t> const& v, std::map<std::string, std::pair<int, int>>& mp)
{

	while(1)
	{
		auto sz = mp.size();
		for(auto& a: v)
		{
			if(!mp.contains(a.id_))
			{
				switch(a.act_)
				{
					case AT:
						mp[a.id_] = {a.x_, a.y_};
					break;
					case FROM:
						if(mp.contains(a.id2_))
						{
							auto& f = mp[a.id2_];
							mp[a.id_] = {f.first + a.x_, f.second + a.y_};
						}
					break;
					case BETWEEN:
						if(mp.contains(a.id2_) && mp.contains(a.id3_))
						{
							auto& f = mp[a.id2_];
							auto& t = mp[a.id3_];
							mp[a.id_] = {f.first + (t.first - f.first) / 2, f.second + (t.second - f.second) / 2};
						}
					break;
					default:
					break;
				}
			}
		}
		if(sz == mp.size())
			break;
	}
}

void condenseX(std::vector<action_t> const& v, std::map<std::string, std::pair<int, int>>& mp)
{
	while(!mp.contains("X"))
	{
		for(auto& a: v)
		{
			if(!mp.contains(a.id_))
			{
				switch(a.act_)
				{
					case AT:
						mp[a.id_] = {a.x_, a.y_};
					break;
					case FROM:
						if(mp.contains(a.id2_))
						{
							auto& f = mp[a.id2_];
							mp[a.id_] = {f.first + a.x_, f.second + a.y_};
						}
					break;
					case BETWEEN:
						if(mp.contains(a.id2_) && mp.contains(a.id3_))
						{
							auto& f = mp[a.id2_];
							auto& t = mp[a.id3_];
							mp[a.id_] = {f.first + (t.first - f.first) / 2, f.second + (t.second - f.second) / 2};
						}
					break;
					default:
					break;
				}
			}
		}
	}
}

auto pt1(auto const& in)
{
	timer t("p1");
	std::map<std::string, std::pair<int, int>> mp;
	condense(in, mp);

	return mp["SHOVEL"];
}

auto pt2(auto const& in)
{
	timer t("p2");
	std::map<std::string, std::pair<int, int>> mp;
	condense(in, mp);

	return mp["X"];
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
