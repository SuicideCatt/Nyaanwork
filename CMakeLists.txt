cmake_minimum_required(VERSION 3.30.9)

project(Nyaanwork
	VERSION 0.0.1
	DESCRIPTION "Framework for make games or game engines, nyaa~~~~"
	LANGUAGES CXX
)

add_subdirectory(third_party/module/cmake-kconfig)

include(cmake/list_directory.cmake)
include(cmake/module.cmake)

add_library(Nyaanwork INTERFACE)
kconfig_add_menu(Nyaanwork Kconfig)

target_compile_features(Nyaanwork INTERFACE cxx_std_23)
target_include_directories(Nyaanwork
	INTERFACE "${CMAKE_BINARY_DIR}/Nyaanwork/include"
)

add_library(Nyaanwork-SystemLibraries INTERFACE)
add_subdirectory(cross)
if (MINGW OR CONFIG_NYAANWORK_CROSS_COMPILE_FROM_LINUX)
	target_link_options(Nyaanwork-SystemLibraries INTERFACE "-pthread")
	target_link_libraries(Nyaanwork-SystemLibraries INTERFACE stdc++exp pthread)
endif()

add_subdirectory(third_party)

nyaanwork_add_module(Core DEPENDS SystemLibraries)
nyaanwork_add_module_with_config(Asset NYAANWORK_ASSET DEPENDS Core)
nyaanwork_add_module_with_config(WindowSystem NYAANWORK_WINDOW_SYSTEM
								 DEPENDS Core OPTIONAL Asset)
nyaanwork_add_module_with_config(Input NYAANWORK_INPUT
								 DEPENDS Core WindowSystem)
nyaanwork_add_module_with_config(ImGUI NYAANWORK_IMGUI
								 DEPENDS Core WindowSystem
								 BINARY imgui)
nyaanwork_add_module_with_config(HighOpenGL NYAANWORK_HIGH_OPENGL
								 DEPENDS Core WindowSystem
								 OPTIONAL Asset
								 BINARY glad_core330)
nyaanwork_add_module_with_config(Object NYAANWORK_OBJECT
								 DEPENDS Core)

include(cmake/scan.cmake)
include(cmake/run.cmake)

if(CONFIG_NYAANWORK_TESTS)
	add_subdirectory(tests)
endif()
