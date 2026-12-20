#include <Nyaanwork/Asset.hpp>

#include <iostream>
#include <print>

import Nyaanwork.Core.Types;
import Nyaanwork.Asset.Image;

using namespace Nyaanwork;
using namespace Nyaanwork::Asset;
using namespace Nyaanwork::Asset::Pixels;

template<template<typename> typename _P, typename T>
void print_colors()
{
	using P = _P<T>;

	Str space = "R";

	if constexpr (is_multi_color<P>)
		space += "GB";

	if constexpr (is_contains_alpha<P>)
		space += "A";

	space += "<";
	if constexpr (is_u8_pixel<P>)
		space += "u8";
	else
		space += "f32";
	space += ">";

#define FMT(color) std::println("{} -> {}: {}", space, #color, Colors<P>::color)

	FMT(black);
	FMT(white);
	FMT(dark_gray);
	FMT(light_gray);

	if constexpr (is_multi_color<P>)
	{
		FMT(red);
		FMT(green);
		FMT(blue);
		FMT(yellow);
		FMT(magenta);
		FMT(cyan);
		FMT(light_red);
		FMT(light_green);
		FMT(light_blue);
		FMT(light_yellow);
		FMT(light_magenta);
		FMT(light_cyan);
		FMT(dark_red);
		FMT(dark_green);
		FMT(dark_blue);
		FMT(dark_yellow);
		FMT(dark_magenta);
		FMT(dark_cyan);
	}

	FMT(null);

	std::println();
#undef FMT
}

template<bool is_single_color, typename T>
struct Conditional
{
	using ONA = std::conditional_t<is_single_color, RGB<T>, R<T>>;
	using OA = std::conditional_t<is_single_color, RGBA<T>, RA<T>>;
};

template<typename NA, typename A>
	requires(!is_contains_alpha<NA> && is_contains_alpha<A>
			 && ((is_single_color<NA> && is_single_color<A>)
				 || (is_multi_color<NA> && is_multi_color<A>))
			 && is_u8_pixel<NA> == is_u8_pixel<A>)
void test_naive_convert(const NA& na, const A& a)
{
	using C = Conditional<is_single_color<NA>, typename NA::Type>;
	using ONA = C::ONA;
	using OA = C::OA;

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
				 || (is_multi_color<NA> && is_multi_color<A>))
			 && is_u8_pixel<NA> == is_u8_pixel<A>)
void test_convert(const NA& na, const A& a)
{
	using C = Conditional<is_single_color<NA>, typename NA::Type>;
	using ONA = C::ONA;
	using OA = C::OA;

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

template<typename NA, typename A>
	requires(!is_contains_alpha<NA> && is_contains_alpha<A>
			 && ((is_single_color<NA> && is_single_color<A>)
				 || (is_multi_color<NA> && is_multi_color<A>))
			 && is_f32_pixel<NA> && is_f32_pixel<A>)
void test_convert_f32_to_u8(const NA& na, const A& a)
{
	using C = Conditional<is_single_color<NA>, typename NA::Type>;
	using CONA = C::ONA;
	using COA = C::OA;

	using ONA = Pixels::Pixel<CONA::channels, u8>;
	using OA = Pixels::Pixel<COA::channels, u8>;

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

	static constexpr R<u8> r = 0xF0;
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

	static constexpr RA<u8> ra = 0xF0AA;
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

	static constexpr RGB<u8> rgb = 0xF0F1F2;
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

	static constexpr RGBA<u8> rgba = 0xF0F1F2AA;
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

	static constexpr R<f32> r_f32 = 0.1f;
	std::println("R r_f32 = {0} -> (#{0:0>2x})", r_f32.hex());

	FMT("{}", r_f32);
	FMT("{:r}", r_f32);
	FMT("{:fr}", r_f32);
	FMT("{:rr}", r_f32);
	FMT("{:,drr}", r_f32);
	FMT("{: fr}", r_f32);
	FMT("{:frr}", r_f32);
	FMT("{:drr}", r_f32);
	FMT("{:!rr}", r_f32);

	std::cout << "iostream: " << r_f32 << '\n';
	std::cout << "to_string: " << to_string(r_f32) << '\n';

	std::println();

	static constexpr RA<f32> ra_f32 = vec2<f32>(0.1f, 0.2f);
	std::println("RA ra_f32 = {0} -> (#{0:0>4x})", ra_f32.hex());

	FMT("{}", ra_f32);
	FMT("{:r}", ra_f32);
	FMT("{:a}", ra_f32);
	FMT("{:fr}", ra_f32);
	FMT("{:fa}", ra_f32);
	FMT("{:ra}", ra_f32);
	FMT("{:ar}", ra_f32);
	FMT("{:rr}", ra_f32);
	FMT("{:,daa}", ra_f32);
	FMT("{: fara}", ra_f32);
	FMT("{:farar}", ra_f32);
	FMT("{:drar}", ra_f32);
	FMT("{:!rara}", ra_f32);

	std::cout << "iostream: " << ra_f32 << '\n';
	std::cout << "to_string: " << to_string(ra_f32) << '\n';

	std::println();

	static constexpr RGB<f32> rgb_f32 = vec3<f32>(0.1f, 0.2f, 0.3f);
	std::println("RGB rgb_f32 = {0} -> (#{0:0>6x})", rgb_f32.hex());

	FMT("{}", rgb_f32);
	FMT("{:r}", rgb_f32);
	FMT("{:g}", rgb_f32);
	FMT("{:b}", rgb_f32);
	FMT("{:fr}", rgb_f32);
	FMT("{:fg}", rgb_f32);
	FMT("{:fb}", rgb_f32);
	FMT("{:rgb}", rgb_f32);
	FMT("{:bgr}", rgb_f32);
	FMT("{:rbr}", rgb_f32);
	FMT("{:,rbg}", rgb_f32);
	FMT("{: fgrb}", rgb_f32);
	FMT("{:fbrgr}", rgb_f32);
	FMT("{:dggg}", rgb_f32);
	FMT("{:!bbrb}", rgb_f32);

	std::cout << "iostream: " << rgb_f32 << '\n';
	std::cout << "to_string: " << to_string(rgb_f32) << '\n';

	std::println();

	static constexpr RGBA<f32> rgba_f32 = vec4<f32>(0.1f, 0.2f, 0.3f, 0.4f);
	std::println("RGBA rgba_f32 = {0} -> (#{0:0>8x}) ({1})", rgba_f32.hex(),
				 static_cast<vec4<f32>>(rgba_f32));

	FMT("{}", rgba_f32);
	FMT("{:r}", rgba_f32);
	FMT("{:g}", rgba_f32);
	FMT("{:b}", rgba_f32);
	FMT("{:a}", rgba_f32);
	FMT("{:fr}", rgba_f32);
	FMT("{:fg}", rgba_f32);
	FMT("{:fb}", rgba_f32);
	FMT("{:fa}", rgba_f32);
	FMT("{:rgba}", rgba_f32);
	FMT("{:bgra}", rgba_f32);
	FMT("{:arbr}", rgba_f32);
	FMT("{:,arbg}", rgba_f32);
	FMT("{:f agrb}", rgba_f32);
	FMT("{:faagr}", rgba_f32);
	FMT("{:dgagg}", rgba_f32);
	FMT("{:!bbra}", rgba_f32);

	std::cout << "iostream: " << rgba_f32 << '\n';
	std::cout << "to_string: " << to_string(rgba_f32) << '\n';

	std::println();

#undef FMT

	print_colors<R, u8>();
	print_colors<RA, u8>();
	print_colors<RGB, u8>();
	print_colors<RGBA, u8>();

	print_colors<R, f32>();
	print_colors<RA, f32>();
	print_colors<RGB, f32>();
	print_colors<RGBA, f32>();

	auto rgb_to_r
		= []<typename T>(RGB<T> rgb, vec3<f64> weights = ITU_R::rdefault) -> R<T>
	{
		auto [r, g, b] = vec3<f64>(rgb.r, rgb.g, rgb.b) * weights;
		return static_cast<T>((r + g + b) / 3_f64);
	};

	auto rgba_to_r = []<typename T>(RGBA<T> rgba) -> R<T>
	{
		f64 a = rgba.a;

		if constexpr (std::same_as<T, u8>)
			a /= 255_f64;

		rgba.r *= a;
		rgba.g *= a;
		rgba.b *= a;

		auto [r, g, b] = vec3<f64>(rgba.r, rgba.g, rgba.b) * ITU_R::rdefault;
		return static_cast<T>((r + g + b) / 3_f64);
	};

	auto rgba_to_ra = [rgb_to_r]<typename T>(RGBA<T> rgba)
	{ return RA<T>(rgb_to_r(RGB<T>(rgba.r, rgba.g, rgba.b)), rgba.a); };

#define CHECK(t, hex, itu_r)                                                        \
	static_assert(Colors<R<t>>::convert(RGB<t>(hex), {ITU_R::itu_r})                \
				  == rgb_to_r(RGB<t>(hex), ITU_R::itu_r))

	{
		std::println("naive convert (u8)");
		test_naive_convert(R<u8>(0xF0), RA<u8>(R<u8>(0xF0), 0x88));
		test_naive_convert(RGB<u8>(0xF0F1F2), RGBA<u8>(RGB<u8>(0xF0F1F2), 0x88));

		static constexpr R<u8> nc1 = RA<u8>(0xFF88);
		static constexpr R<u8> nc2 = RGB<u8>(0xFFFFFF);
		static constexpr R<u8> nc3 = RGBA<u8>(0xFFFFFFFF);
		static constexpr R<u8> nc4 = RGBA<u8>(0xFFFFFF88);
		static_assert(nc1 == R<u8>(0x88));
		static_assert(nc2 == R<u8>(0xFF));
		static_assert(nc3 == R<u8>(0xFF));
		static_assert(nc4 == R<u8>(0x88));

		static constexpr RA<u8> nc5 = R<u8>(0xFF);
		static constexpr RA<u8> nc6 = RGB<u8>(0xFFFFFF);
		static constexpr RA<u8> nc7 = RGBA<u8>(0xFFFFFFFF);
		static constexpr RA<u8> nc8 = RGBA<u8>(0xFFFFFF88);
		static_assert(nc5 == RA<u8>(0xFFFF));
		static_assert(nc6 == RA<u8>(0xFFFF));
		static_assert(nc7 == RA<u8>(0xFFFF));
		static_assert(nc8 == RA<u8>(0xFF88));

		static constexpr RGB<u8> nc9 = R<u8>(0xFF);
		static constexpr RGB<u8> nc10 = RA<u8>(0xFF88);
		static constexpr RGB<u8> nc11 = RGBA<u8>(0xFFFFFFFF);
		static constexpr RGB<u8> nc12 = RGBA<u8>(0xFFFFFF88);
		static_assert(nc9 == RGB<u8>(0xFFFFFF));
		static_assert(nc10 == RGB<u8>(0x888888));
		static_assert(nc11 == RGB<u8>(0xFFFFFF));
		static_assert(nc12 == RGB<u8>(0x888888));

		static constexpr RGBA<u8> nc13 = R<u8>(0xFF);
		static constexpr RGBA<u8> nc14 = RA<u8>(0xFF88);
		static constexpr RGBA<u8> nc15 = RGB<u8>(0xFFFFFF);
		static constexpr RGBA<u8> nc16 = RGBA<u8>(0xFFFFFFFF);
		static constexpr RGBA<u8> nc17 = RGBA<u8>(0xFFFFFF88);
		static_assert(nc13 == RGBA<u8>(0xFFFFFFFF));
		static_assert(nc14 == RGBA<u8>(0xFFFFFF88));
		static_assert(nc15 == RGBA<u8>(0xFFFFFFFF));
		static_assert(nc16 == RGBA<u8>(0xFFFFFFFF));
		static_assert(nc17 == RGBA<u8>(0xFFFFFF88));

		static constexpr R<u8> nc18 = RGB<u8>(0xF0F1F2);
		static constexpr R<u8> nc19 = RGBA<u8>(0xF0F1F288);
		static_assert(nc18 == R<u8>(0xF1));
		static_assert(nc19 == R<u8>(0x80));

		static constexpr RA<u8> nc20 = RGB<u8>(0xF0F1F2);
		static constexpr RA<u8> nc21 = RGBA<u8>(0xF0F1F288);
		static_assert(nc20 == RA<u8>(0xF1FF));
		static_assert(nc21 == RA<u8>(0xF188));

		std::println("convert (u8)");
		test_convert(R<u8>(0xF0), RA<u8>(R<u8>(0xF0), 0x88));
		test_convert(RGB<u8>(0xF0F1F2), RGBA<u8>(RGB<u8>(0xF0F1F2), 0x88));

		static constexpr auto c1 = Colors<R<u8>>::convert(RA<u8>(0xFF88));
		static constexpr auto c2 = Colors<R<u8>>::convert(RGB<u8>(0xFFFFFF));
		static constexpr auto c3 = Colors<R<u8>>::convert(RGBA<u8>(0xFFFFFFFF));
		static constexpr auto c4 = Colors<R<u8>>::convert(RGBA<u8>(0xFFFFFF88));
		static_assert(c1 == R<u8>(0x88));
		static_assert(c2 == R<u8>(rgb_to_r(RGB<u8>(0xFFFFFF))));
		static_assert(c3 == R<u8>(rgb_to_r(RGB<u8>(0xFFFFFF))));
		static_assert(c4 == R<u8>(rgba_to_r(RGBA<u8>(0xFFFFFF88))));

		CHECK(u8, 0xFFFFFF, r2020);
		CHECK(u8, 0xFFFFFF, r709);
		CHECK(u8, 0xFFFFFF, r601);
		CHECK(u8, 0xFFFFFF, none);

		static constexpr auto c5 = Colors<RA<u8>>::convert(R<u8>(0xFF));
		static constexpr auto c6 = Colors<RA<u8>>::convert(RGB<u8>(0xFFFFFF));
		static constexpr auto c7 = Colors<RA<u8>>::convert(RGBA<u8>(0xFFFFFFFF));
		static constexpr auto c8 = Colors<RA<u8>>::convert(RGBA<u8>(0xFFFFFF88));
		static_assert(c5 == RA<u8>(0xFFFF));
		static_assert(c6 == RA<u8>(rgb_to_r(RGB<u8>(0xFFFFFF))));
		static_assert(c7 == RA<u8>(rgb_to_r(RGB<u8>(0xFFFFFF))));
		static_assert(c8 == RA<u8>(rgba_to_ra(RGBA<u8>(0xFFFFFF88))));

		static constexpr auto c9 = Colors<RGB<u8>>::convert(R<u8>(0xFF));
		static constexpr auto c10 = Colors<RGB<u8>>::convert(RA<u8>(0xFF88));
		static constexpr auto c11 = Colors<RGB<u8>>::convert(RGBA<u8>(0xFFFFFFFF));
		static constexpr auto c12 = Colors<RGB<u8>>::convert(RGBA<u8>(0xFFFFFF88));
		static_assert(c9 == RGB<u8>(0xFFFFFF));
		static_assert(c10 == RGB<u8>(0x888888));
		static_assert(c11 == RGB<u8>(0xFFFFFF));
		static_assert(c12 == RGB<u8>(0x888888));

		static constexpr auto c13 = Colors<RGBA<u8>>::convert(R<u8>(0xFF));
		static constexpr auto c14 = Colors<RGBA<u8>>::convert(RA<u8>(0xFF88));
		static constexpr auto c15 = Colors<RGBA<u8>>::convert(RGB<u8>(0xFFFFFF));
		static constexpr auto c16 = Colors<RGBA<u8>>::convert(RGBA<u8>(0xFFFFFFFF));
		static constexpr auto c17 = Colors<RGBA<u8>>::convert(RGBA<u8>(0xFFFFFF88));
		static_assert(c13 == RGBA<u8>(0xFFFFFFFF));
		static_assert(c14 == RGBA<u8>(0xFFFFFF88));
		static_assert(c15 == RGBA<u8>(0xFFFFFFFF));
		static_assert(c16 == RGBA<u8>(0xFFFFFFFF));
		static_assert(c17 == RGBA<u8>(0xFFFFFF88));

		static constexpr auto c18 = Colors<R<u8>>::convert(RGB<u8>(0xF0F1F2));
		static constexpr auto c19 = Colors<R<u8>>::convert(RGBA<u8>(0xF0F1F288));
		static_assert(c18 == R<u8>(rgb_to_r(RGB<u8>(0xF0F1F2))));
		static_assert(c19 == R<u8>(rgba_to_r(RGBA<u8>(0xF0F1F288))));

		static constexpr auto c20 = Colors<RA<u8>>::convert(RGB<u8>(0xF0F1F2));
		static constexpr auto c21 = Colors<RA<u8>>::convert(RGBA<u8>(0xF0F1F288));
		static_assert(c20 == RA<u8>(rgb_to_r(RGB<u8>(0xF0F1F2))));
		static_assert(c21 == RA<u8>(rgba_to_ra(RGBA<u8>(0xF0F1F288))));
	}

	{
		std::println("naive convert (f32)");
		test_naive_convert(R<f32>(0xF0), RA<f32>(R<u8>(0xF0), 0x88));
		test_naive_convert(RGB<f32>(0xF0F1F2), RGBA<f32>(RGB<u8>(0xF0F1F2), 0x88));

		static constexpr R<f32> nc1 = RA<u8>(0xFF88);
		static constexpr R<f32> nc2 = RGB<u8>(0xFFFFFF);
		static constexpr R<f32> nc3 = RGBA<u8>(0xFFFFFFFF);
		static constexpr R<f32> nc4 = RGBA<u8>(0xFFFFFF88);
		static_assert(R<u8>(nc1) == R<u8>(0x88));
		static_assert(R<u8>(nc2) == R<u8>(0xFF));
		static_assert(R<u8>(nc3) == R<u8>(0xFF));
		static_assert(R<u8>(nc4) == R<u8>(0x88));

		static constexpr RA<f32> nc5 = R<u8>(0xFF);
		static constexpr RA<f32> nc6 = RGB<u8>(0xFFFFFF);
		static constexpr RA<f32> nc7 = RGBA<u8>(0xFFFFFFFF);
		static constexpr RA<f32> nc8 = RGBA<u8>(0xFFFFFF88);
		static_assert(RA<u8>(nc5) == RA<u8>(0xFFFF));
		static_assert(RA<u8>(nc6) == RA<u8>(0xFFFF));
		static_assert(RA<u8>(nc7) == RA<u8>(0xFFFF));
		static_assert(RA<u8>(nc8) == RA<u8>(0xFF88));

		static constexpr RGB<f32> nc9 = R<u8>(0xFF);
		static constexpr RGB<f32> nc10 = RA<u8>(0xFF88);
		static constexpr RGB<f32> nc11 = RGBA<u8>(0xFFFFFFFF);
		static constexpr RGB<f32> nc12 = RGBA<u8>(0xFFFFFF88);
		static_assert(RGB<u8>(nc9) == RGB<u8>(0xFFFFFF));
		static_assert(RGB<u8>(nc10) == RGB<u8>(0x888888));
		static_assert(RGB<u8>(nc11) == RGB<u8>(0xFFFFFF));
		static_assert(RGB<u8>(nc12) == RGB<u8>(0x888888));

		static constexpr RGBA<f32> nc13 = R<u8>(0xFF);
		static constexpr RGBA<f32> nc14 = RA<u8>(0xFF88);
		static constexpr RGBA<f32> nc15 = RGB<u8>(0xFFFFFF);
		static constexpr RGBA<f32> nc16 = RGBA<u8>(0xFFFFFFFF);
		static constexpr RGBA<f32> nc17 = RGBA<u8>(0xFFFFFF88);
		static_assert(RGBA<u8>(nc13) == RGBA<u8>(0xFFFFFFFF));
		static_assert(RGBA<u8>(nc14) == RGBA<u8>(0xFFFFFF88));
		static_assert(RGBA<u8>(nc15) == RGBA<u8>(0xFFFFFFFF));
		static_assert(RGBA<u8>(nc16) == RGBA<u8>(0xFFFFFFFF));
		static_assert(RGBA<u8>(nc17) == RGBA<u8>(0xFFFFFF88));

		static constexpr R<f32> nc18 = RGB<f32>(0xF0F1F2);
		static constexpr R<f32> nc19 = RGBA<f32>(0xF0F1F288);
		static_assert(R<u8>(nc18) == R<u8>(0xF1));
		static_assert(R<u8>(nc19) == R<u8>(0x80));

		static constexpr RA<f32> nc20 = RGB<f32>(0xF0F1F2);
		static constexpr RA<f32> nc21 = RGBA<f32>(0xF0F1F288);
		static_assert(RA<u8>(nc20) == RA<u8>(0xF1FF));
		static_assert(RA<u8>(nc21) == RA<u8>(0xF188));

		std::println("convert (f32)");
		test_convert(R<f32>(0xF0), RA<f32>(R<u8>(0xF0), 0x88));
		test_convert(RGB<f32>(0xF0F1F2), RGBA<f32>(RGB<u8>(0xF0F1F2), 0x88));

		static constexpr auto c1 = Colors<R<f32>>::convert(RA<f32>(0xFF88));
		static constexpr auto c2 = Colors<R<f32>>::convert(RGB<f32>(0xFFFFFF));
		static constexpr auto c3 = Colors<R<f32>>::convert(RGBA<f32>(0xFFFFFFFF));
		static constexpr auto c4 = Colors<R<f32>>::convert(RGBA<f32>(0xFFFFFF88));
		static_assert(R<u8>(c1) == R<u8>(0x88));
		static_assert(c2 == R<f32>(rgb_to_r(RGB<f32>(0xFFFFFF))));
		static_assert(c3 == R<f32>(rgb_to_r(RGB<f32>(0xFFFFFF))));
		static_assert(c4 == R<f32>(rgba_to_r(RGBA<f32>(0xFFFFFF88))));

		CHECK(f32, 0xFFFFFF, r2020);
		CHECK(f32, 0xFFFFFF, r709);
		CHECK(f32, 0xFFFFFF, r601);
		CHECK(f32, 0xFFFFFF, none);

		static constexpr auto c5 = Colors<RA<f32>>::convert(R<f32>(0xFF));
		static constexpr auto c6 = Colors<RA<f32>>::convert(RGB<f32>(0xFFFFFF));
		static constexpr auto c7 = Colors<RA<f32>>::convert(RGBA<f32>(0xFFFFFFFF));
		static constexpr auto c8 = Colors<RA<f32>>::convert(RGBA<f32>(0xFFFFFF88));
		static_assert(RA<u8>(c5) == RA<u8>(0xFFFF));
		static_assert(RA<u8>(c6) == RA<u8>(rgb_to_r(RGB<f32>(0xFFFFFF))));
		static_assert(RA<u8>(c7) == RA<u8>(rgb_to_r(RGB<f32>(0xFFFFFF))));
		static_assert(RA<u8>(c8) == RA<u8>(rgba_to_ra(RGBA<f32>(0xFFFFFF88))));

		static constexpr auto c9
			= Colors<RGB<f32>>::convert(R<f32>(0xFF)); // 0xFFFFFF
		static constexpr auto c10 = Colors<RGB<f32>>::convert(RA<f32>(0xFF88));
		static constexpr auto c11 = Colors<RGB<f32>>::convert(RGBA<f32>(0xFFFFFFFF));
		static constexpr auto c12 = Colors<RGB<f32>>::convert(RGBA<f32>(0xFFFFFF88));
		static_assert(RGB<u8>(c9) == RGB<u8>(0xFFFFFF));
		static_assert(RGB<u8>(c10) == RGB<u8>(0x888888));
		static_assert(RGB<u8>(c11) == RGB<u8>(0xFFFFFF));
		static_assert(RGB<u8>(c12) == RGB<u8>(0x888888));

		static constexpr auto c13 = Colors<RGBA<f32>>::convert(R<f32>(0xFF));
		static constexpr auto c14 = Colors<RGBA<f32>>::convert(RA<f32>(0xFF88));
		static constexpr auto c15 = Colors<RGBA<f32>>::convert(RGB<f32>(0xFFFFFF));
		static constexpr auto c16
			= Colors<RGBA<f32>>::convert(RGBA<f32>(0xFFFFFFFF));
		static constexpr auto c17
			= Colors<RGBA<f32>>::convert(RGBA<f32>(0xFFFFFF88));
		static_assert(RGBA<u8>(c13) == RGBA<u8>(0xFFFFFFFF));
		static_assert(RGBA<u8>(c14) == RGBA<u8>(0xFFFFFF88));
		static_assert(RGBA<u8>(c15) == RGBA<u8>(0xFFFFFFFF));
		static_assert(RGBA<u8>(c16) == RGBA<u8>(0xFFFFFFFF));
		static_assert(RGBA<u8>(c17) == RGBA<u8>(0xFFFFFF88));

		static constexpr auto c18 = Colors<R<f32>>::convert(RGB<f32>(0xF0F1F2));
		static constexpr auto c19 = Colors<R<f32>>::convert(RGBA<f32>(0xF0F1F288));
		static_assert(R<u8>(c18) == R<u8>(rgb_to_r(RGB<f32>(0xF0F1F2))));
		static_assert(R<u8>(c19) == R<u8>(rgba_to_r(RGBA<f32>(0xF0F1F288))));

		static constexpr auto c20 = Colors<RA<f32>>::convert(RGB<f32>(0xF0F1F2));
		static constexpr auto c21 = Colors<RA<f32>>::convert(RGBA<f32>(0xF0F1F288));
		static_assert(RA<u8>(c20) == RA<u8>(rgb_to_r(RGB<f32>(0xF0F1F2))));
		static_assert(RA<u8>(c21) == RA<u8>(rgba_to_ra(RGBA<f32>(0xF0F1F288))));
	}

#undef CHECK

	auto rgb_f32_to_rgb_u8
		= []<typename T = Tonemap::Default>(
			  RGB<f32> rgb, T tonemapper = Tonemap::tdefault) -> RGB<u8>
	{
		RGB<u8> out;
		out.r = tonemapper(rgb.r) * 255.f;
		out.g = tonemapper(rgb.g) * 255.f;
		out.b = tonemapper(rgb.b) * 255.f;

		return out;
	};

	auto rgba_f32_to_rgba_u8
		= []<typename T = Tonemap::Default>(
			  RGBA<f32> rgb, T tonemapper = Tonemap::tdefault) -> RGBA<u8>
	{
		RGBA<u8> out;
		out.r = tonemapper(rgb.r) * 255.f;
		out.g = tonemapper(rgb.g) * 255.f;
		out.b = tonemapper(rgb.b) * 255.f;
		out.a = rgb.a * 255.f;

		return out;
	};

#define CHECK(hex, Tonemapper, config)                                              \
	static_assert(                                                                  \
		Colors<RGB<u8>>::convert(                                                   \
			RGB<f32>(hex),                                                          \
			ColorConvertor<Tonemap::Tonemapper>{                                    \
				.tonemapper = Tonemap::Configs<Tonemap::Tonemapper>::config})       \
		== rgb_f32_to_rgb_u8(RGB<f32>(hex),                                         \
							 Tonemap::Configs<Tonemap::Tonemapper>::config))

	{
		std::println("convert (f32 -> u8)");
		test_convert_f32_to_u8(R<f32>(0xF0), RA<f32>(R<u8>(0xF0), 0x88));
		test_convert_f32_to_u8(RGB<f32>(0xF0F1F2),
							   RGBA<f32>(RGB<u8>(0xF0F1F2), 0x88));

		static constexpr auto c1 = Colors<R<u8>>::convert(RGB<f32>(0xF0F1F2));
		static constexpr auto c2 = Colors<R<u8>>::convert(RGBA<f32>(0xF0F1F288));
		static_assert(R<u8>(c1)
					  == Colors<R<u8>>::convert(rgb_f32_to_rgb_u8(0xF0F1F2)));
		static_assert(R<u8>(c2)
					  == Colors<R<u8>>::convert(rgba_f32_to_rgba_u8(0xF0F1F288)));

		static constexpr auto c3 = Colors<RA<u8>>::convert(RGB<f32>(0xF0F1F2));
		static constexpr auto c4 = Colors<RA<u8>>::convert(RGBA<f32>(0xF0F1F288));
		static_assert(RA<u8>(c3)
					  == Colors<RA<u8>>::convert(rgb_f32_to_rgb_u8(0xF0F1F2)));
		static_assert(RA<u8>(c4)
					  == Colors<RA<u8>>::convert(rgba_f32_to_rgba_u8(0xF0F1F288)));

		static constexpr auto c5 = Colors<RGB<u8>>::convert(R<f32>(0xFF));
		static constexpr auto c6 = Colors<RGB<u8>>::convert(RA<f32>(0xFF88));
		static_assert(RGB<u8>(c5) == RGB<u8>(rgb_f32_to_rgb_u8(0xFFFFFF)));
		static_assert(RGB<u8>(c6) == RGB<u8>(rgba_f32_to_rgba_u8(0xFFFFFF88)));

		static constexpr auto c7 = Colors<RGBA<u8>>::convert(R<f32>(0xFF));
		static constexpr auto c8 = Colors<RGBA<u8>>::convert(RA<f32>(0xFF88));
		static_assert(RGBA<u8>(c7) == RGBA<u8>(rgb_f32_to_rgb_u8(0xFFFFFF)));
		static_assert(RGBA<u8>(c8) == RGBA<u8>(rgba_f32_to_rgba_u8(0xFFFFFF88)));

		CHECK(0xFFFFFF, Hable, uncharted2_filmic);
		CHECK(0xFFFFFF, None, none);
	}

#undef CHECK

	static constexpr RA<u8> vec_ra = vec2<u8>{0xF0, 0xF1};
	static constexpr RGB<u8> vec_rgb = vec3<u8>{0xF0, 0xF1, 0xF2};
	static constexpr RGBA<u8> vec_rgba = vec4<u8>{0xF0, 0xF1, 0xF2, 0xF3};

	std::println("vecs to colors: {} {} {}", vec_ra, vec_rgb, vec_rgba);

	static constexpr RA<f32> vec_f32_ra = vec2<f32>{0.1f, 0.2f};
	static constexpr RGB<f32> vec_f32_rgb = vec3<f32>{0.1f, 0.2f, 0.3f};
	static constexpr RGBA<f32> vec_f32_rgba = vec4<f32>{0.1f, 0.2f, 0.3f, 0.4f};

	std::println("vecs to f32 colors: {} {} {}", vec_f32_ra, vec_f32_rgb,
				 vec_f32_rgba);

	return 0;
}
