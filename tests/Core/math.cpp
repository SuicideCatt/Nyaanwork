#include <chrono>
#include <print>
#include <random>

import Nyaanwork.Core.Types;
import Nyaanwork.Core.Math;

using namespace Nyaanwork;

using Dur = std::chrono::duration<f64, std::chrono::microseconds::period>;

struct Time
{
	f64 max = -limits<f64>::infinity();
	f64 min = limits<f64>::infinity();
	f64 total;
	f64 avg;
};

using FPtr = f64 (*)(f64, f64);

template<FPtr func>
f64 test(Time& time, vec2<f64> vals)
{
	auto start = std::chrono::steady_clock::now();
	f64 val = func(vals.x, vals.y);
	auto end = std::chrono::steady_clock::now();

	auto t = std::chrono::duration_cast<Dur>(end - start).count();

	time.max = max(time.max, t);
	time.min = min(time.min, t);
	time.total += t;

	return val;
}

int main(int argc, char** argv)
{
	static constexpr auto isqrt = q_rsqrt(12.5);
	static constexpr auto isqrt_vec = q_rsqrt(vec2<f32>(12.5, 2.2));

	// static constexpr auto p_std = pow(0.2, 1.0/2.2); // ERROR

	static constexpr auto p1 = libm_pow(1.4, 5.2);
	static constexpr auto p2 = libm_pow(0.2, 1.0 / 2.2);
	static_assert(libm_pow(0, 2) == 0.0);
	static_assert(libm_pow(4, 0) == 1.0);
	static_assert(libm_pow(4, 1) == 4.0);
	static_assert(libm_pow(2, 8) == 256.0);
	static_assert(libm_pow(1, 20) == 1.0);

	static constexpr auto p3 = libm_pow(vec3<f64>(2, 8, 0.1), vec3<f64>(4, 1, 2));
	static_assert(p3.x == 16.0);
	static_assert(p3.y == 8.0);

	static constexpr usize test_count = 1000000;
	std::mt19937_64 gen(std::random_device{}());
	std::uniform_real_distribution<f64> urd(-10.0, 10.0);
	std::uniform_int_distribution<i64> uid(-10, 10);

	Time t_libm;
	Time t_libc;

	try
	{
		for (usize i = 0; i < test_count; ++i)
		{
			vec2<f64> vals(urd(gen), urd(gen));

			auto v_libm = test<libm_pow>(t_libm, vals);
			auto v_libc = test<pow>(t_libc, vals);

			// clang-format off
			// auto diff = abs(v_libm - v_libc);
			//
			// static constexpr f64 deviation = 0.05;
			// if (diff > deviation) [[unlikely]]
			// {
			// 	auto msg = std::format("{}: {} != {} (~{})", i + 1, v_libm, v_libc,
			// 						   deviation);
			// 	throw std::runtime_error(msg);
			// }
			// clang-format on
		}

		for (usize i = 0; i < test_count; ++i)
		{
			vec2<f64> vals(uid(gen), uid(gen));

			auto v_libm = test<libm_pow>(t_libm, vals);
			auto v_libc = test<pow>(t_libc, vals);

			// clang-format off
			// auto diff = abs(v_libm - v_libc);
			//
			// static constexpr f64 deviation = 0.05;
			// if (diff > deviation) [[unlikely]]
			// {
			// 	auto msg = std::format("{}: {} != {} (~{})", i + 1, v_libm, v_libc,
			// 						   deviation);
			// 	throw std::runtime_error(msg);
			// }
			// clang-format on
		}

		auto end_and_print = [](StrV name, Time& time)
		{
			time.avg = time.total / static_cast<f64>(test_count);

			std::println("{}:", name);
			std::println("  max: {}", Dur(time.max));
			std::println("  min: {}", Dur(time.min));
			std::println("  total: {}", Dur(time.total));
			std::println("  avg: {}", Dur(time.avg));
		};

		end_and_print("libm_pow", t_libm);
		end_and_print("pow", t_libc);
	}
	catch (const std::runtime_error& e)
	{
		std::println("{}", e.what());
	}

	return 0;
}
