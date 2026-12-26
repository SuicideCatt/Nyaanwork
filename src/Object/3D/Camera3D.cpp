module;

#include <Core/Defines.hpp>

export module Nyaanwork.Object3D:Camera;
import :Object;

import Nyaanwork.Core.Math;
import Nyaanwork.Core.Types;
import Nyaanwork.Object.Components;

export namespace Nyaanwork
{
	class Camera3D : public Object3D_WithMatrix, public Components::Projection
	{
	public:
		Camera3D(Type type, f32 fov_or_scale, PairOf<f32> clipping_planes,
				 const Transform& transform = {}) noexcept
			: Object3D_WithMatrix(transform),
			  Projection(type, fov_or_scale, clipping_planes)
		{}
		Camera3D(Type type, f32 fov_or_scale, f32 near, f32 far,
				 const Transform& transform = {})
			: Camera3D(type, fov_or_scale, {near, far}, transform)
		{}

		vec3<f32> screen_to_camera(vec2<f32> position, vec2<f32> screen_center,
								   const Matrix4<f32>& parent_matrix) const
		{
			auto [pos, add_pos] = screen_to_camera3d(position, screen_center,
													 view_matrix(parent_matrix));
			if (add_pos)
				pos += vec3<f32>(parent_matrix[3]) + this->position();

			return pos;
		}

		vec3<f32> screen_to_camera(vec2<f32> position, vec2<f32> screen_center) const
		{
			auto [pos, add_pos]
				= screen_to_camera3d(position, screen_center, view_matrix());
			if (add_pos)
				pos += this->position();

			return pos;
		}

		static Matrix4<f32> matrix_to_view(Matrix4<f32> matrix) noexcept
		{ return inverse(matrix); }

		static Pair<Transform, Quaternion<f32>>
		view_to_transform_and_orientation(Matrix4<f32> view) noexcept
		{
			Object3D_Simple obj;
			auto [t, ori] = Camera3D(Type::ortho, 0.f, {0.f, 1.f})
								.decompose_matrix(inverse(view));
			obj.transform(t);
			obj.orientation(ori);
			return {obj.transform(), ori};
		}

		Matrix4<f32> view_matrix() const { return matrix_to_view(matrix()); }
		Matrix4<f32> view_matrix(const Matrix4<f32>& parent) const
		{ return matrix_to_view(parent * matrix()); }

	private:
		using Projection::screen_to_camera2d;
		using Projection::screen_to_camera3d;
	};
}
