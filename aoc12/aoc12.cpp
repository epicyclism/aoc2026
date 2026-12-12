#include <iostream>
#include <string>
#include <algorithm>
#include <numeric>
#include <ranges>

#include <fmt/format.h>

#include "ctre_inc.h"
#include "timer.h"

struct tile_t
{
	std::vector<char> mundane_;
	std::vector<char> recursive_;
	size_t stride_;
	char key_;
};

auto get_input()
{
	std::vector<tile_t> v;
	int state = 0;
	tile_t cache;
	std::string ln;
	while(std::getline(std::cin, ln))
	{
		if(ln.empty())
		{
			++state;
			if(state == 4)
			{
				v.emplace_back(std::move(cache));
				state = 0;
			}
		}
		else
		{
			switch(state)
			{
				case 0: // tile key 'Room "S":'
					cache.key_ = ln[6];
					break;
				case 1: // recursive 
					cache.recursive_.append_range(ln);
					cache.stride_ = ln.size();
					break;
				case 2: // mundane
					cache.mundane_.append_range(ln);
					break;
				case 3: // end
					cache.mundane_.clear();
					cache.recursive_.clear();
					break;
			}
		}
	}
	if(!cache.recursive_.empty())
		v.emplace_back(std::move(cache));
	return v;
}

void dump(auto const& in)
{
	fmt::println("got {} tiles", in.size());
	for(auto& t: in)
		fmt::println("{} {} {} {}", t.key_, t.stride_, t.recursive_.size(), t.mundane_.size());
}

int64_t pt1(auto const& in)
{
	timer t("p1");
	return 0;
}

int main()
{
	auto in = get_input();
//	dump(in);
	auto p1 = pt1(in);
	fmt::println("pt1 = {}", p1);
}
