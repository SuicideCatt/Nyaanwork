module;

#include <Core/Defines.hpp>
#include <Nyaanwork/Asset.hpp>

#include <concepts>
#include <iterator>

export module Nyaanwork.Asset.Image:Colors;
import :Pixel;

import Nyaanwork.Core.Types;

export namespace Nyaanwork::Asset::ITU_R
{
	constexpr vec3<f64> none = {1.0, 1.0, 1.0};

	constexpr vec3<f64> r601 = {0.299, 0.587, 0.114};
	constexpr vec3<f64> r709 = {0.2126, 0.7152, 0.0722};
	constexpr vec3<f64> r2020 = {0.2627, 0.678, 0.0593};

	constexpr vec3<f64> rdefault = NYAANWORK_ASSET_IMAGE_ITU_R;
}

export namespace Nyaanwork::Asset::Tonemap
{
	template<typename Tonemapper>
	struct Configs;

	struct None
	{
		constexpr f32 tonemap(f32 color) NYAAN_CNOEX { return color; }
		constexpr f32 operator()(f32 color) NYAAN_CNOEX { return tonemap(color); }
	};

	template<>
	struct Configs<None>
	{
		static constexpr None none = {};
	};

	struct Hable
	{
		constexpr f32 tonemap(f32 color) NYAAN_CNOEX
		{
			auto partial = [this](f32 color)
			{
				auto shoulder_strength = this->shoulder_strength * color;

				auto p1
					= color * (shoulder_strength + linear_strength * linear_angle)
					  + toe_strength * toe_numerator;
				auto p2 = color * (shoulder_strength + linear_strength)
						  + toe_strength * toe_denominator;
				return (p1 / p2) - toe_numerator / toe_denominator;
			};

			return partial(color * exposure_bias) / partial(white_point);
		}
		constexpr f32 operator()(f32 color) NYAAN_CNOEX
		{ return libm_pow(tonemap(color), 1.f / 2.2f); }

		f32 shoulder_strength = 1.f;

		f32 linear_strength = 1.f;
		f32 linear_angle = 1.f;

		f32 toe_strength = 1.f;
		f32 toe_numerator = 1.f;
		f32 toe_denominator = 1.f;

		f32 white_point = 1.f;
		f32 exposure_bias = 1.f;
	};

	template<>
	struct Configs<Hable>
	{
		static constexpr Hable uncharted2_filmic = {
			.shoulder_strength = 0.15f,
			.linear_strength = 0.5f,
			.linear_angle = 0.1f,
			.toe_strength = 0.2f,
			.toe_numerator = 0.02f,
			.toe_denominator = 0.3f,
			.white_point = 11.2f,
			.exposure_bias = 2.f,
		};
	};

	using Default = NYAANWORK_ASSET_IMAGE_TONEMAPPER;
	constexpr auto tdefault
		= Configs<Default>::NYAANWORK_ASSET_IMAGE_TONEMAPPER_CONFIG;
}

namespace Nyaanwork::Asset
{
	template<typename Type>
	struct GetAlternativeType;

	template<>
	struct GetAlternativeType<u8>
	{
		using Type = f32;
	};

	template<>
	struct GetAlternativeType<f32>
	{
		using Type = u8;
	};
}

export namespace Nyaanwork::Asset
{
	template<typename Tonemapper = Tonemap::Default>
	struct ColorConvertor
	{
		template<typename Type>
		using GetAlternativeType = typename GetAlternativeType<Type>::Type;

		template<typename Type>
		constexpr Pixels::R<Type> rgb_to_r(Pixels::RGB<Type> rgb) noexcept
		{
			auto [r, g, b] = vec3<f64>(rgb.r, rgb.g, rgb.b) * weights;
			return static_cast<Type>((r + g + b) / 3_f64);
		}

		template<Pixels::is_pixel Pixel>
		constexpr Pixels::Pixel<Pixel::channels,
								GetAlternativeType<typename Pixel::Type>>
		between_types(Pixel pixel) noexcept
		{
			auto convert_color_channel = [this]<typename T>(T in)
			{
				if constexpr (std::same_as<T, f32>)
					return static_cast<u8>(Pixels::R<f32>(tonemapper(in)));
				else
					return static_cast<f32>(Pixels::R<u8>(in));
			};

			auto convert_alpha_channel = []<typename T>(T in)
			{
				if constexpr (std::same_as<T, f32>)
					return static_cast<u8>(Pixels::R<f32>(in));
				else
					return static_cast<f32>(Pixels::R<u8>(in));
			};

			Pixels::Pixel<Pixel::channels, GetAlternativeType<typename Pixel::Type>>
				out;
			out.r = convert_color_channel(pixel.r);

			if constexpr (Pixels::is_multi_color<Pixel>)
			{
				out.g = convert_color_channel(pixel.g);
				out.b = convert_color_channel(pixel.b);
			}

			if constexpr (Pixels::is_contains_alpha<Pixel>)
				out.a = convert_alpha_channel(pixel.a);

			return out;
		}

		vec3<f64> weights = ITU_R::rdefault;
		Tonemapper tonemapper = Tonemap::tdefault;
	};

	template<Pixels::is_pixel Pixel>
	struct Colors;
}

namespace Nyaanwork::Asset
{
	template<Pixels::is_pixel Pixel>
	struct BaseColors;

	template<Pixels::is_single_color Pixel>
	struct BaseColors<Pixel>
	{
		static constexpr ColorConvertor<> default_convertor = {};

		static constexpr Pixel black = Pixels::R<u8>(0);
		static constexpr Pixel white = Pixels::R<u8>(255);

		static constexpr Pixel dark_gray = Pixels::R<u8>(0x70);
		static constexpr Pixel light_gray = Pixels::R<u8>(0xD3);

		static constexpr Pixel null = Pixel(0);

		template<Pixels::is_single_color _Pixel,
				 typename Tonemapper = Tonemap::Default>
			requires(std::same_as<typename _Pixel::Type, typename Pixel::Type>)
		static constexpr Pixel convert(_Pixel pixel,
									   ColorConvertor<Tonemapper> convertor
									   = default_convertor) noexcept
		{ return pixel; }

		template<Pixels::is_pixel _Pixel, typename Tonemapper = Tonemap::Default>
			requires(!std::same_as<typename _Pixel::Type, typename Pixel::Type>)
		static constexpr Pixel convert(_Pixel pixel,
									   ColorConvertor<Tonemapper> convertor
									   = default_convertor) noexcept
		{
			using C = ColorConvertor<Tonemapper>;

			using ThisAltType =
				typename C::template GetAlternativeType<typename Pixel::Type>;
			using ThisAlt = Pixels::Pixel<Pixel::channels, ThisAltType>;

			if constexpr (std::same_as<ThisAlt, _Pixel>)
			{
				return convertor.between_types(pixel);
			}
			else
			{
				using AltType =
					typename C::template GetAlternativeType<typename _Pixel::Type>;
				using Alt = Pixels::Pixel<_Pixel::channels, AltType>;
				auto p1 = Colors<Alt>::convert(pixel, convertor);
				auto p2 = Colors<Pixel>::convert(p1, convertor);
				return p2;
			}
		}

		template<typename Input, typename Output,
				 typename Tonemapper = Tonemap::Default,
				 typename OutputVT = std::iterator_traits<Output>::value_type>
			requires(std::same_as<OutputVT, Pixel>)
		static constexpr void
		convert(const Input i_begin, const Input i_end, Output o_begin,
				ColorConvertor<Tonemapper> convertor = default_convertor) noexcept
		{
			for (auto itr = i_begin; itr != i_end; ++itr)
				*(o_begin++) = Colors<Pixel>::convert(*itr, convertor);
		}
	};

	template<Pixels::is_multi_color Pixel>
	struct BaseColors<Pixel>
	{
		static constexpr ColorConvertor<> default_convertor = {};

		static constexpr Pixel black = Pixels::RGB<u8>(0x000000);
		static constexpr Pixel white = Pixels::RGB<u8>(0xFFFFFF);

		static constexpr Pixel dark_gray = Pixels::RGB<u8>(0x707070);
		static constexpr Pixel light_gray = Pixels::RGB<u8>(0xD3D3D3);

		static constexpr Pixel red = Pixels::RGB<u8>(0xFF0000);
		static constexpr Pixel green = Pixels::RGB<u8>(0x00FF00);
		static constexpr Pixel blue = Pixels::RGB<u8>(0x0000FF);

		static constexpr Pixel yellow = Pixels::RGB<u8>(0xFFFF00);
		static constexpr Pixel magenta = Pixels::RGB<u8>(0xFF00FF);
		static constexpr Pixel cyan = Pixels::RGB<u8>(0x00FFFF);

		static constexpr Pixel light_red = Pixels::RGB<u8>(0xFF7272);
		static constexpr Pixel light_green = Pixels::RGB<u8>(0x72FF72);
		static constexpr Pixel light_blue = Pixels::RGB<u8>(0x7272FF);

		static constexpr Pixel light_yellow = Pixels::RGB<u8>(0xFFFF72);
		static constexpr Pixel light_magenta = Pixels::RGB<u8>(0xFF72FF);
		static constexpr Pixel light_cyan = Pixels::RGB<u8>(0x72FFFF);

		static constexpr Pixel dark_red = Pixels::RGB<u8>(0x990000);
		static constexpr Pixel dark_green = Pixels::RGB<u8>(0x009900);
		static constexpr Pixel dark_blue = Pixels::RGB<u8>(0x000099);

		static constexpr Pixel dark_yellow = Pixels::RGB<u8>(0x999900);
		static constexpr Pixel dark_magenta = Pixels::RGB<u8>(0x990099);
		static constexpr Pixel dark_cyan = Pixels::RGB<u8>(0x009999);

		static constexpr Pixel null = Pixel(0);

		template<Pixels::is_pixel _Pixel, typename Tonemapper = Tonemap::Default>
			requires(std::same_as<typename _Pixel::Type, typename Pixel::Type>)
		static constexpr Pixel convert(_Pixel pixel,
									   ColorConvertor<Tonemapper> convertor
									   = default_convertor) noexcept
		{ return pixel; }

		template<Pixels::is_pixel _Pixel, typename Tonemapper = Tonemap::Default>
			requires(!std::same_as<typename _Pixel::Type, typename Pixel::Type>)
		static constexpr Pixel convert(_Pixel pixel,
									   ColorConvertor<Tonemapper> convertor
									   = default_convertor) noexcept
		{
			using C = ColorConvertor<Tonemapper>;

			using ThisAltType =
				typename C::template GetAlternativeType<typename Pixel::Type>;
			using ThisAlt = Pixels::Pixel<Pixel::channels, ThisAltType>;

			if constexpr (std::same_as<ThisAlt, _Pixel>)
			{
				return convertor.between_types(pixel);
			}
			else
			{
				using AltType =
					typename C::template GetAlternativeType<typename _Pixel::Type>;
				using Alt = Pixels::Pixel<_Pixel::channels, AltType>;
				auto p1 = Colors<Alt>::convert(pixel, convertor);
				auto p2 = Colors<Pixel>::convert(p1, convertor);
				return p2;
			}
		}

		template<typename Input, typename Output,
				 typename Tonemapper = Tonemap::Default,
				 typename OutputVT = std::iterator_traits<Output>::value_type>
			requires(std::same_as<OutputVT, Pixel>)
		static constexpr void
		convert(const Input i_begin, const Input i_end, Output o_begin,
				ColorConvertor<Tonemapper> convertor = default_convertor) noexcept
		{
			for (auto itr = i_begin; itr != i_end; ++itr)
				*(o_begin++) = convert(*itr, convertor);
		}
	};
}

export namespace Nyaanwork::Asset
{
	template<typename Type>
	struct Colors<Pixels::R<Type>> : BaseColors<Pixels::R<Type>>
	{
		using Pixel = Pixels::R<Type>;

		using Colors::BaseColors::convert;

		template<Pixels::is_pixel_type<Type> _Pixel,
				 typename Tonemapper = Tonemap::Default>
			requires(Pixels::is_multi_color<_Pixel>)
		static constexpr Pixel convert(_Pixel pixel,
									   ColorConvertor<Tonemapper> convertor
									   = Colors::default_convertor) noexcept
		{ return convertor.template rgb_to_r<Type>(pixel); }
	};

	template<typename Type>
	struct Colors<Pixels::RA<Type>> : BaseColors<Pixels::RA<Type>>
	{
		using Pixel = Pixels::RA<Type>;

		using Colors::BaseColors::convert;

		template<Pixels::is_pixel_type<Type> _Pixel,
				 typename Tonemapper = Tonemap::Default>
			requires(Pixels::is_multi_color<_Pixel>)
		static constexpr Pixel convert(_Pixel pixel,
									   ColorConvertor<Tonemapper> convertor
									   = Colors::default_convertor) noexcept
		{
			const Pixels::RGBA<Type>& rgba = pixel;
			Pixels::RGB<Type> rgb(rgba.r, rgba.g, rgba.b);
			return {
				Colors<Pixels::R<Type>>::convert(rgb, convertor),
				rgba.a,
			};
		}
	};

	template<typename Type>
	struct Colors<Pixels::RGB<Type>> : BaseColors<Pixels::RGB<Type>>
	{
		using Pixel = Pixels::RGB<Type>;
	};

	template<typename Type>
	struct Colors<Pixels::RGBA<Type>> : BaseColors<Pixels::RGBA<Type>>
	{
		using Pixel = Pixels::RGBA<Type>;
	};
}
