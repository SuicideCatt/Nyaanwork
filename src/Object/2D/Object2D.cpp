module;

#include <Core/Defines.hpp>

export module Nyaanwork.Object2D:Object;

export import Nyaanwork.Object;
import Nyaanwork.Core.Math;
import Nyaanwork.Core.Types;

export namespace Nyaanwork
{
	struct Transform2D
	{
		vec2<f32> position = {0.f, 0.f};
		u16 layer = 0;
		f32 rotation = 0.f;
		vec2<f32> size = {1.f, 1.f};
	};

	struct Directions2D
	{
		vec2<f32> right = {0.f, 0.f};
		vec2<f32> up = {0.f, 0.f};

		static constexpr vec2<f32> world_right = {1.f, 0.f};
		static constexpr vec2<f32> world_up = {0.f, 1.f};
	};

	class AbstractObject2D : public Object
	{
	public:
		using Transform = Transform2D;
		using Directions = Directions2D;

		virtual ~AbstractObject2D() = default;

		virtual vec2<f32> position() const = 0;
		virtual void position(vec2<f32> position) = 0;

		virtual u16 layer() const = 0;
		virtual void layer(u16 layer) = 0;

		virtual f32 rotation() const = 0;
		virtual void rotation(f32 rotation) = 0;

		virtual vec2<f32> size() const = 0;
		virtual void size(vec2<f32> size) = 0;

		virtual Transform transform() const = 0;
		virtual void transform(Transform transform) = 0;

		virtual Directions directions() const = 0;

	protected:
		AbstractObject2D() = default;
	};

	class Object2D_Simple : public AbstractObject2D
	{
	public:
		Object2D_Simple(const Transform& transform = {})
			: m_transform(transform), m_transform_changed(true)
		{}

		virtual ~Object2D_Simple() = default;

		vec2<f32> position() const final override { return m_transform.position; }
		void position(vec2<f32> position) final override
		{
			m_transform.position = position;
			set_transform_changed();
		}

		u16 layer() const final override { return m_transform.layer; }
		void layer(u16 layer) final override
		{
			m_transform.layer = layer;
			set_transform_changed();
		}

		f32 rotation() const final override { return m_transform.rotation; }
		void rotation(f32 rotation) final override
		{
			m_transform.rotation = rotation;
			set_transform_changed();
		}

		vec2<f32> size() const final override { return m_transform.size; }
		void size(vec2<f32> size) final override
		{
			m_transform.size = size;
			set_transform_changed();
		}

		Transform transform() const final override { return m_transform; }
		void transform(Transform transform) final override
		{
			m_transform = transform;
			set_transform_changed();
		}

		bool transform_changed() NYAAN_CNOEX { return m_transform_changed; }

		virtual Directions directions() const override
		{
			Directions dirs = {};

			auto sin = Math::sin(rotation());
			auto cos = Math::cos(rotation());

			auto calc = [sin, cos](vec2<f32> vec) -> vec2<f32>
			{
				const auto& [x, y] = vec;
				return {x * cos + y * sin, -x * sin + y * cos};
			};

			dirs.up = calc(dirs.world_up) * size().y;
			dirs.right = calc(dirs.world_right) * size().x;

			return dirs;
		}

		void move(vec2<f32> direction) noexcept
		{
			m_transform.position += direction;
			set_transform_changed();
		}

		void rotate(f32 angle) noexcept
		{
			m_transform.rotation += angle;
			set_transform_changed();
		}

	protected:
		void set_transform_changed() noexcept { m_transform_changed = true; }
		void reset_transform_changed() NYAAN_CNOEX { m_transform_changed = false; }

	private:
		Transform m_transform;
		mutable bool m_transform_changed;
	};

	class Object2D_MatrixReady : public Object2D_Simple
	{
	public:
		virtual ~Object2D_MatrixReady() = default;

		Matrix4<f32> matrix() const
		{
			auto& mat = matrix_ref();

			if (transform_changed())
			{
				mat = generate_matrix();
				reset_transform_changed();
			}

			return mat;
		}
		void matrix(const Matrix4<f32>& matrix)
		{
			matrix_ref() = matrix;
			transform(decompose_matrix(matrix));
			reset_transform_changed();
		}

		Directions directions() const final override
		{
			Directions dirs = {};

			auto mat = matrix();

			dirs.right = mat[0];
			dirs.up = mat[1];

			return dirs;
		}

	protected:
		Object2D_MatrixReady(const Transform& transform = {})
			: Object2D_Simple(transform)
		{}

		virtual Matrix4<f32>& matrix_ref() const = 0;

		virtual Matrix4<f32> generate_matrix() const
		{
			auto mat = translate(vec3<f32>(position(), layer()));
			mat = Math::rotate(mat, rotation(), vec3<f32>(0.f, 0.f, -1.f));
			return scale(mat, vec3<f32>(size(), 1.f));
		}
		virtual Transform decompose_matrix(const Matrix4<f32>& matrix) const
		{
			Transform res;

			vec3<f32> position = {};
			Quaternion<f32> orientation = {};
			vec3<f32> size = {};

			vec3<f32> skew = {};
			vec4<f32> perspective = {};

			if (!decompose(matrix, size, orientation, position, skew, perspective))
			{
				return {.position = matrix[3],
						.layer = static_cast<u16>(matrix[3].z)};
			}

			res.position = position;
			res.layer = position.z;

			res.rotation = -euler_angles(orientation).z;

			res.size = size;

			return res;
		}

	private:
		using Object2D_Simple::reset_transform_changed;
	};

	class Object2D_WithMatrix : public Object2D_MatrixReady
	{
	public:
		Object2D_WithMatrix(const Transform& transform = {})
			: Object2D_MatrixReady(transform)
		{}

		virtual ~Object2D_WithMatrix() = default;

	private:
		Matrix4<f32>& matrix_ref() const final override { return m_matrix; }

		mutable Matrix4<f32> m_matrix;
	};

	using Object2D = Object2D_WithMatrix;
}
