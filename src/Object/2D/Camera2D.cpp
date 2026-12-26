module;

#include <Core/Defines.hpp>

export module Nyaanwork.Object2D:Camera;
import :Object;

import Nyaanwork.Core.Math;
import Nyaanwork.Core.Types;
import Nyaanwork.Object.Components;

export namespace Nyaanwork
{
	class Camera2D : public Object2D_WithMatrix, public Components::Projection
	{
	public:
		Camera2D(f32 scale, PairOf<f32> clipping_planes,
				 const Transform& transform = {}) noexcept
			: Object2D_WithMatrix(transform),
			  Projection(Type::ortho, scale, clipping_planes)
		{}
		Camera2D(f32 scale, f32 near, f32 far, const Transform& transform = {})
			: Camera2D(scale, {near, far}, transform)
		{}

		vec2<f32> screen_to_camera(vec2<f32> position, vec2<f32> screen_center) const
		{ return screen_to_camera2d(position, screen_center, matrix()); }

		vec2<f32> screen_to_camera(vec2<f32> position, vec2<f32> screen_center,
								   const Matrix4<f32>& parent_matrix) const
		{
			return screen_to_camera2d(position, screen_center,
									  parent_matrix * matrix());
		}

		static Matrix4<f32> matrix_to_view(Matrix4<f32> matrix) noexcept
		{
			auto l = matrix[3].z;
			matrix = inverse(matrix);
			matrix[3].z = -l;
			return matrix;
		}

		static Transform view_to_transform(Matrix4<f32> view) noexcept
		{ return Camera2D(0.f, {0.f, 1.f}).decompose_matrix(inverse(view)); }

		Matrix4<f32> view_matrix() const { return matrix_to_view(matrix()); }
		Matrix4<f32> view_matrix(const Matrix4<f32>& parent) const
		{ return matrix_to_view(parent * matrix()); }

	protected:
		virtual Matrix4<f32> generate_matrix() const override
		{
			auto mat = Object2D_MatrixReady::generate_matrix();
			mat[3].z = clipping_planes().second;
			return mat;
		}
		virtual Transform decompose_matrix(const Matrix4<f32>& matrix) const override
		{
			auto t = Object2D_MatrixReady::decompose_matrix(matrix);
			t.layer = 0;
			return t;
		}

	private:
		using Projection::Type;

		using Projection::fov;
		using Projection::type;

		using Projection::screen_to_camera2d;
		using Projection::screen_to_camera3d;
	};
}
