module;

#include <Core/Defines.hpp>

export module Nyaanwork.Object3D:Object;

export import Nyaanwork.Object;
import Nyaanwork.Core.Math;
import Nyaanwork.Core.Types;

export namespace Nyaanwork
{
	struct Transform3D
	{
		vec3<f32> position = {0.f, 0.f, 0.f};
		vec3<f32> rotation = {0.f, 0.f, 0.f};
		vec3<f32> size = {1.f, 1.f, 1.f};
	};

	struct Directions3D
	{
		vec3<f32> front = {0.f, 0.f, 0.f};
		vec3<f32> right = {0.f, 0.f, 0.f};
		vec3<f32> up = {0.f, 0.f, 0.f};

		static constexpr vec3<f32> world_front = {0.f, 0.f, -1.f};
		static constexpr vec3<f32> world_right = {1.f, 0.f, 0.f};
		static constexpr vec3<f32> world_up = {0.f, 1.f, 0.f};
	};

	class AbstractObject3D : public Object
	{
	public:
		using Transform = Transform3D;
		using Directions = Directions3D;

		virtual ~AbstractObject3D() = default;

		virtual vec3<f32> position() const = 0;
		virtual void position(vec3<f32> position) = 0;

		virtual vec3<f32> rotation() const = 0;
		virtual void rotation(vec3<f32> rotation) = 0;

		virtual vec3<f32> size() const = 0;
		virtual void size(vec3<f32> size) = 0;

		virtual Transform transform() const = 0;
		virtual void transform(Transform transform) = 0;

		virtual Directions directions() const = 0;

	protected:
		AbstractObject3D() = default;
	};

	class Object3D_Simple : public AbstractObject3D
	{
	public:
		Object3D_Simple(const Transform& transform = {})
			: m_transform(transform), m_transform_changed(true),
			  m_orientation_changed(true)
		{}

		virtual ~Object3D_Simple() = default;

		vec3<f32> position() const final override { return m_transform.position; }
		void position(vec3<f32> position) final override
		{
			m_transform.position = position;
			set_transform_changed();
		}

		vec3<f32> rotation() const final override
		{ return euler_angles(orientation()) * vec3<f32>(1.f, -1.f, -1.f); }
		void rotation(vec3<f32> rotation) final override
		{
			m_transform.rotation = rotation;
			set_transform_changed();
			set_orientation_changed();
		}

		vec3<f32> size() const final override { return m_transform.size; }
		void size(vec3<f32> size) final override
		{
			m_transform.size = size;
			set_transform_changed();
		}

		Transform transform() const final override
		{
			auto t = m_transform;
			t.rotation = rotation();
			return t;
		}
		void transform(Transform transform) final override
		{
			m_transform = transform;
			set_transform_changed();
			set_orientation_changed();
		}

		bool transform_changed() NYAAN_CNOEX { return m_transform_changed; }

		Quaternion<f32> orientation() NYAAN_CNOEX
		{
			if (orientation_changed())
			{
				m_orientation = normalize(Quaternion<f32>(
					m_transform.rotation * vec3<f32>(1.f, -1.f, -1.f)));

				reset_orientation_changed();
			}

			return m_orientation;
		}
		void orientation(Quaternion<f32> orientation) noexcept
		{
			m_orientation = orientation;
			reset_orientation_changed();
			set_transform_changed();
		}

		bool orientation_changed() NYAAN_CNOEX { return m_orientation_changed; }

		Directions directions() const final override
		{
			Directions dirs = {};

			auto ori = orientation();
			dirs.front = ori * dirs.world_front * size().z;
			dirs.right = ori * dirs.world_right * size().x;
			dirs.up = ori * dirs.world_up * size().y;

			return dirs;
		}

		void move(vec3<f32> direction) noexcept
		{
			m_transform.position += direction;
			set_transform_changed();
		}

		void rotate(vec3<f32> angles)
		{
			orientation(Quaternion<f32>(angles * vec3<f32>(1.f, -1.f, -1.f))
						* orientation());
		}

	protected:
		void set_transform_changed() noexcept { m_transform_changed = true; }
		void reset_transform_changed() NYAAN_CNOEX { m_transform_changed = false; }

		void set_orientation_changed() noexcept { m_orientation_changed = true; }

	private:
		void reset_orientation_changed() NYAAN_CNOEX
		{ m_orientation_changed = false; }

		Transform m_transform;
		mutable Quaternion<f32> m_orientation;

		mutable bool m_transform_changed;
		mutable bool m_orientation_changed;
	};

	class Object3D_MatrixReady : public Object3D_Simple
	{
	public:
		virtual ~Object3D_MatrixReady() = default;

		Matrix4<f32> matrix() const
		{
			auto& mat = matrix_ref();

			if (transform_changed())
			{
				mat = generate_matrix(orientation());
				reset_transform_changed();
			}

			return mat;
		}
		void matrix(const Matrix4<f32>& matrix) noexcept
		{
			matrix_ref() = matrix;

			auto [t, o] = decompose_matrix(matrix);
			transform(t);
			orientation(o);

			reset_transform_changed();
		}

	protected:
		Object3D_MatrixReady(const Transform& transform = {})
			: Object3D_Simple(transform)
		{}

		virtual Matrix4<f32>& matrix_ref() const = 0;

		virtual Matrix4<f32> generate_matrix(Quaternion<f32> orientation) const
		{
			auto mat = translate(Matrix4<f32>(1.f), position());
			return scale(mat * mat4_cast(orientation), size());
		}
		virtual Pair<Transform, Quaternion<f32>>
		decompose_matrix(const Matrix4<f32>& matrix) const
		{
			Transform res;

			Quaternion<f32> orientation = {};

			vec3<f32> skew = {};
			vec4<f32> perspective = {};

			if (!decompose(matrix, res.size, orientation, res.position, skew,
						   perspective))
				return {{.position = matrix[3]}, Quaternion<f32>(vec3<f32>(0.f))};

			return {res, orientation};
		}

	private:
		using Object3D_Simple::reset_transform_changed;
	};

	class Object3D_WithMatrix : public Object3D_MatrixReady
	{
	public:
		Object3D_WithMatrix(const Transform& transform = {})
			: Object3D_MatrixReady(transform)
		{}

		virtual ~Object3D_WithMatrix() = default;

	private:
		Matrix4<f32>& matrix_ref() const final override { return m_matrix; }

		mutable Matrix4<f32> m_matrix;
	};

	using Object3D = Object3D_WithMatrix;
}
