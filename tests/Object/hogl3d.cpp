#include <Nyaanwork/Input.hpp>

#include <atomic>
#include <cstddef>

import Nyaanwork.Asset.Image;
import Nyaanwork.Core.Math;
import Nyaanwork.Core.Types;
import Nyaanwork.Core.Utils.Flags;
import Nyaanwork.Core.Utils.Ptr;
import Nyaanwork.HighOpenGL.Core330;
import Nyaanwork.Input.HLI;
import Nyaanwork.Object3D;
import Nyaanwork.WindowSystem.OpenGL;
import Nyaanwork.WindowSystem;

using namespace Nyaanwork;
namespace HOGL = HighOpenGL::Core330;

using Asset::Pixels::RGB;
using RGBs = Asset::Colors<RGB<f32>>;

struct Vertex
{
	vec3<f32> position;
	RGB<f32> color;
};

struct Data
{
	static constexpr StrV vertex =
		R"(#version 330 core
layout (location = 0) in vec3 vertex_pos;
layout (location = 1) in vec3 vertex_color;

out VS_OUT
{
	vec3 color;
} to_fragment;

struct Camera
{
	mat4 projection;
	mat4 view;
};

uniform Camera camera;
uniform mat4 model;

void main()
{
	to_fragment.color = vertex_color;

	mat4 proj_view = camera.projection * camera.view;
	gl_Position = proj_view * model * vec4(vertex_pos, 1);
})";

	static constexpr StrV fragment =
		R"(#version 330 core
out vec4 fragment_color;

in VS_OUT
{
	vec3 color;
} to_fragment;

void main()
{
	fragment_color = vec4(to_fragment.color, 1);
})";

	static constexpr std::array pyramid = {
		Vertex{{-0.5f, -0.5f, -0.5f}, RGBs::blue},
		Vertex{{0.5f, -0.5f, -0.5f}, RGBs::blue},
		Vertex{{0.f, 0.5f, 0.f}, RGBs::green},

		Vertex{{-0.5f, -0.5f, 0.5f}, RGBs::dark_blue},
		Vertex{{0.5f, -0.5f, 0.5f}, RGBs::dark_blue},
		Vertex{{0.f, 0.5f, 0.f}, RGBs::green},

		Vertex{{0.5f, -0.5f, 0.5f}, RGBs::red},
		Vertex{{0.5f, -0.5f, -0.5f}, RGBs::red},
		Vertex{{0.f, 0.5f, 0.f}, RGBs::green},

		Vertex{{-0.5f, -0.5f, 0.5f}, RGBs::dark_red},
		Vertex{{-0.5f, -0.5f, -0.5f}, RGBs::dark_red},
		Vertex{{0.f, 0.5f, 0.f}, RGBs::green},

		Vertex{{-0.5f, -0.5f, 0.5f}, RGBs::dark_green},
		Vertex{{0.5f, -0.5f, 0.5f}, RGBs::dark_green},
		Vertex{{-0.5f, -0.5f, -0.5f}, RGBs::dark_green},

		Vertex{{0.5f, -0.5f, 0.5f}, RGBs::dark_green},
		Vertex{{-0.5f, -0.5f, -0.5f}, RGBs::dark_green},
		Vertex{{0.5f, -0.5f, -0.5f}, RGBs::dark_green},
	};
};

template<typename Vertex, typename Index>
class DrawableMeshObject : public Object3D
{
public:
	using StaticMesh = HOGL::StaticMesh<Vertex, Index>;

	DrawableMeshObject(const Transform& transform, StaticMesh mesh)
		: body(transform), m_mesh(std::move(mesh))
	{}

	void draw(HOGL::CommandBuffer& command_buffer)
	{
		command_buffer->set("model", body.matrix() * matrix());
		command_buffer.bind_mesh(m_mesh);
		command_buffer.draw();
	}

	Object3D body;

private:
	StaticMesh m_mesh;
};

int main(int argc, char** argv)
{
	WindowSystem::Instance instance("nyaanwork_test");
	auto gl_instance
		= instance->create_opengl_instance(WindowSystem::OpenGL::Instance::API::gl);

	auto window = instance->create_window({
		.title = "Camera3D test",
		.bounds = {
			.position = {100, 100},
			.resolution = {.value = {1280, 720}},
		},
		.resizable = false,
		.widnow_instance_name = "main_window"
	});

	HOGL::Context context(gl_instance);
	auto surface = window->create_opengl_surface(gl_instance);
	context.swap_interval(1);
	context.make_current(surface);

	Input::HLI hli;

	hli.action_add("reset", Input::Action(Input::Codes::Key::r));

	hli.action_add("control_swap", Input::Action(Input::Codes::Key::o));

	hli.action_add("projection_swap", Input::Action(Input::Codes::Key::p));

	hli.action_add("use_world_vectors",
				   Input::Action(Input::Codes::Key::shift_left));

	hli.axis_add<vec2<f32>>(
		"move",
		Input::Axis2D(
			Input::Axis2D::Param(Input::Codes::Key::w, vec2<f32>(0.f, 1.f)),
			Input::Axis2D::Param(Input::Codes::Key::s, vec2<f32>(0.f, -1.f)),
			Input::Axis2D::Param(Input::Codes::Key::a, vec2<f32>(-1.f, 0.f)),
			Input::Axis2D::Param(Input::Codes::Key::d, vec2<f32>(1.f, 0.f))));
	hli.axis_add<f32>(
		"up_down",
		Input::Axis1D(Input::Axis1D::Param(Input::Codes::Key::space, 1.f),
					  Input::Axis1D::Param(Input::Codes::Key::ctrl_left, -1.f)));
	hli.action_add("offset", Input::Action(Input::Codes::Key::x));

	hli.action_add("enable_look", Input::Action(Input::Codes::Key::alt_left));
	hli.axis_add<vec2<f32>>(
		"look",
		Input::Axis2D(
			Input::Axis2D::Param(Input::Codes::Mouse::x, vec2<f32>(0.f, 0.2f)),
			Input::Axis2D::Param(Input::Codes::Mouse::y, vec2<f32>(-0.2f, 0.f)))
#if NYAANWORK_INPUT_COMBINATIONS_COUNT > 1
			,
		Input::Axis2D(
			Input::Axis2D::Param(Input::Codes::Key::up, vec2<f32>(1.f, 0.f)),
			Input::Axis2D::Param(Input::Codes::Key::down, vec2<f32>(-1.f, 0.f)),
			Input::Axis2D::Param(Input::Codes::Key::left, vec2<f32>(0.f, -1.f)),
			Input::Axis2D::Param(Input::Codes::Key::right, vec2<f32>(0.f, 1.f)))
#endif
	);
	hli.axis_add<f32>(
		"roll", Input::Axis1D(Input::Axis1D::Param(Input::Codes::Key::q, -1.f),
							  Input::Axis1D::Param(Input::Codes::Key::e, 1.f)));

	hli.axis_add<vec2<f32>>(
		"size",
		Input::Axis2D(
			Input::Axis2D::Param(Input::Codes::Key::j, vec2<f32>(-1.f, 0.f)),
			Input::Axis2D::Param(Input::Codes::Key::l, vec2<f32>(1.f, 0.f)),
			Input::Axis2D::Param(Input::Codes::Key::i, vec2<f32>(0.f, 1.f)),
			Input::Axis2D::Param(Input::Codes::Key::comma, vec2<f32>(0.f, -1.f))));
	hli.axis_add<f32>(
		"size_z", Input::Axis1D(Input::Axis1D::Param(Input::Codes::Key::k, 1.f),
								Input::Axis1D::Param(Input::Codes::Key::m, -1.f)));

	hli.axis_add<f32>("zoom", Input::Axis1D(Input::Axis1D::Param(
								  Input::Codes::Mouse::wheel_y, -1.f)));

	HOGL::VertexDescriptor vertex_descriptor
		= {.type_size = sizeof(Vertex),
		   .attributes = {
			   {
				   .count = 3,
				   .type = HOGL::VertexDescriptor::AttributeDescriptor::Type::f32,
			   },
			   {
				   .offset = offsetof(Vertex, color),
				   .count = 3,
				   .type = HOGL::VertexDescriptor::AttributeDescriptor::Type::f32,
			   },
		   }};

	DrawableMeshObject<Vertex, void> pyramid(
		{.position = {0.f, 0.f, -2.5f}},
		HOGL::StaticMesh<Vertex, void>(context, vertex_descriptor,
									   HOGL::PrimitiveTopology::triangles,
									   Data::pyramid));

	DrawableMeshObject<Vertex, void> pyramid_mouse(
		{.size = vec3<f32>(0.2f)},
		HOGL::StaticMesh<Vertex, void>(context, vertex_descriptor,
									   HOGL::PrimitiveTopology::triangles,
									   Data::pyramid));

	HOGL::Shader::Program program;
	{
		HOGL::Shader::Module vertex(context, {.source = Data::vertex});
		HOGL::Shader::Module fragment(context,
									  {.type = HOGL::Shader::Module::Type::fragment,
									   .source = Data::fragment});

		HOGL::Shader::Program::Info program_info = {
			.modules = {vertex, fragment},
			.layout = {
				.vertex_descriptor = vertex_descriptor,
				.depth = HOGL::Layout::Depth{},
			},
			.uniform_layout = {
				.preload_locations = {
					"model",
				},
				.buffers = {
					{"Camera", 0},
				},
			},
		};

		program = {context, program_info};
	}

	struct CameraData
	{
		Matrix4<f32> projection;
		Matrix4<f32> view;
	};

	HOGL::CommandBuffer cmd_buf(surface, context);

	using CF = HOGL::CommandBuffer::Clear::Flags;
	cmd_buf.clear_config({
		.flags = CF::color | CF::depth,
		.color = Asset::Colors<Asset::Pixels::RGBA<u8>>::dark_gray,
		.depth = 1.f,
	});

	std::atomic_bool window_updated = true;
	{
		using W = WindowSystem::Window;
		using S = W::Slots;
		window->signal_connect<S::moved>([&window_updated](W&, const W::Resolution&)
										 { window_updated = true; });
	}

	vec2<f32> resolution;
	vec2<f32> resolution_center;

	bool control_camera = true;
	bool look = false;

	constexpr f32 default_fov = radians(100.f);
	constexpr f32 default_scale = 4.f;

	Camera3D camera(Camera3D::Type::perspective, default_fov, 0.001f, 1000.f);
	Object3D camera_body;

	while (!window->should_close())
	{
		hli.update(window);

		if (window_updated)
		{
			const auto& res = resolution = window->resolution();
			resolution_center = resolution / 2.f;
			camera.aspect(res.x / res.y);

			window_updated = false;
		}

		if (hli.action("control_swap").release)
		{
			control_camera = !control_camera;

			if (control_camera)
				window->title("Camera3D test");
			else
				window->title("Object3D test: Pyramid's history");
		}

		auto obj_pair
			= [control_camera, &camera, &camera_body, &pyramid] -> PairOf<Object3D&>
		{
			if (control_camera)
				return {camera, camera_body};
			else
				return {pyramid, pyramid.body};
		}();
		auto& [obj, obj_body] = obj_pair;

		{
			if (hli.action("enable_look").release)
				window->centralize_mouse(look = !look);

			vec3<f32> rotate(hli.axis<vec2<f32>>("look"), hli.axis<f32>("roll"));

			rotate.x *= static_cast<f32>(look);
			rotate.y *= static_cast<f32>(look);
			rotate *= vec3<f32>(0.04f, 0.04f, 0.01f);

			obj.rotate(rotate * vec3<f32>(1, 0, 0));
			obj_body.rotate(rotate * vec3<f32>(0, 1, 0));
			obj.rotate(rotate * vec3<f32>(0, 0, 1));
		}

		{
			auto move = [&hli]
			{
				auto [x, z] = hli.axis<vec2<f32>>("move");
				auto y = hli.axis<f32>("up_down");

				return vec3<f32>(x, y, z);
			}();
			if (length(move) != 0.f)
				move = normalize(move);

			move *= 0.1f;

			Object3D::Directions dirs;

			if (hli.action("use_world_vectors").hold) [[unlikely]]
			{
				dirs.front = move.z * dirs.world_front;
				dirs.right = move.x * dirs.world_right;
				dirs.up = move.y * dirs.world_up;
			}
			else
			{
				// Object3D d;
				// d.orientation(quat_cast(obj_body.matrix() * obj.matrix()));
				// dirs = d.directions();
				//
				// dirs.front = move.z * dirs.front;
				// dirs.right = move.x * dirs.right;
				// dirs.up = move.y * dirs.up;

				Matrix4<f32> mat = obj.matrix();

				if (!hli.action("offset").hold)
					mat = obj_body.matrix() * mat;

				dirs.front = -move.z * vec3<f32>(mat[2]);
				dirs.right = move.x * vec3<f32>(mat[0]);
				dirs.up = move.y * vec3<f32>(mat[1]);
			}

			move = dirs.front + dirs.right + dirs.up;

			if (hli.action("offset").hold) [[unlikely]]
				obj.move(move);
			else
				obj_body.move(move);
		}

		{
			auto size = [&hli]
			{
				auto xy = hli.axis<vec2<f32>>("size");
				auto z = hli.axis<f32>("size_z");

				return vec3<f32>(xy, z);
			}();

			obj.size(obj.size() + (size * 0.1f));
		}

		if (control_camera)
		{
			using T = Camera3D::Type;

			switch (camera.type())
			{
			case T::perspective:
				camera.fov(camera.fov() + (hli.axis<f32>("zoom") * 0.01f));
				break;
			case T::ortho:
				camera.scale(camera.scale() + (hli.axis<f32>("zoom") * 0.1f));
				break;
			}
		}

		{
			auto pos = camera.screen_to_camera(hli.position(), resolution_center,
											   camera_body.matrix());

			if (camera.type() == Camera3D::Type::ortho)
			{
				auto mat = camera_body.matrix() * camera.matrix();
				pos += vec3<f32>(mat[2]) * -2.f;
			}

			pyramid_mouse.body.position(pos);
		}

		if (hli.action("projection_swap").release)
		{
			using T = Camera3D::Type;

			switch (camera.type())
			{
			case T::perspective:
				camera.scale(default_scale);
				break;
			case T::ortho:
				camera.fov(default_fov);
				break;
			}
		}

		if (hli.action("reset").release)
		{
			obj_body.transform({});
			obj.transform({});

			if (control_camera)
			{
				using T = Camera3D::Type;

				switch (camera.type())
				{
				case T::perspective:
					camera.fov(default_fov);
					break;
				case T::ortho:
					camera.scale(default_scale);
					break;
				}
			}
		}

		cmd_buf.clear();

		cmd_buf.bind_shader_program(program);

		cmd_buf->set("camera.projection", camera.projection_matrix());
		cmd_buf->set("camera.view", camera.view_matrix(camera_body.matrix()));

		pyramid.draw(cmd_buf);
		pyramid_mouse.draw(cmd_buf);

		cmd_buf.swap();
	}

	return 0;
}
