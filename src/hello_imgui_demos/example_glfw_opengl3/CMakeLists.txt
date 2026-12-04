include(hello_imgui_add_app)
# The fonts come from the docking demo's assets (Playbox, NotoEmoji) and hello_imgui's common assets
hello_imgui_add_app(example_glfw_opengl3 example_glfw_opengl3.cpp ASSETS_LOCATION ../hello_imgui_demodocking/assets)
find_package(OpenGL REQUIRED)
target_link_libraries(example_glfw_opengl3 PRIVATE OpenGL::GL)
