#include <iostream>
#include <string>
#include <algorithm>
#include <numeric>
#include <ranges>

#include <fmt/format.h>

#include "ctre_inc.h"
#include "timer.h"

struct menu_t
{
	std::string seed_;
	int64_t start_;
	int64_t len_;
};

auto get_input()
{
	menu_t mnu;
	std::string ln;
	while(std::getline(std::cin, ln))
	{
		if(auto[m, s] = ctre::match<R"(Seed: (.+))">(ln); m)
			mnu.seed_ = std::move(s.to_string());
		else if(auto[m, st] = ctre::match<R"(Password start: (\d+))">(ln); m)
			mnu.start_ = st.to_number<int64_t>();
		else if(auto[m, l] = ctre::match<R"(Password length: (\d+))">(ln); m)
			mnu.len_ = l.to_number<int64_t>();
		else
			fmt::println("bad input {}", ln);
	}
	return mnu;
}

void step(std::string& w, int n)
{
	std::string_view v(w.begin() + n - 1, w.begin() + 2 * n - 1);
	for(auto i = v.rbegin(); i != v.rend(); ++i)
		w.push_back(*i);
}

auto pt1(auto const& in)
{
	timer t("p1");
	std::string w(in.seed_);
	int n = 1;
	while(w.size() < in.start_ + in.len_)
	{
		step(w, n);
		++n;
	}
	return w.substr(in.start_ - 1, in.len_);
}

auto pt2(auto const& in)
{
	timer t("p2");
	std::string w(in.seed_);
	return w;
}

int main()
{
	auto in = get_input();
	auto p1 = pt1(in);
	auto p2 = pt2(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}
