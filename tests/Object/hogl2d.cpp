#include <atomic>
#include <cstddef>

import Nyaanwork.Asset.Image;
import Nyaanwork.Core.Math;
import Nyaanwork.Core.Types;
import Nyaanwork.Core.Utils.Ptr;
import Nyaanwork.HighOpenGL.Core330;
import Nyaanwork.Input.HLI;
import Nyaanwork.Object2D;
import Nyaanwork.WindowSystem.OpenGL;
import Nyaanwork.WindowSystem;

using namespace Nyaanwork;
namespace HOGL = HighOpenGL::Core330;

using Asset::Pixels::RGB;
using RGBs = Asset::Colors<RGB<f32>>;

struct Vertex
{
	vec2<f32> position;
	RGB<f32> color;
};

struct Data
{
	static constexpr StrV vertex =
		R"(#version 330 core
layout (location = 0) in vec2 vertex_pos;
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
	gl_Position = proj_view * model * vec4(vertex_pos, 0, 1);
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

	static constexpr std::array triangle = {
		Vertex{{-0.5f, -0.5f}, RGBs::dark_red},
		Vertex{{0.5f, -0.5f}, RGBs::red},
		Vertex{{0.0f, 0.5f}, RGBs::green},
	};
};

template<typename Vertex, typename Index>
class DrawableMeshObject : public Object2D
{
public:
	using StaticMesh = HOGL::StaticMesh<Vertex, Index>;

	DrawableMeshObject(const Transform& transform, StaticMesh mesh)
		: Object2D(transform), m_mesh(std::move(mesh))
	{}

	void draw(HOGL::CommandBuffer& command_buffer)
	{
		command_buffer->set("model", matrix());
		command_buffer.bind_mesh(m_mesh);
		command_buffer.draw();
	}

private:
	StaticMesh m_mesh;
};

int main(int argc, char** argv)
{
	WindowSystem::Instance instance("nyaanwork_test");
	auto gl_instance
		= instance->create_opengl_instance(WindowSystem::OpenGL::Instance::API::gl);

	auto window = instance->create_window({
		.title = "Camera2D test",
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
		"rotate", Input::Axis1D(Input::Axis1D::Param(Input::Codes::Key::q, -1.f),
								Input::Axis1D::Param(Input::Codes::Key::e, 1.f)));
	hli.axis_add<vec2<f32>>(
		"size",
		Input::Axis2D(
			Input::Axis2D::Param(Input::Codes::Key::up, vec2<f32>(0.f, 1.f)),
			Input::Axis2D::Param(Input::Codes::Key::down, vec2<f32>(0.f, -1.f)),
			Input::Axis2D::Param(Input::Codes::Key::left, vec2<f32>(-1.f, 0.f)),
			Input::Axis2D::Param(Input::Codes::Key::right, vec2<f32>(1.f, 0.f))));

	hli.axis_add<f32>("zoom", Input::Axis1D(Input::Axis1D::Param(
								  Input::Codes::Mouse::wheel_y, -1.f)));

	HOGL::VertexDescriptor vertex_descriptor
		= {.type_size = sizeof(Vertex),
		   .attributes = {
			   {
				   .count = 2,
				   .type = HOGL::VertexDescriptor::AttributeDescriptor::Type::f32,
			   },
			   {
				   .offset = offsetof(Vertex, color),
				   .count = 3,
				   .type = HOGL::VertexDescriptor::AttributeDescriptor::Type::f32,
			   },
		   }};

	DrawableMeshObject<Vertex, void> triangle(
		{}, HOGL::StaticMesh<Vertex, void>(context, vertex_descriptor,
										   HOGL::PrimitiveTopology::triangles,
										   Data::triangle));

	DrawableMeshObject<Vertex, void> triangle_mouse(
		{.size = {0.2f, 0.2f}},
		HOGL::StaticMesh<Vertex, void>(context, vertex_descriptor,
									   HOGL::PrimitiveTopology::triangles,
									   Data::triangle));

	HOGL::Shader::Program program;
	{
		HOGL::Shader::Module vertex(context, {.source = Data::vertex});
		HOGL::Shader::Module fragment(context,
									  {.type = HOGL::Shader::Module::Type::fragment,
									   .source = Data::fragment});

		HOGL::Shader::Program::Info program_info = {
			.modules = {vertex, fragment},
			.layout = {
				.vertex_descriptor = vertex_descriptor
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

	HOGL::CommandBuffer cmd_buf(surface, context);
	cmd_buf.clear_config({
		.flags = HOGL::CommandBuffer::Clear::Flags::color,
		.color = Asset::Colors<Asset::Pixels::RGBA<u8>>::dark_gray,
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

	constexpr f32 default_scale = 4.f;

	Camera2D camera(default_scale, 0.1f, 100.f);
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
				window->title("Camera2D test");
			else
				window->title("Object2D test: Triangle's history");
		}

		auto& obj = [control_camera, &camera, &triangle] -> Object2D&
		{
			if (control_camera)
				return camera;
			else
				return triangle;
		}();

		obj.rotate(hli.axis<f32>("rotate") * 0.01f);

		{
			auto move = hli.axis<vec2<f32>>("move");
			if (length(move) != 0.f)
				move = normalize(move);

			move *= 0.1f;

			Object2D::Directions dirs;

			if (hli.action("use_world_vectors").hold) [[unlikely]]
			{
				dirs.right = move.x * dirs.world_right;
				dirs.up = move.y * dirs.world_up;
			}
			else
			{
				dirs = obj.directions();
				dirs.right = move.x * dirs.right;
				dirs.up = move.y * dirs.up;
			}

			move = dirs.right + dirs.up;

			obj.move(move);
		}

		obj.size(obj.size() + (hli.axis<vec2<f32>>("size") * 0.1f));

		if (control_camera)
			camera.scale(camera.scale() + (hli.axis<f32>("zoom") * 0.1f));

		triangle_mouse.position(
			camera.screen_to_camera(hli.position(), resolution_center));

		if (hli.action("reset").release)
		{
			obj.transform({});

			if (control_camera)
				camera.scale(default_scale);
		}

		cmd_buf.clear();

		cmd_buf.bind_shader_program(program);

		cmd_buf->set("camera.projection", camera.projection_matrix());
		cmd_buf->set("camera.view", camera.view_matrix());

		triangle.draw(cmd_buf);
		triangle_mouse.draw(cmd_buf);

		cmd_buf.swap();
	}

	return 0;
}
