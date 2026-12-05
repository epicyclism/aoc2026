#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <array>
#include <algorithm>
#include <numeric>
#include <ranges>
#include <charconv>
#include <fmt/format.h>

#include "ctre_inc.h"
#include "timer.h"

enum opcode_t { APP, MUL, DIV, REP, OCT, BSP };

struct instruction_t
{
	opcode_t op;
	int a_;
	int b_;
};

int replace_digit(int v, int a,int b)
{
	char buf[16];
	auto[p, ec] = std::to_chars(buf, buf + sizeof(buf), v, 10);
	std::replace(buf, p, '0' + a, '0' + b);
	int r;
	std::from_chars(buf, p, r, 10);
	return r;	
}

int octal(int v)
{
	char buf[16];
	auto[p, ec] = std::to_chars(buf, buf + sizeof(buf), v, 8);
	int r;
	std::from_chars(buf, p, r, 10);
	return r;	
}

int apply_op(int v, instruction_t op)
{
	switch(op.	op)
	{
	case APP: return 10 * v + op.a_;
	case MUL: return v * op.a_;
	case DIV: return v / op.a_;
	case REP:
		return replace_digit(v, op.a_, op.b_);
	case OCT:
		return octal(v);
	case BSP: return v / 10;
	default:
		throw std::runtime_error("Unknown opcode");
	}
}

instruction_t parse_instruction(std::string_view sv)
{
	if(sv[0] == '[')
	{
		sv.remove_prefix(1);
		sv.remove_suffix(1);
		if(sv[0] == '*')
			return { MUL, sv_to_t<int>(sv.substr(1)), 0 };
		else if(sv[0] == '/')
			return { DIV, sv_to_t<int>(sv.substr(1)), 0 };
		else if(sv[0] == 'o')
			return { OCT, 0, 0 };
		else if(sv[0] == 'b')
			return { BSP, 0, 0 };
		else if(auto m = ctre::match<"([0-9]+)->([0-9]+)">(sv))
			return { REP, sv_to_t<int>(m.get<1>().to_view()), sv_to_t<int>(m.get<2>().to_view()) };
		else
			return { APP, sv_to_t<int>(sv), 0 };
	}
	throw std::runtime_error("Invalid instruction");
}

auto get_input()
{
	std::vector<instruction_t> v;
	std::string ln;
	std::getline(std::cin, ln);
	for(auto const i : std::views::split(ln, ' '))
		v.emplace_back(std::move(parse_instruction(std::string_view(i))));
	return v;
}

void dig_in(int depth, std::vector<instruction_t> const& in, int v, std::array<uint16_t, 10000>& visited)
{
	if (depth > 2)
		return;
	for (auto& op : in)
	{
		int new_v = apply_op(v, op);
		visited[new_v] = new_v;
		dig_in(depth + 1, in, new_v, visited);
	}
}

void dig_in2(std::vector<instruction_t> const& in, int v, std::array<uint16_t, 10000>& seen)
{
	for (auto& op : in)
	{
		int new_v = apply_op(v, op);
		if (new_v > 9999)
			new_v = v;
		if (new_v && !seen[new_v])
		{
			seen[new_v] = new_v;
			dig_in2(in, new_v, seen);
		}
	}
}

int pt1(auto const& in)
{
	timer t("p1");
	std::array<uint16_t, 10000> seen;
	seen.fill(0);
	dig_in(0, in, 0, seen);
	return std::ranges::fold_left(seen, 0, std::plus<int>{});
}

int pt2(auto const& in)
{
	timer t("p2");
	std::array<uint16_t, 10000> seen;
	seen.fill(0);
	dig_in2(in, 0, seen);
	return std::ranges::fold_left(seen, 0, std::plus<int>{});
}

int main()
{
	auto in = get_input();
	auto p1 = pt1(in);
	auto p2 = pt2(in);
	fmt::println("pt1 = {}", p1);
	fmt::println("pt2 = {}", p2);
}
