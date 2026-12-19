#include <Nyaanwork/Asset.hpp>

#include <iostream>
#include <print>

import Nyaanwork.Core.Types;
import Nyaanwork.Asset.Image;

using namespace Nyaanwork;
using namespace Nyaanwork::Asset;
using namespace Nyaanwork::Asset::Pixels;

template<typename NA, typename A>
	requires(!is_contains_alpha<NA> && is_contains_alpha<A>
			 && ((is_single_color<NA> && is_single_color<A>)
				 || (is_multi_color<NA> && is_multi_color<A>)))
void test_naive_convert(const NA& na, const A& a)
{
	using ONA = std::conditional_t<is_single_color<NA>, RGB, R>;
	using OA = std::conditional_t<is_single_color<A>, RGBA, RA>;

	{
		std::println("  {:l}, {:l}", na, a);
		std::println("  convert to no alpha");
		ONA from_na = na;
		ONA from_a = a;
		std::println("    {:l}", from_na);
		std::println("    {:l}", from_a);
		std::println("    convert back");
		std::println("      {:l}", NA(from_na));
		std::println("      {:l}", NA(from_a));
	}

	{
		std::println("  {:l}, {:l}", na, a);
		std::println("  convert with alpha");
		OA from_na = na;
		OA from_a = a;
		std::println("    {:l}", from_na);
		std::println("    {:l}", from_a);
		std::println("    convert back");
		std::println("      {:l}", A(from_na));
		std::println("      {:l}", A(from_a));
	}
	std::println();
}

template<typename NA, typename A>
	requires(!is_contains_alpha<NA> && is_contains_alpha<A>
			 && ((is_single_color<NA> && is_single_color<A>)
				 || (is_multi_color<NA> && is_multi_color<A>)))
void test_convert(const NA& na, const A& a)
{
	using ONA = std::conditional_t<is_single_color<NA>, RGB, R>;
	using OA = std::conditional_t<is_single_color<A>, RGBA, RA>;

	{
		std::println("  {:l}, {:l}", na, a);
		std::println("  convert to no alpha");
		auto from_na = Colors<ONA>::convert(na);
		auto from_a = Colors<ONA>::convert(a);
		std::println("    {:l}", from_na);
		std::println("    {:l}", from_a);
		std::println("    convert back");
		std::println("      {:l}", Colors<NA>::convert(from_na));
		std::println("      {:l}", Colors<NA>::convert(from_a));
	}

	{
		std::println("  {:l}, {:l}", na, a);
		std::println("  convert with alpha");
		auto from_na = Colors<OA>::convert(na);
		auto from_a = Colors<OA>::convert(a);
		std::println("    {:l}", from_na);
		std::println("    {:l}", from_a);
		std::println("    convert back");
		std::println("      {:l}", Colors<A>::convert(from_na));
		std::println("      {:l}", Colors<A>::convert(from_a));
	}
	std::println();
}

int main(int argc, char** argv)
{
#define FMT(fmt, pixel) std::println("{} -> " fmt, fmt, pixel)

	static constexpr R r = 0xF0;
	std::println("R r = {0} -> (#{0:0>2x})", r.hex());

	FMT("{}", r);
	FMT("{:r}", r);
	FMT("{:rr}", r);
	FMT("{:rrr}", r);
	FMT("{:rrrr}", r);

	FMT("{:!r}", r);
	FMT("{:!rr}", r);
	FMT("{:!rrr}", r);
	FMT("{:!rrrr}", r);

	FMT("{:dr}", r);
	FMT("{:drr}", r);
	FMT("{:drrr}", r);
	FMT("{:drrrr}", r);

	FMT("{:!dr}", r);
	FMT("{:!drr}", r);
	FMT("{:!drrr}", r);
	FMT("{:!drrrr}", r);

	FMT("{:,dr}", r);
	FMT("{:,drr}", r);
	FMT("{:,drrr}", r);
	FMT("{:,drrrr}", r);

	FMT("{:!,dr}", r);
	FMT("{:!,drr}", r);
	FMT("{:!,drrr}", r);
	FMT("{:!,drrrr}", r);

	FMT("{: dr}", r);
	FMT("{: drr}", r);
	FMT("{: drrr}", r);
	FMT("{: drrrr}", r);

	FMT("{:! dr}", r);
	FMT("{:! drr}", r);
	FMT("{:! drrr}", r);
	FMT("{:! drrrr}", r);

	FMT("{:fr}", r);
	FMT("{:frr}", r);
	FMT("{:frrr}", r);
	FMT("{:frrrr}", r);

	FMT("{:!fr}", r);
	FMT("{:!frr}", r);
	FMT("{:!frrr}", r);
	FMT("{:!frrrr}", r);

	FMT("{:,fr}", r);
	FMT("{:,frr}", r);
	FMT("{:,frrr}", r);
	FMT("{:,frrrr}", r);

	FMT("{:!,fr}", r);
	FMT("{:!,frr}", r);
	FMT("{:!,frrr}", r);
	FMT("{:!,frrrr}", r);

	FMT("{: fr}", r);
	FMT("{: frr}", r);
	FMT("{: frrr}", r);
	FMT("{: frrrr}", r);

	FMT("{:! fr}", r);
	FMT("{:! frr}", r);
	FMT("{:! frrr}", r);
	FMT("{:! frrrr}", r);

	std::cout << "iostream: " << r << '\n';
	std::cout << "to_string: " << to_string(r) << '\n';

	std::println();

	static constexpr RA ra = 0xF0AA;
	std::println("RA ra = {0} -> (#{0:0>4x})", ra.hex());

	FMT("{}", ra);
	FMT("{:r}", ra);
	FMT("{:a}", ra);
	FMT("{:fr}", ra);
	FMT("{:fa}", ra);
	FMT("{:ra}", ra);
	FMT("{:ar}", ra);
	FMT("{:rr}", ra);
	FMT("{:,daa}", ra);
	FMT("{: fara}", ra);
	FMT("{:farar}", ra);
	FMT("{:drar}", ra);
	FMT("{:!rara}", ra);

	std::cout << "iostream: " << ra << '\n';
	std::cout << "to_string: " << to_string(ra) << '\n';

	std::println();

	static constexpr RGB rgb = 0xF0F1F2;
	std::println("RGB rgb = {0} -> (#{0:0>6x})", rgb.hex());

	FMT("{}", rgb);
	FMT("{:r}", rgb);
	FMT("{:g}", rgb);
	FMT("{:b}", rgb);
	FMT("{:fr}", rgb);
	FMT("{:fg}", rgb);
	FMT("{:fb}", rgb);
	FMT("{:rgb}", rgb);
	FMT("{:bgr}", rgb);
	FMT("{:rbr}", rgb);
	FMT("{:,rbg}", rgb);
	FMT("{: fgrb}", rgb);
	FMT("{:fbrgr}", rgb);
	FMT("{:dggg}", rgb);
	FMT("{:!bbrb}", rgb);

	std::cout << "iostream: " << rgb << '\n';
	std::cout << "to_string: " << to_string(rgb) << '\n';

	std::println();

	static constexpr RGBA rgba = 0xF0F1F2AA;
	std::println("RGBA rgba = {0} -> (#{0:0>8x})", rgba.hex());

	FMT("{}", rgba);
	FMT("{:r}", rgba);
	FMT("{:g}", rgba);
	FMT("{:b}", rgba);
	FMT("{:a}", rgba);
	FMT("{:fr}", rgba);
	FMT("{:fg}", rgba);
	FMT("{:fb}", rgba);
	FMT("{:fa}", rgba);
	FMT("{:rgba}", rgba);
	FMT("{:bgra}", rgba);
	FMT("{:arbr}", rgba);
	FMT("{:,arbg}", rgba);
	FMT("{:f agrb}", rgba);
	FMT("{:faagr}", rgba);
	FMT("{:dgagg}", rgba);
	FMT("{:!bbra}", rgba);

	std::cout << "iostream: " << rgba << '\n';
	std::cout << "to_string: " << to_string(rgba) << '\n';

	std::println();

#undef FMT

#define FMT(space, color)                                                           \
	std::println("{} -> {}: {}", #space, #color, Colors<space>::color)

	FMT(R, black);
	FMT(R, white);
	FMT(R, dark_gray);
	FMT(R, light_gray);
	FMT(R, null);
	std::println();

	FMT(RA, black);
	FMT(RA, white);
	FMT(RA, dark_gray);
	FMT(RA, light_gray);
	FMT(RA, null);
	std::println();

	FMT(RGB, black);
	FMT(RGB, white);
	FMT(RGB, dark_gray);
	FMT(RGB, light_gray);
	FMT(RGB, red);
	FMT(RGB, green);
	FMT(RGB, blue);
	FMT(RGB, yellow);
	FMT(RGB, magenta);
	FMT(RGB, cyan);
	FMT(RGB, light_red);
	FMT(RGB, light_green);
	FMT(RGB, light_blue);
	FMT(RGB, light_yellow);
	FMT(RGB, light_magenta);
	FMT(RGB, light_cyan);
	FMT(RGB, dark_red);
	FMT(RGB, dark_green);
	FMT(RGB, dark_blue);
	FMT(RGB, dark_yellow);
	FMT(RGB, dark_magenta);
	FMT(RGB, dark_cyan);
	FMT(RGB, null);
	std::println();

	FMT(RGBA, black);
	FMT(RGBA, white);
	FMT(RGBA, dark_gray);
	FMT(RGBA, light_gray);
	FMT(RGBA, red);
	FMT(RGBA, green);
	FMT(RGBA, blue);
	FMT(RGBA, yellow);
	FMT(RGBA, magenta);
	FMT(RGBA, cyan);
	FMT(RGBA, light_red);
	FMT(RGBA, light_green);
	FMT(RGBA, light_blue);
	FMT(RGBA, light_yellow);
	FMT(RGBA, light_magenta);
	FMT(RGBA, light_cyan);
	FMT(RGBA, dark_red);
	FMT(RGBA, dark_green);
	FMT(RGBA, dark_blue);
	FMT(RGBA, dark_yellow);
	FMT(RGBA, dark_magenta);
	FMT(RGBA, dark_cyan);
	FMT(RGBA, null);
	std::println();

#undef FMT

	std::println("naive convert");
	test_naive_convert(R(0xF0), RA(R(0xF0), 0x88));
	test_naive_convert(RGB(0xF0F1F2), RGBA(RGB(0xF0F1F2), 0x88));

	static constexpr R nc1 = RA(0xFF88);
	static constexpr R nc2 = RGB(0xFFFFFF);
	static constexpr R nc3 = RGBA(0xFFFFFFFF);
	static constexpr R nc4 = RGBA(0xFFFFFF88);
	static_assert(nc1 == R(0x88));
	static_assert(nc2 == R(0xFF));
	static_assert(nc3 == R(0xFF));
	static_assert(nc4 == R(0x88));

	static constexpr RA nc5 = R(0xFF);
	static constexpr RA nc6 = RGB(0xFFFFFF);
	static constexpr RA nc7 = RGBA(0xFFFFFFFF);
	static constexpr RA nc8 = RGBA(0xFFFFFF88);
	static_assert(nc5 == RA(0xFFFF));
	static_assert(nc6 == RA(0xFFFF));
	static_assert(nc7 == RA(0xFFFF));
	static_assert(nc8 == RA(0xFF88));

	static constexpr RGB nc9 = R(0xFF);
	static constexpr RGB nc10 = RA(0xFF88);
	static constexpr RGB nc11 = RGBA(0xFFFFFFFF);
	static constexpr RGB nc12 = RGBA(0xFFFFFF88);
	static_assert(nc9 == RGB(0xFFFFFF));
	static_assert(nc10 == RGB(0x888888));
	static_assert(nc11 == RGB(0xFFFFFF));
	static_assert(nc12 == RGB(0x888888));

	static constexpr RGBA nc13 = R(0xFF);
	static constexpr RGBA nc14 = RA(0xFF88);
	static constexpr RGBA nc15 = RGB(0xFFFFFF);
	static constexpr RGBA nc16 = RGBA(0xFFFFFFFF);
	static constexpr RGBA nc17 = RGBA(0xFFFFFF88);
	static_assert(nc13 == RGBA(0xFFFFFFFF));
	static_assert(nc14 == RGBA(0xFFFFFF88));
	static_assert(nc15 == RGBA(0xFFFFFFFF));
	static_assert(nc16 == RGBA(0xFFFFFFFF));
	static_assert(nc17 == RGBA(0xFFFFFF88));

	std::println("convert");
	test_convert(R(0xF0), RA(R(0xF0), 0x88));
	test_convert(RGB(0xF0F1F2), RGBA(RGB(0xF0F1F2), 0x88));

	auto rgb_to_r = [](RGB rgb, vec3<f64> weights = ITU_R::rdefault) -> R
	{
		auto [r, g, b] = vec3<f64>(rgb.r, rgb.g, rgb.b) * weights;
		return static_cast<u8>((r + g + b) / 3_f64);
	};

	auto rgba_to_r = [](RGBA rgba) -> R
	{
		f64 a = rgba.a / 255_f64;

		rgba.r *= a;
		rgba.g *= a;
		rgba.b *= a;

		auto [r, g, b] = vec3<f64>(rgba.r, rgba.g, rgba.b) * ITU_R::rdefault;
		return static_cast<u8>((r + g + b) / 3_f64);
	};

	auto rgba_to_ra = [rgb_to_r](RGBA rgba)
	{
		return RA(rgb_to_r(RGB(rgba.r, rgba.g, rgba.b)), rgba.a);
	};

	static constexpr auto c1 = Colors<R>::convert(RA(0xFF88));
	static constexpr auto c2 = Colors<R>::convert(RGB(0xFFFFFF));
	static constexpr auto c3 = Colors<R>::convert(RGBA(0xFFFFFFFF));
	static constexpr auto c4 = Colors<R>::convert(RGBA(0xFFFFFF88));
	static_assert(c1 == R(0x88));
	static_assert(c2 == R(rgb_to_r(0xFFFFFF)));
	static_assert(c3 == R(rgb_to_r(0xFFFFFF)));
	static_assert(c4 == R(rgba_to_r(0xFFFFFF88)));

#define CHECK(hex, itu_r) \
	static_assert(Colors<R>::convert(RGB(hex), ITU_R::itu_r) == rgb_to_r(RGB(hex), ITU_R::itu_r))

	CHECK(0xFFFFFF, r2020);
	CHECK(0xFFFFFF, r709);
	CHECK(0xFFFFFF, r601);
	CHECK(0xFFFFFF, none);

#undef CHECK

	static constexpr auto c5 = Colors<RA>::convert(R(0xFF));
	static constexpr auto c6 = Colors<RA>::convert(RGB(0xFFFFFF));
	static constexpr auto c7 = Colors<RA>::convert(RGBA(0xFFFFFFFF));
	static constexpr auto c8 = Colors<RA>::convert(RGBA(0xFFFFFF88));
	static_assert(c5 == RA(0xFFFF));
	static_assert(c6 == RA(rgb_to_r(0xFFFFFF)));
	static_assert(c7 == RA(rgb_to_r(0xFFFFFF)));
	static_assert(c8 == RA(rgba_to_ra(0xFFFFFF88)));

	static constexpr auto c9 = Colors<RGB>::convert(R(0xFF));
	static constexpr auto c10 = Colors<RGB>::convert(RA(0xFF88));
	static constexpr auto c11 = Colors<RGB>::convert(RGBA(0xFFFFFFFF));
	static constexpr auto c12 = Colors<RGB>::convert(RGBA(0xFFFFFF88));
	static_assert(c9 == RGB(0xFFFFFF));
	static_assert(c10 == RGB(0x888888));
	static_assert(c11 == RGB(0xFFFFFF));
	static_assert(c12 == RGB(0x888888));

	static constexpr auto c13 = Colors<RGBA>::convert(R(0xFF));
	static constexpr auto c14 = Colors<RGBA>::convert(RA(0xFF88));
	static constexpr auto c15 = Colors<RGBA>::convert(RGB(0xFFFFFF));
	static constexpr auto c16
		= Colors<RGBA>::convert(RGBA(0xFFFFFFFF));
	static constexpr auto c17
		= Colors<RGBA>::convert(RGBA(0xFFFFFF88));
	static_assert(c13 == RGBA(0xFFFFFFFF));
	static_assert(c14 == RGBA(0xFFFFFF88));
	static_assert(c15 == RGBA(0xFFFFFFFF));
	static_assert(c16 == RGBA(0xFFFFFFFF));
	static_assert(c17 == RGBA(0xFFFFFF88));

	static constexpr RA vec_ra = vec2<u8>{0xF0, 0xF1};
	static constexpr RGB vec_rgb = vec3<u8>{0xF0, 0xF1, 0xF2};
	static constexpr RGBA vec_rgba = vec4<u8>{0xF0, 0xF1, 0xF2, 0xF3};

	std::println("vecs to colors: {} {} {}", vec_ra, vec_rgb, vec_rgba);

	return 0;
}
