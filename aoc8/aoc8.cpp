#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <ranges>

#include <fmt/format.h>
#include <fmt/ranges.h>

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

std::string step(std::string const& w, int n)
{
	std::string r(w);
	std::string_view v(w.data() + n - 1, n);
	for(auto i = v.rbegin(); i != v.rend(); ++i)
		r.push_back(*i);
	return r;
}

auto pt1(auto const& in)
{
	timer t("p1");
	std::string w(in.seed_);
	int n = 1;
	while(w.size() < in.start_ + in.len_)
	{
		w = step(w, n);
		++n;
	}
	return w.substr(in.start_ - 1, in.len_);
}

//constexpr int64_t b = 100000000000000LL;
constexpr int64_t b = 0LL;

int64_t step_for_n(int64_t n, std::vector<int64_t> const& cache)
{
	int64_t step = 0;
	for (; step < cache.size(); ++step)
		if (cache[step] > n)
			return step - 1;
	return 0;
}

auto pt2(auto const& in)
{
	timer t("p2");
	std::string w;
	auto ps = b + in.start_ - in.seed_.size();
	// find N such that N(N-1)/2 >= ps
	int64_t N = 1;
	std::vector<int64_t> NN;
	NN.push_back(0);
	while (1)
	{
		auto tn = (N * (N - 1)) / 2;
		NN.push_back(tn + in.seed_.size());
		if ( tn > ps)
			break;
		++N;
	}

	for (auto c = 0; c < in.len_; ++c)
	{
		auto p = b + in.start_ + c;
		while (p > in.seed_.size())
		{
			auto N = step_for_n(p, NN);
			auto o = p - NN[N];
			p = 2 * N - o;
			fmt::println("{} {} {}", N, o, p);
		}
		fmt::println("{}", in.seed_[p - 1]);
	}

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
