#include <Nyaanwork/Object.hpp>

#include <print>

import Nyaanwork.Core.Math;
import Nyaanwork.Core.Types;
import Nyaanwork.Core.Utils.Types;

#ifdef NYAANWORK_OBJECT_2D
import Nyaanwork.Object2D;
#endif

#ifdef NYAANWORK_OBJECT_3D
import Nyaanwork.Object3D;
#endif

using namespace Nyaanwork;

template<typename... Ts>
struct Overloaded : Ts...
{
	using Ts::operator()...;
};

template<typename Type>
struct TestType
{
	StrV name;
};

int main(int argc, char** argv)
{
	const Overloaded print_object = {
#ifdef NYAANWORK_OBJECT_2D
		[](StrV name, const Object2D& obj)
		{
			std::println("  {}:", name);
			std::println("    position: {}", obj.position());
			std::println("    layer: {}", obj.layer());
			std::println("    rotation: {}", obj.rotation());
			std::println("    size: {}", obj.size());
		},
#endif
#ifdef NYAANWORK_OBJECT_3D
		[](StrV name, const Object3D& obj)
		{
			std::println("  {}:", name);
			std::println("    position: {}", obj.position());
			std::println("    rotation: {}", obj.rotation());
			std::println("    size: {}", obj.size());
		},
#endif
	};

	auto test_orig
		= [&print_object]<typename Obj>(TestType<Obj> t,
										const Obj::Transform& transform, auto&& init,
										auto&& gen, auto&& decompose)
	{
		static constexpr std::less<f32> f32_less;

		const Overloaded less = {
			f32_less,
			[](vec2<f32> vec, f32 val)
			{ return f32_less(vec.x, val) && f32_less(vec.y, val); },
			[](vec3<f32> vec, f32 val)
			{
				return f32_less(vec.x, val) && f32_less(vec.y, val)
					   && f32_less(vec.z, val);
			},
		};

		auto diff = [&less](auto a, auto b) { return !less(a, b); };

		std::println("\n{}:", t.name);

		Obj obj1 = init(transform);
		print_object("original", obj1);

		Obj obj2 = init(typename Obj::Transform());
		decompose(obj2, gen(obj1));
		print_object("decomposed", obj2);

		auto t1 = obj1.transform();
		auto t2 = obj2.transform();

		auto diff_pos = abs(t1.position - t2.position);
		auto diff_rot = abs(t1.rotation - t2.rotation);
		auto diff_size = abs(t1.size - t2.size);

		static constexpr f32 diff_value = 0.1f;

		if (diff(diff_pos, diff_value))
			throw std::runtime_error("Decompose position fail");
		if (diff(diff_rot, diff_value))
			throw std::runtime_error("Decompose rotation fail");
		if (diff(diff_size, diff_value))
			throw std::runtime_error("Decompose size fail");
	};

	auto normal_gen = [](const auto& obj) { return obj.matrix(); };
	auto normal_decompose
		= [](auto& obj, const auto& mat) { return obj.matrix(mat); };

	auto test_obj = [&test_orig, &normal_gen, &normal_decompose]<typename Obj>(
						TestType<Obj> t, const Obj::Transform& transform)
	{
		test_orig(
			t, transform, [](const Obj::Transform& transform) -> Obj
			{ return {transform}; }, normal_gen, normal_decompose);
	};

#ifdef NYAANWORK_OBJECT_2D
	test_obj(TestType<Object2D>("Object2D"), {.position = {10.f, -2.f},
											  .layer = 12,
											  .rotation = 0.5f,
											  .size = {2.f, 2.6f}});
#endif
#ifdef NYAANWORK_OBJECT_3D
	test_obj(TestType<Object3D>("Object3D"), {.position = {10.f, -2.f, 2.f},
											  .rotation = {0.1f, 0.2f, 0.3f},
											  .size = {2.f, 2.6f, 1.f}});
#endif

	auto test_cam = [&test_orig, &normal_gen, &normal_decompose]<typename Obj>(
						TestType<Obj> t, const Obj::Transform& transform)
	{
		test_orig(
			t, transform,
			Overloaded{
#ifdef NYAANWORK_OBJECT_2D
				[](const Camera2D::Transform& transform) -> Camera2D
				{ return {0, {0, 0}, transform}; },
#endif
#ifdef NYAANWORK_OBJECT_3D
				[](const Camera3D::Transform& transform) -> Camera3D
				{ return {Camera3D::Type::perspective, 0, {0, 0}, transform}; },
#endif
			},
			normal_gen, normal_decompose);
	};

#ifdef NYAANWORK_OBJECT_2D
	test_cam(TestType<Camera2D>("Camera2D"), {.position = {10.f, -2.f},
											  .layer = 12,
											  .rotation = 0.5f,
											  .size = {2.f, 2.6f}});
#endif
#ifdef NYAANWORK_OBJECT_3D
	test_cam(TestType<Camera3D>("Camera3D"), {.position = {10.f, -2.f, 2.f},
											  .rotation = {0.1f, 0.2f, 0.3f},
											  .size = {2.f, 2.6f, 1.f}});
#endif

	auto test_view =
		[&test_orig]<typename Obj>(TestType<Obj> t, const Obj::Transform& transform)
	{
		test_orig(
			t, transform,
			Overloaded{
#ifdef NYAANWORK_OBJECT_2D
				[](const Camera2D::Transform& transform) -> Camera2D
				{ return {0, {0, 0}, transform}; },
#endif
#ifdef NYAANWORK_OBJECT_3D
				[](const Camera3D::Transform& transform) -> Camera3D
				{ return {Camera3D::Type::perspective, 0, {0, 0}, transform}; },
#endif
			},
			[](const auto& obj) { return obj.matrix_to_view(obj.matrix()); },
			Overloaded{
#ifdef NYAANWORK_OBJECT_2D
				[](Camera2D& obj, const auto& mat)
				{ return obj.transform(obj.view_to_transform(mat)); },
#endif
#ifdef NYAANWORK_OBJECT_3D
				[](Camera3D& obj, const auto& mat)
				{
					return obj.transform(
						obj.view_to_transform_and_orientation(mat).first);
				},
#endif
			});
	};

#ifdef NYAANWORK_OBJECT_2D
	test_view(TestType<Camera2D>("Camera2D from view 1"), {.position = {10.f, -2.f},
														   .layer = 12,
														   .rotation = 0.5f,
														   .size = {2.f, 2.6f}});
	test_view(TestType<Camera2D>("Camera2D from view 2"), {.position = {2.f, 10.f},
														   .layer = 12,
														   .rotation = 0.f,
														   .size = {2.f, 2.6f}});
#endif
#ifdef NYAANWORK_OBJECT_3D
	test_view(TestType<Camera3D>("Camera3D from view 1"),
			  {.position = {10.f, -2.f, 2.f},
			   .rotation = {0.1f, 0.2f, 0.3f},
			   .size = {2.f, 2.6f, 1.f}});
	test_view(TestType<Camera3D>("Camera3D from view 2"),
			  {.position = {1.f, 6.f, 2.f},
			   .rotation = {0.f, 0.f, 0.f},
			   .size = {2.f, 2.6f, 10.f}});
#endif

	return 0;
}
