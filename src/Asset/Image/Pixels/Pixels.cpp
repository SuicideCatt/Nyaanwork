module;

#include <Core/Defines.hpp>

#include <concepts>

export module Nyaanwork.Asset.Image:Pixel;

import Nyaanwork.Core.Math;
import Nyaanwork.Core.Types;

namespace Nyaanwork::Asset::Pixels
{
	template<std::same_as<u8>... Chs>
	constexpr u8 mid(Chs... chs)
	{ return static_cast<u8>((static_cast<u16>(chs) + ...) / sizeof...(chs)); }

	template<std::same_as<f32>... Chs>
	constexpr f32 mid(Chs... chs)
	{ return (static_cast<f64>(chs) + ...) / static_cast<f64>(sizeof...(chs)); }

	template<auto l, typename T>
	constexpr vec<l, T> clamp(vec<l, T> vec, T min, T max)
	{
		vec.x = Math::clamp(vec.x, min, max);
		vec.y = Math::clamp(vec.y, min, max);

		if constexpr (l >= 3)
			vec.z = Math::clamp(vec.z, min, max);

		if constexpr (l == 4)
			vec.w = Math::clamp(vec.w, min, max);

		return vec;
	}
}

export namespace Nyaanwork::Asset::Pixels
{
	enum class Channels : u8
	{
		// clang-format off
		r, ra, rgb, rgba
		// clang-format on
	};

	template<typename Type>
	struct R;
	template<typename Type>
	struct RA;
	template<typename Type>
	struct RGB;
	template<typename Type>
	struct RGBA;

	template<>
	struct R<u8> final
	{
		using Type = u8;

		constexpr R<u8>(u8 r = 0) noexcept : r(r) {}

		constexpr R<u8>(RA<u8> ra) noexcept;
		constexpr R<u8>(RGB<u8> rgb) noexcept;
		constexpr R<u8>(RGBA<u8> rgba) noexcept;

		constexpr R<u8>(R<f32> r) noexcept;
		constexpr R<u8>(RA<f32> ra) noexcept;
		constexpr R<u8>(RGB<f32> rgb) noexcept;
		constexpr R<u8>(RGBA<f32> rgba) noexcept;

		constexpr R<u8>(const R<u8>&) = default;
		constexpr R<u8>& operator=(const R<u8>&) = default;

		constexpr auto operator<=>(const R<u8>& oth) NYAAN_CNOEX = default;

		constexpr u8 hex() NYAAN_CNOEX { return r; }

		constexpr explicit operator u8() NYAAN_CNOEX { return r; }
		constexpr explicit operator u16() NYAAN_CNOEX { return static_cast<u16>(r); }
		constexpr explicit operator u32() NYAAN_CNOEX { return static_cast<u32>(r); }
		constexpr explicit operator u64() NYAAN_CNOEX { return static_cast<u64>(r); }
		constexpr explicit operator u128() NYAAN_CNOEX
		{ return static_cast<u128>(r); }

		constexpr explicit operator f32() NYAAN_CNOEX
		{ return static_cast<f32>(r) / 255_f32; }
		constexpr explicit operator f64() NYAAN_CNOEX
		{ return static_cast<f64>(r) / 255_f64; }
		constexpr explicit operator f128() NYAAN_CNOEX
		{ return static_cast<f128>(r) / 255_f128; }

		static constexpr auto channels = Channels::r;
		u8 r = 0;
	};

	template<>
	struct R<f32> final
	{
		using Type = f32;

		constexpr R<f32>(i32 r) noexcept : R<f32>(R<u8>(r)) {}

		constexpr R<f32>(f32 r = 0.f) noexcept : r(r) {}

		constexpr R<f32>(RA<f32> ra) noexcept;
		constexpr R<f32>(RGB<f32> rgb) noexcept;
		constexpr R<f32>(RGBA<f32> rgba) noexcept;

		constexpr R<f32>(R<u8> r) noexcept;
		constexpr R<f32>(RA<u8> ra) noexcept;
		constexpr R<f32>(RGB<u8> rgb) noexcept;
		constexpr R<f32>(RGBA<u8> rgba) noexcept;

		constexpr R<f32>(const R<f32>&) = default;
		constexpr R<f32>& operator=(const R<f32>&) = default;

		constexpr auto operator<=>(const R<f32>& oth) NYAAN_CNOEX = default;

		constexpr u8 hex() NYAAN_CNOEX
		{ return static_cast<u8>(Math::clamp(r, 0.f, 1.f) * 255_f32); }

		constexpr explicit operator u8() NYAAN_CNOEX { return hex(); }
		constexpr explicit operator u16() NYAAN_CNOEX
		{ return static_cast<u16>(hex()); }
		constexpr explicit operator u32() NYAAN_CNOEX
		{ return static_cast<u32>(hex()); }
		constexpr explicit operator u64() NYAAN_CNOEX
		{ return static_cast<u64>(hex()); }
		constexpr explicit operator u128() NYAAN_CNOEX
		{ return static_cast<u128>(hex()); }

		constexpr explicit operator f32() NYAAN_CNOEX { return r; }
		constexpr explicit operator f64() NYAAN_CNOEX { return static_cast<f64>(r); }
		constexpr explicit operator f128() NYAAN_CNOEX
		{ return static_cast<f128>(r); }

		static constexpr auto channels = Channels::r;
		f32 r = 0.f;
	};

	template<>
	struct RA<u8>
	{
		using Type = u8;

		constexpr RA<u8>(i32 hex = 0x00FF) noexcept
			: RA<u8>((hex & 0xFF00) >> (8 * 1), (hex & 0x00FF) >> (8 * 0))
		{}

		constexpr RA<u8>(u8 r, u8 a) noexcept : r(r), a(a) {}
		constexpr RA<u8>(vec2<u8> vec) noexcept : r(vec.x), a(vec.y) {}

		constexpr RA<u8>(R<u8> r, u8 a = 255) noexcept;
		constexpr RA<u8>(RGB<u8> rgb, u8 a = 255) noexcept;
		constexpr RA<u8>(RGBA<u8> rgba) noexcept;

		constexpr RA<u8>(R<f32> r, f32 a = 1.f) noexcept;
		constexpr RA<u8>(RA<f32> ra) noexcept;
		constexpr RA<u8>(RGB<f32> rgb, f32 a = 1.f) noexcept;
		constexpr RA<u8>(RGBA<f32> rgba) noexcept;

		constexpr RA<u8>(const RA<u8>&) = default;
		constexpr RA<u8>& operator=(const RA<u8>&) = default;

		constexpr auto operator<=>(const RA<u8>& oth) NYAAN_CNOEX = default;

		constexpr u16 hex() NYAAN_CNOEX
		{
			return ((static_cast<u16>(r) << (8 * 1))
					| (static_cast<u16>(a) << (8 * 0)));
		}

		constexpr explicit operator vec2<u8>() NYAAN_CNOEX { return vec2<u8>(r, a); }
		constexpr explicit operator vec2<u16>() NYAAN_CNOEX
		{ return vec2<u16>(r, a); }
		constexpr explicit operator vec2<u32>() NYAAN_CNOEX
		{ return vec2<u32>(r, a); }
		constexpr explicit operator vec2<u64>() NYAAN_CNOEX
		{ return vec2<u64>(r, a); }
		constexpr explicit operator vec2<u128>() NYAAN_CNOEX
		{ return vec2<u128>(r, a); }

		constexpr explicit operator vec2<f32>() NYAAN_CNOEX
		{ return vec2<f32>(r, a) / 255_f32; }
		constexpr explicit operator vec2<f64>() NYAAN_CNOEX
		{ return vec2<f64>(r, a) / 255_f64; }
		constexpr explicit operator vec2<f128>() NYAAN_CNOEX
		{ return vec2<f128>(r, a) / 255_f128; }

		static constexpr auto channels = Channels::ra;
		u8 r = 0, a = 255;
	};

	template<>
	struct RA<f32>
	{
		using Type = f32;

		constexpr RA<f32>(i32 hex = 0x00FF) noexcept : RA<f32>(RA<u8>(hex)) {}

		constexpr RA<f32>(f32 r, f32 a) noexcept : r(r), a(a) {}
		constexpr RA<f32>(vec2<f32> vec) noexcept : r(vec.x), a(vec.y) {}

		constexpr RA<f32>(R<f32> r, f32 a = 1.f) noexcept;
		constexpr RA<f32>(RGB<f32> rgb, f32 a = 1.f) noexcept;
		constexpr RA<f32>(RGBA<f32> rgba) noexcept;

		constexpr RA<f32>(R<u8> r, u8 a = 255) noexcept;
		constexpr RA<f32>(RA<u8> ra) noexcept;
		constexpr RA<f32>(RGB<u8> rgb, u8 a = 255) noexcept;
		constexpr RA<f32>(RGBA<u8> rgba) noexcept;

		constexpr RA<f32>(const RA<f32>&) = default;
		constexpr RA<f32>& operator=(const RA<f32>&) = default;

		constexpr auto operator<=>(const RA<f32>& oth) NYAAN_CNOEX = default;

		constexpr u16 hex() NYAAN_CNOEX { return RA<u8>(*this).hex(); }

		constexpr explicit operator vec2<u8>() NYAAN_CNOEX
		{ return clamp(vec2<f32>(r, a), 0.f, 1.f) * 255_f32; }
		constexpr explicit operator vec2<u16>() NYAAN_CNOEX
		{ return vec2<u16>(static_cast<vec2<u8>>(*this)); }
		constexpr explicit operator vec2<u32>() NYAAN_CNOEX
		{ return vec2<u32>(static_cast<vec2<u8>>(*this)); }
		constexpr explicit operator vec2<u64>() NYAAN_CNOEX
		{ return vec2<u64>(static_cast<vec2<u8>>(*this)); }
		constexpr explicit operator vec2<u128>() NYAAN_CNOEX
		{ return vec2<u128>(static_cast<vec2<u8>>(*this)); }

		constexpr explicit operator vec2<f32>() NYAAN_CNOEX
		{ return vec2<f32>(r, a); }
		constexpr explicit operator vec2<f64>() NYAAN_CNOEX
		{ return vec2<f64>(r, a); }
		constexpr explicit operator vec2<f128>() NYAAN_CNOEX
		{ return vec2<f128>(r, a); }

		static constexpr auto channels = Channels::ra;
		f32 r = 0.f, a = 1.f;
	};

	template<>
	struct RGB<u8> final
	{
		using Type = u8;

		constexpr RGB<u8>(i32 hex = 0x000000) noexcept
			: RGB<u8>((hex & 0xFF0000) >> (8 * 2), (hex & 0x00FF00) >> (8 * 1),
					  (hex & 0x0000FF) >> (8 * 0))
		{}

		constexpr RGB<u8>(u8 r, u8 g, u8 b) noexcept : r(r), g(g), b(b) {}
		constexpr RGB<u8>(vec3<u8> vec) noexcept : r(vec.x), g(vec.y), b(vec.z) {}

		constexpr RGB<u8>(R<u8> r) noexcept;
		constexpr RGB<u8>(RA<u8> ra) noexcept;
		constexpr RGB<u8>(RGBA<u8> rgba) noexcept;

		constexpr RGB<u8>(R<f32> r) noexcept;
		constexpr RGB<u8>(RA<f32> ra) noexcept;
		constexpr RGB<u8>(RGB<f32> rgb) noexcept;
		constexpr RGB<u8>(RGBA<f32> rgba) noexcept;

		constexpr auto operator<=>(const RGB<u8>& oth) NYAAN_CNOEX = default;

		constexpr u32 hex() NYAAN_CNOEX
		{
			return ((static_cast<u32>(r) << (8 * 2))
					| (static_cast<u32>(g) << (8 * 1))
					| (static_cast<u32>(b) << (8 * 0)));
		}

		constexpr explicit operator vec3<u8>() NYAAN_CNOEX
		{ return vec3<u8>(r, g, b); }
		constexpr explicit operator vec3<u16>() NYAAN_CNOEX
		{ return vec3<u16>(r, g, b); }
		constexpr explicit operator vec3<u32>() NYAAN_CNOEX
		{ return vec3<u32>(r, g, b); }
		constexpr explicit operator vec3<u64>() NYAAN_CNOEX
		{ return vec3<u64>(r, g, b); }
		constexpr explicit operator vec3<u128>() NYAAN_CNOEX
		{ return vec3<u128>(r, g, b); }

		constexpr explicit operator vec3<f32>() NYAAN_CNOEX
		{ return vec3<f32>(r, g, b) / 255_f32; }
		constexpr explicit operator vec3<f64>() NYAAN_CNOEX
		{ return vec3<f64>(r, g, b) / 255_f64; }
		constexpr explicit operator vec3<f128>() NYAAN_CNOEX
		{ return vec3<f128>(r, g, b) / 255_f128; }

		static constexpr auto channels = Channels::rgb;
		u8 r = 0, g = 0, b = 0;
	};

	template<>
	struct RGB<f32> final
	{
		using Type = f32;

		constexpr RGB<f32>(i32 hex = 0x000000) noexcept : RGB<f32>(RGB<u8>(hex)) {}

		constexpr RGB<f32>(f32 r, f32 g, f32 b) noexcept : r(r), g(g), b(b) {}
		constexpr RGB<f32>(vec3<f32> vec) noexcept : r(vec.x), g(vec.y), b(vec.z) {}

		constexpr RGB<f32>(R<f32> r) noexcept;
		constexpr RGB<f32>(RA<f32> ra) noexcept;
		constexpr RGB<f32>(RGBA<f32> rgba) noexcept;

		constexpr RGB<f32>(R<u8> r) noexcept;
		constexpr RGB<f32>(RA<u8> ra) noexcept;
		constexpr RGB<f32>(RGB<u8> rgb) noexcept;
		constexpr RGB<f32>(RGBA<u8> rgba) noexcept;

		constexpr auto operator<=>(const RGB<f32>& oth) NYAAN_CNOEX = default;

		constexpr u32 hex() NYAAN_CNOEX { return RGB<u8>(*this).hex(); }

		constexpr explicit operator vec3<u8>() NYAAN_CNOEX
		{ return clamp(vec3<f32>(r, g, b), 0.f, 1.f) * 255_f32; }
		constexpr explicit operator vec3<u16>() NYAAN_CNOEX
		{ return vec3<u16>(static_cast<vec3<u8>>(*this)); }
		constexpr explicit operator vec3<u32>() NYAAN_CNOEX
		{ return vec3<u32>(static_cast<vec3<u8>>(*this)); }
		constexpr explicit operator vec3<u64>() NYAAN_CNOEX
		{ return vec3<u64>(static_cast<vec3<u8>>(*this)); }
		constexpr explicit operator vec3<u128>() NYAAN_CNOEX
		{ return vec3<u128>(static_cast<vec3<u8>>(*this)); }

		constexpr explicit operator vec3<f32>() NYAAN_CNOEX
		{ return vec3<f32>(r, g, b); }
		constexpr explicit operator vec3<f64>() NYAAN_CNOEX
		{ return vec3<f64>(r, g, b); }
		constexpr explicit operator vec3<f128>() NYAAN_CNOEX
		{ return vec3<f128>(r, g, b); }

		static constexpr auto channels = Channels::rgb;
		f32 r = 0.f, g = 0.f, b = 0.f;
	};

	template<>
	struct RGBA<u8> final
	{
		using Type = u8;

		constexpr RGBA<u8>(i32 hex = 0x000000FF) noexcept
			: RGBA<u8>((hex & 0xFF000000) >> (8 * 3), (hex & 0x00FF0000) >> (8 * 2),
					   (hex & 0x0000FF00) >> (8 * 1), (hex & 0x000000FF) >> (8 * 0))
		{}

		constexpr RGBA<u8>(u8 r, u8 g, u8 b, u8 a) noexcept : r(r), g(g), b(b), a(a)
		{}
		constexpr RGBA<u8>(vec4<u8> vec) noexcept
			: r(vec.x), g(vec.y), b(vec.z), a(vec.w)
		{}

		constexpr RGBA<u8>(R<u8> r, u8 a = 255) noexcept;
		constexpr RGBA<u8>(RA<u8> ra) noexcept;
		constexpr RGBA<u8>(RGB<u8> rgb, u8 a = 255) noexcept;

		constexpr RGBA<u8>(R<f32> r, f32 a = 1.f) noexcept;
		constexpr RGBA<u8>(RA<f32> ra) noexcept;
		constexpr RGBA<u8>(RGB<f32> rgb, f32 a = 1.f) noexcept;
		constexpr RGBA<u8>(RGBA<f32> rgba) noexcept;

		constexpr auto operator<=>(const RGBA<u8>& oth) NYAAN_CNOEX = default;

		constexpr u32 hex() NYAAN_CNOEX
		{
			return ((static_cast<u32>(r) << (8 * 3))
					| (static_cast<u32>(g) << (8 * 2))
					| (static_cast<u32>(b) << (8 * 1))
					| (static_cast<u32>(a) << (8 * 0)));
		}

		constexpr explicit operator vec4<u8>() NYAAN_CNOEX
		{ return vec4<u8>(r, g, b, a); }
		constexpr explicit operator vec4<u16>() NYAAN_CNOEX
		{ return vec4<u16>(r, g, b, a); }
		constexpr explicit operator vec4<u32>() NYAAN_CNOEX
		{ return vec4<u32>(r, g, b, a); }
		constexpr explicit operator vec4<u64>() NYAAN_CNOEX
		{ return vec4<u64>(r, g, b, a); }
		constexpr explicit operator vec4<u128>() NYAAN_CNOEX
		{ return vec4<u128>(r, g, b, a); }

		constexpr explicit operator vec4<f32>() NYAAN_CNOEX
		{ return vec4<f32>(r, g, b, a) / 255_f32; }
		constexpr explicit operator vec4<f64>() NYAAN_CNOEX
		{ return vec4<f64>(r, g, b, a) / 255_f64; }
		constexpr explicit operator vec4<f128>() NYAAN_CNOEX
		{ return vec4<f128>(r, g, b, a) / 255_f128; }

		static constexpr auto channels = Channels::rgba;
		u8 r = 0, g = 0, b = 0, a = 255;
	};

	template<>
	struct RGBA<f32> final
	{
		using Type = f32;

		constexpr RGBA<f32>(i32 hex = 0x000000FF) noexcept : RGBA<f32>(RGBA<u8>(hex))
		{}

		constexpr RGBA<f32>(f32 r, f32 g, f32 b, f32 a) noexcept
			: r(r), g(g), b(b), a(a)
		{}
		constexpr RGBA<f32>(vec4<f32> vec) noexcept
			: r(vec.x), g(vec.y), b(vec.z), a(vec.w)
		{}

		constexpr RGBA<f32>(R<f32> r, f32 a = 255) noexcept;
		constexpr RGBA<f32>(RA<f32> ra) noexcept;
		constexpr RGBA<f32>(RGB<f32> rgb, f32 a = 255) noexcept;

		constexpr RGBA<f32>(R<u8> r, u8 a = 255) noexcept;
		constexpr RGBA<f32>(RA<u8> ra) noexcept;
		constexpr RGBA<f32>(RGB<u8> rgb, u8 a = 255) noexcept;
		constexpr RGBA<f32>(RGBA<u8> rgba) noexcept;

		constexpr auto operator<=>(const RGBA<f32>& oth) NYAAN_CNOEX = default;

		constexpr u32 hex() NYAAN_CNOEX { return RGBA<u8>(*this).hex(); }

		constexpr explicit operator vec4<u8>() NYAAN_CNOEX
		{ return clamp(vec4<f32>(r, g, b, a), 0.f, 1.f) * 255_f32; }
		constexpr explicit operator vec4<u16>() NYAAN_CNOEX
		{ return vec4<u16>(static_cast<vec4<u8>>(*this)); }
		constexpr explicit operator vec4<u32>() NYAAN_CNOEX
		{ return vec4<u32>(static_cast<vec4<u8>>(*this)); }
		constexpr explicit operator vec4<u64>() NYAAN_CNOEX
		{ return vec4<u64>(static_cast<vec4<u8>>(*this)); }
		constexpr explicit operator vec4<u128>() NYAAN_CNOEX
		{ return vec4<u128>(static_cast<vec4<u8>>(*this)); }

		constexpr explicit operator vec4<f32>() NYAAN_CNOEX
		{ return vec4<f32>(r, g, b, a); }
		constexpr explicit operator vec4<f64>() NYAAN_CNOEX
		{ return vec4<f64>(r, g, b, a); }
		constexpr explicit operator vec4<f128>() NYAAN_CNOEX
		{ return vec4<f128>(r, g, b, a); }

		static constexpr auto channels = Channels::rgba;
		f32 r = 0.f, g = 0.f, b = 0.f, a = 1.f;
	};

	constexpr R<u8>::R(RA<u8> ra) noexcept : R<u8>(RA<f32>(ra)) {}
	constexpr R<u8>::R(RGB<u8> rgb) noexcept : R<u8>(mid(rgb.r, rgb.g, rgb.b)) {}
	constexpr R<u8>::R(RGBA<u8> rgba) noexcept : R<u8>(RA<u8>(rgba)) {}

	constexpr R<u8>::R(R<f32> r) noexcept : R<u8>(static_cast<u8>(r)) {}
	constexpr R<u8>::R(RA<f32> ra) noexcept : R<u8>(R<f32>(ra)) {}
	constexpr R<u8>::R(RGB<f32> rgb) noexcept : R<u8>(R<f32>(rgb)) {}
	constexpr R<u8>::R(RGBA<f32> rgba) noexcept : R<u8>(RA<u8>(rgba)) {}

	constexpr R<f32>::R(RA<f32> ra) noexcept : R<f32>(ra.r * ra.a) {}
	constexpr R<f32>::R(RGB<f32> rgb) noexcept : R<f32>(mid(rgb.r, rgb.g, rgb.b)) {}
	constexpr R<f32>::R(RGBA<f32> rgba) noexcept : R<f32>(RA<f32>(rgba)) {}

	constexpr R<f32>::R(R<u8> r) noexcept : R<f32>(static_cast<f32>(r)) {}
	constexpr R<f32>::R(RA<u8> ra) noexcept : R<f32>(RA<f32>(ra)) {}
	constexpr R<f32>::R(RGB<u8> rgb) noexcept : R<f32>(RGB<f32>(rgb)) {}
	constexpr R<f32>::R(RGBA<u8> rgba) noexcept : R<f32>(RGBA<f32>(rgba)) {}

	constexpr RA<u8>::RA(R<u8> r, u8 a) noexcept : RA<u8>(r.r, a) {}
	constexpr RA<u8>::RA(RGB<u8> rgb, u8 a) noexcept : RA<u8>(R<u8>(rgb), a) {}
	constexpr RA<u8>::RA(RGBA<u8> rgba) noexcept
		: RA<u8>(mid(rgba.r, rgba.g, rgba.b), rgba.a)
	{}

	constexpr RA<u8>::RA(R<f32> r, f32 a) noexcept : RA<u8>(RA<f32>(r, a)) {}
	constexpr RA<u8>::RA(RA<f32> ra) noexcept : RA<u8>(static_cast<vec2<u8>>(ra)) {}
	constexpr RA<u8>::RA(RGB<f32> rgb, f32 a) noexcept : RA<u8>(R<f32>(rgb), a) {}
	constexpr RA<u8>::RA(RGBA<f32> rgba) noexcept : RA<u8>(RA<f32>(rgba)) {}

	constexpr RA<f32>::RA(R<f32> r, f32 a) noexcept : RA<f32>(r.r, a) {}
	constexpr RA<f32>::RA(RGB<f32> rgb, f32 a) noexcept : RA<f32>(R<f32>(rgb), a) {}
	constexpr RA<f32>::RA(RGBA<f32> rgba) noexcept
		: RA<f32>(mid(rgba.r, rgba.g, rgba.b), rgba.a)
	{}

	constexpr RA<f32>::RA(R<u8> r, u8 a) noexcept : RA<f32>(RA<u8>(r, a)) {}
	constexpr RA<f32>::RA(RA<u8> ra) noexcept : RA<f32>(static_cast<vec2<f32>>(ra))
	{}
	constexpr RA<f32>::RA(RGB<u8> rgb, u8 a) noexcept : RA<f32>(R<u8>(rgb), a) {}
	constexpr RA<f32>::RA(RGBA<u8> rgba) noexcept : RA<f32>(RA<u8>(rgba)) {}

	constexpr RGB<u8>::RGB(R<u8> r) noexcept : RGB<u8>(r.r, r.r, r.r) {}
	constexpr RGB<u8>::RGB(RA<u8> ra) noexcept : RGB<u8>(R<u8>(ra)) {}
	constexpr RGB<u8>::RGB(RGBA<u8> rgba) noexcept : RGB<u8>(RGB<f32>(rgba)) {}

	constexpr RGB<u8>::RGB(R<f32> r) noexcept : RGB<u8>(RGB<f32>(r)) {}
	constexpr RGB<u8>::RGB(RA<f32> ra) noexcept : RGB<u8>(RGBA<f32>(ra)) {}
	constexpr RGB<u8>::RGB(RGB<f32> rgb) noexcept
		: RGB<u8>(static_cast<vec3<u8>>(rgb))
	{}
	constexpr RGB<u8>::RGB(RGBA<f32> rgba) noexcept : RGB<u8>(RGBA<u8>(rgba)) {}

	constexpr RGB<f32>::RGB(R<f32> r) noexcept : RGB<f32>(r.r, r.r, r.r) {}
	constexpr RGB<f32>::RGB(RA<f32> ra) noexcept : RGB<f32>(R<f32>(ra)) {}
	constexpr RGB<f32>::RGB(RGBA<f32> rgba) noexcept
		: RGB<f32>(vec3<f32>(rgba.r, rgba.g, rgba.b) * rgba.a)
	{}

	constexpr RGB<f32>::RGB(R<u8> r) noexcept : RGB<f32>(R<f32>(r)) {}
	constexpr RGB<f32>::RGB(RA<u8> ra) noexcept : RGB<f32>(R<u8>(ra)) {}
	constexpr RGB<f32>::RGB(RGB<u8> rgb) noexcept
		: RGB<f32>(static_cast<vec3<f32>>(rgb))
	{}
	constexpr RGB<f32>::RGB(RGBA<u8> rgba) noexcept : RGB<f32>(RGBA<f32>(rgba)) {}

	constexpr RGBA<u8>::RGBA(R<u8> r, u8 a) noexcept : RGBA<u8>(RA<u8>(r, a)) {}
	constexpr RGBA<u8>::RGBA(RA<u8> ra) noexcept : RGBA<u8>(ra.r, ra.r, ra.r, ra.a)
	{}
	constexpr RGBA<u8>::RGBA(RGB<u8> rgb, u8 a) noexcept
		: RGBA<u8>(rgb.r, rgb.g, rgb.b, a)
	{}

	constexpr RGBA<u8>::RGBA(R<f32> r, f32 a) noexcept : RGBA<u8>(RA<f32>(r, a)) {}
	constexpr RGBA<u8>::RGBA(RA<f32> ra) noexcept : RGBA<u8>(RGBA<f32>(ra)) {}
	constexpr RGBA<u8>::RGBA(RGB<f32> rgb, f32 a) noexcept
		: RGBA<u8>(RGBA<f32>(rgb, a))
	{}
	constexpr RGBA<u8>::RGBA(RGBA<f32> rgba) noexcept
		: RGBA<u8>(static_cast<vec4<u8>>(rgba))
	{}

	constexpr RGBA<f32>::RGBA(R<f32> r, f32 a) noexcept : RGBA<f32>(RA<f32>(r, a)) {}
	constexpr RGBA<f32>::RGBA(RA<f32> ra) noexcept
		: RGBA<f32>(ra.r, ra.r, ra.r, ra.a)
	{}
	constexpr RGBA<f32>::RGBA(RGB<f32> rgb, f32 a) noexcept
		: RGBA<f32>(rgb.r, rgb.g, rgb.b, a)
	{}

	constexpr RGBA<f32>::RGBA(R<u8> r, u8 a) noexcept : RGBA<f32>(RA<u8>(r, a)) {}
	constexpr RGBA<f32>::RGBA(RA<u8> ra) noexcept : RGBA<f32>(RA<f32>(ra)) {}
	constexpr RGBA<f32>::RGBA(RGB<u8> rgb, u8 a) noexcept
		: RGBA<f32>(RGBA<u8>(rgb, a))
	{}
	constexpr RGBA<f32>::RGBA(RGBA<u8> rgba) noexcept
		: RGBA<f32>(static_cast<vec4<f32>>(rgba))
	{}
}

namespace Nyaanwork::Asset::Pixels
{
	template<Channels channels, typename Type>
	struct PixelT;

	template<typename _Type>
	struct PixelT<Channels::r, _Type>
	{
		using Type = R<_Type>;
	};

	template<typename _Type>
	struct PixelT<Channels::ra, _Type>
	{
		using Type = RA<_Type>;
	};

	template<typename _Type>
	struct PixelT<Channels::rgb, _Type>
	{
		using Type = RGB<_Type>;
	};

	template<typename _Type>
	struct PixelT<Channels::rgba, _Type>
	{
		using Type = RGBA<_Type>;
	};
}

export namespace Nyaanwork::Asset::Pixels
{
	template<Channels channels, typename Type>
	using Pixel = PixelT<channels, Type>::Type;

	template<typename Pixel>
	concept is_pixel
		= std::same_as<Pixel, R<u8>> || std::same_as<Pixel, R<f32>>
		  || std::same_as<Pixel, RA<u8>> || std::same_as<Pixel, RA<f32>>
		  || std::same_as<Pixel, RGB<u8>> || std::same_as<Pixel, RGB<f32>>
		  || std::same_as<Pixel, RGBA<u8>> || std::same_as<Pixel, RGBA<f32>>;

	template<typename Pixel>
	concept is_single_color
		= is_pixel<Pixel>
		  && (Pixel::channels == Channels::r || Pixel::channels == Channels::ra);

	template<typename Pixel>
	concept is_multi_color
		= is_pixel<Pixel>
		  && (Pixel::channels == Channels::rgb || Pixel::channels == Channels::rgba);

	template<typename Pixel>
	concept is_contains_alpha
		= is_pixel<Pixel>
		  && (Pixel::channels == Channels::ra || Pixel::channels == Channels::rgba);

	template<typename Pixel, typename Type>
	concept is_pixel_type
		= is_pixel<Pixel> && std::same_as<typename Pixel::Type, Type>;

	template<typename Pixel>
	concept is_u8_pixel = is_pixel_type<Pixel, u8>;

	template<typename Pixel>
	concept is_f32_pixel = is_pixel_type<Pixel, f32>;
}
