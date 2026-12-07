#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <map>
#include <set>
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
					else
					if (mp.contains(a.id_))
					{
						auto& f = mp[a.id_];
						mp[a.id2_] = { f.first - a.x_, f.second - a.y_ };
					}
				break;
				case BETWEEN:
					if(mp.contains(a.id2_) && mp.contains(a.id3_)) // id between 2 and 3
					{
						auto& f = mp[a.id2_];
						auto& t = mp[a.id3_];
						mp[a.id_] = {f.first + (t.first - f.first) / 2, f.second + (t.second - f.second) / 2};
					}
					else
					if (mp.contains(a.id_) && mp.contains(a.id2_))
					{
						auto& f = mp[a.id_];
						auto& t = mp[a.id2_];
						mp[a.id3_] = { f.first + (f.first - t.first), f.second + (f.second - t.second)};
					}
					else
					if (mp.contains(a.id_) && mp.contains(a.id3_))
					{
						auto& f = mp[a.id_];
						auto& t = mp[a.id3_];
						mp[a.id2_] = { f.first - (f.first - t.first), f.second - (f.second - t.second) };
					}
				break;
				default:
				break;
			}
		}
		if (sz == mp.size())
			break;
	}
}

void depend_wkr(std::map<std::string, std::vector<std::string>>& mmp, std::string const& val)
{
	fmt::println("{} -> {}", val, mmp[val]);
	for (auto& v : mmp[val])
		depend_wkr(mmp, v);
}

void depends(std::vector<action_t> const& v, std::map<std::string, std::pair<int, int>>& mp, std::string const& val)
{
	std::map<std::string, std::vector<std::string>> mmp;
	for (auto& a : v)
	{
		if (!a.id2_.empty())
		{
			mmp[a.id_].push_back(a.id2_);
			mmp[a.id2_].push_back(a.id_);
		}
		if (!a.id3_.empty())
		{
			mmp[a.id_].push_back(a.id3_);
			mmp[a.id3_].push_back(a.id_);
			mmp[a.id3_].push_back(a.id2_);
		}
	}
	depend_wkr(mmp, val);
}

auto pt12(auto const& in)
{
	timer t("p12");
	std::pair<std::pair<int, int>, std::pair<int, int>> r;
	std::map<std::string, std::pair<int, int>> mp;
	condense(in, mp);
	r.first = mp["SHOVEL"];
	depends(in, mp, "X");
	r.second = mp["X"];
	return r;
}

int main()
{
	auto in = get_input();
//	dump(in);
	auto p12 = pt12(in);
	fmt::println("pt1 = {}", p12.first);
	fmt::println("pt2 = {}", p12.second);
}
