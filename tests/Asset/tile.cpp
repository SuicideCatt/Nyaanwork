#include <print>

import Nyaanwork.Asset.Image;
import Nyaanwork.Asset.Tile;
import Nyaanwork.Core.Types;

using namespace Nyaanwork;
using namespace Nyaanwork::Asset;
using namespace Nyaanwork::Asset::Pixels;

template<is_pixel Pixel>
void print_image(std::string_view name, const Image<Pixel>& image)
{
	auto res = image.resolution();
	std::println("{}: resolution: {}", name, res);
	for (u16 y = 0; y < res.y; ++y)
	{
		std::print(" ");
		for (u16 x = 0; x < res.x; ++x)
		{
			auto& pixel = image.at(x, y);

			auto& [r, g, b] = pixel;
			std::print("\x1b[0;38;2;{};{};{}m", r, g, b);
			std::print(" {}", pixel);
			std::print("\x1b[0m");
		}
		std::println();
	}
	std::println();
}

int main(int argc, char** argv)
{
#define print_image(var) print_image(#var, var)

	// clang-format off
	Image img_orig({9, 6}, {
		RGB<u8>(0xFF0000), RGB<u8>(0xFF0001), RGB<u8>(0xFF0002), RGB<u8>(0x00FF00), RGB<u8>(0x00FF01), RGB<u8>(0x00FF02), RGB<u8>(0x0000FF), RGB<u8>(0x0100FF), RGB<u8>(0x0200FF),
		RGB<u8>(0xFF0003), RGB<u8>(0xFF0004), RGB<u8>(0xFF0005), RGB<u8>(0x00FF03), RGB<u8>(0x00FF04), RGB<u8>(0x00FF05), RGB<u8>(0x0300FF), RGB<u8>(0x0400FF), RGB<u8>(0x0500FF),
		RGB<u8>(0xFF0006), RGB<u8>(0xFF0007), RGB<u8>(0xFF0008), RGB<u8>(0x00FF06), RGB<u8>(0x00FF07), RGB<u8>(0x00FF08), RGB<u8>(0x0600FF), RGB<u8>(0x0700FF), RGB<u8>(0x0800FF),
		RGB<u8>(0xFFFFF0), RGB<u8>(0xFFFFF1), RGB<u8>(0xFFFFF2), RGB<u8>(0x000000), RGB<u8>(0x000001), RGB<u8>(0x000002), RGB<u8>(0xF0F0F0), RGB<u8>(0xF1F1F1), RGB<u8>(0xF2F2F2),
		RGB<u8>(0xFFFFF3), RGB<u8>(0xFFFFF4), RGB<u8>(0xFFFFF5), RGB<u8>(0x000003), RGB<u8>(0x000004), RGB<u8>(0x000005), RGB<u8>(0xF3F3F3), RGB<u8>(0xF4F4F4), RGB<u8>(0xF5F5F5),
		RGB<u8>(0xFFFFF6), RGB<u8>(0xFFFFF7), RGB<u8>(0xFFFFF8), RGB<u8>(0x000006), RGB<u8>(0x000007), RGB<u8>(0x000008), RGB<u8>(0xF6F6F6), RGB<u8>(0xF7F7F7), RGB<u8>(0xF8F8F8),
	});
	// clang-format on

	Image img = img_orig;
	TileSet<decltype(img)::Pixel> set(img, {3, 3});

	// Tile{{1}}: ++itr
	std::swap(set[2], set[0]);
	std::swap(set[4], set[5]);

	print_image(img_orig);
	print_image(img);

	std::println("Tile{{1}}: itr + i");
	auto& tile = set[1];
	for (usize i = 0; i < tile.size(); ++i)
	{
		auto& pixel = tile[i];

		auto& [r, g, b] = pixel;
		std::print("  \x1b[0;38;2;{};{};{}m", r, g, b);
		std::print("{}", pixel);
		std::println("\x1b[0m");
	}
	std::println();

	std::println("Tile{{1}}: itr - i");
	for (usize i = 0; i < tile.size(); ++i)
	{
		auto f = tile.size() - i;
		auto& pixel = *(tile.end() - f);

		auto& [r, g, b] = pixel;
		std::print("  \x1b[0;38;2;{};{};{}m", r, g, b);
		std::print("{}", pixel);
		std::println("\x1b[0m");
	}
	std::println();

	std::println("Tile{{1}}: --itr (reverse test)");
	for (auto itr = tile.rbegin(); itr != tile.rend(); ++itr)
	{
		auto& pixel = *itr;

		auto& [r, g, b] = pixel;
		std::print("  \x1b[0;38;2;{};{};{}m", r, g, b);
		std::print("{}", pixel);
		std::println("\x1b[0m");
	}
	std::println();

	auto img_from_tile = tile.create_image();
	print_image(img_from_tile);

	std::println("reverse img_from_tile print");
	for (auto itr = img_from_tile.rbegin(); itr != img_from_tile.rend(); ++itr)
	{
		auto& pixel = *itr;

		auto& [r, g, b] = pixel;
		std::print("  \x1b[0;38;2;{};{};{}m", r, g, b);
		std::print("{}", pixel);
		std::println("\x1b[0m");
	}

	return 0;
}
