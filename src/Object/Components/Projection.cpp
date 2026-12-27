module;

#include <Core/Defines.hpp>

export module Nyaanwork.Object.Components:Projection;

import Nyaanwork.Core.Math;
import Nyaanwork.Core.Types;

export namespace Nyaanwork::Components
{
	class Projection
	{
	public:
		enum class Type : u8
		{
			perspective,
			ortho
		};

		virtual ~Projection() = default;

		void type(Type type, f32 fov_or_scale) noexcept
		{
			switch (type)
			{
			case Type::perspective:
				fov(fov_or_scale);
				break;
			case Type::ortho:
				scale(fov_or_scale);
				break;
			}
		}
		Type type() NYAAN_CNOEX { return m_type; }

		void fov(f32 fov) noexcept
		{
			m_type = Type::perspective;
			m_fov = fov;
			set_projection_changed();
		}
		f32 fov() NYAAN_CNOEX { return m_type == Type::perspective ? m_fov : 0.f; }

		void scale(f32 scale) noexcept
		{
			m_type = Type::ortho;
			m_scale = scale;
			set_projection_changed();
		}
		f32 scale() NYAAN_CNOEX { return m_type == Type::ortho ? m_scale : 0.f; }

		void aspect(f32 aspect) noexcept
		{
			m_aspect = aspect;
			set_projection_changed();
		}
		f32 aspect() NYAAN_CNOEX { return m_aspect; }

		void clipping_planes(PairOf<f32> clipping_planes) noexcept
		{
			m_clipping_planes = clipping_planes;

			set_projection_changed();
		}
		void clipping_planes(f32 near, f32 far) noexcept
		{ clipping_planes({near, far}); }
		PairOf<f32> clipping_planes() NYAAN_CNOEX { return m_clipping_planes; }

		Matrix4<f32> projection_matrix() NYAAN_CNOEX
		{
			if (m_data_changed) NYAAN_UNLIK
			{
				const auto& [near, far] = m_clipping_planes;

				if (m_type == Type::perspective)
				{
					m_matrix = perspective(m_fov, m_aspect, near, far);
				}
				else
				{
					static constexpr vec2<f32> m(-1, 1);

					vec2<f32> lr(m_scale / 2);
					lr *= m;
					auto td = lr / m_aspect;

					m_matrix = ortho(lr.x, lr.y, td.x, td.y, near, far);
				}

				reset_projection_changed();
			}

			return m_matrix;
		}

		bool projection_changed() NYAAN_CNOEX { return m_data_changed; }

	protected:
		Projection(Type type, f32 fov_or_scale, PairOf<f32> clipping_planes) noexcept
			: m_clipping_planes(clipping_planes)
		{ this->type(type, fov_or_scale); }
		Projection(Type type, f32 fov_or_scale, f32 near, f32 far) noexcept
			: Projection(type, fov_or_scale, {near, far})
		{}

		void set_projection_changed() noexcept { m_data_changed = true; }

		vec2<f32> screen_to_camera2d(vec2<f32> position, vec2<f32> screen_center,
									 const Matrix4<f32>& matrix) NYAAN_CNOEX
		{
			position = (position - screen_center) / screen_center;
			position.y /= -aspect();
			position *= (scale() / 2.f);
			return matrix * vec4<f32>(position, 0.f, 1.f);
		}

		vec3<f32> screen_to_camera3d(vec2<f32> position, vec2<f32> screen_center,
									 const Matrix4<f32>& matrix,
									 const Matrix4<f32>& view) NYAAN_CNOEX
		{
			auto p = projection_matrix();

			vec3<f32> viewport_pos(position, 0.f);
			vec4<f32> viewport(0.f, 0.f, screen_center * 2.f);
			viewport_pos.y = viewport.w - viewport_pos.y;

			switch (type())
			{
			case Type::perspective:
			{
				auto near = unproject(viewport_pos, view, p, viewport);
				viewport_pos.z = 1.f;
				auto far = unproject(viewport_pos, view, p, viewport);
				return normalize(far - near) + vec3<f32>(matrix[3]);
			}
			case Type::ortho:
				return unproject(viewport_pos, view, p, viewport);
			}
		}

	private:
		void reset_projection_changed() NYAAN_CNOEX { m_data_changed = false; }

		Type m_type;

		mutable bool m_data_changed;

		union
		{
			f32 m_fov;
			f32 m_scale;
		};
		f32 m_aspect;
		PairOf<f32> m_clipping_planes;

		mutable Matrix4<f32> m_matrix;
	};
}
