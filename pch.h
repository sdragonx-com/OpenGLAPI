#pragma once

#ifdef _MSC_VER
    #pragma warning(disable : 4819) // 该文件包含不能在当前代码页(936)中表示的字符。
    #pragma warning(disable : 4828) // 文件包含在偏移 0x0000 处开始的字符，该字符在当前源字符集中无效(代码页 65001)。

    // #define CGL_USE_GLM98
    #define CGL_USE_GLFW
    #define CGL_USE_GLEW
    #define GLEW_STATIC

#elif defined(__GNUC__)
    #pragma GCC diagnostic ignored "-Wunused-function"
    #pragma GCC diagnostic ignored "-Wunused-parameter"
    #pragma GCC diagnostic ignored "-Wunused-but-set-variable"
    #pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif

#include <cgl/public.h>
#include <cgl/math.hpp>
#include <cgl/graphics.hpp>

#include <cgl/assets.hpp>
#include <cgl/graphics/3d/camera.hpp>
#include <cgl/graphics/3d/camera_update.hpp>
#include <cgl/graphics/3d/drawing.hpp>

#include <cgl/graphics/gl/glstate.hpp>
//#include <cgl/graphics/gl/glcontext.hpp>
#include <cgl/graphics/gl/glimage.hpp>
#include <cgl/graphics/gl/glprogram.hpp>
#include <cgl/graphics/gl/glmodel.hpp>
#include <cgl/graphics/gl/utils/glaxis.hpp>

#include <cgl/platform/glfw/public.h>
#include <cgl/platform/imgui/ui.hpp>
#include <cgl/platform/imgui/imgui_gl3.hpp>

#include <cgl/graphics/vertex_array.hpp>

using namespace cgl;
using namespace cgl::graphics;

extern vec2i screen;
extern vec2f mouse;
extern vec2f lastpos;
extern int mouse_button;

extern glpipeline_state state;

// camera
extern glcamera camera;

// shader
extern glprogram program;

// matrix
extern mat4f projection;
extern mat4f view;
extern mat4f model;

// light & materials
extern gllight lights[MAX_LIGHTS];
extern glmaterial material;
extern glfog fog;

// model
extern glmesh mesh;
extern glmesh cube;
extern glmesh sphere;
extern glmesh sphereWire;

extern glmodel heroModel;

// texture
extern glimage texEmpty;    // 白色 2x2 纹理
extern glimage texTest;

// events
void reshape_event(GLFWwindow* window, int width, int height);
void keyboard_event(GLFWwindow* window, int key, int scancode, int action, int modifier);
void mouse_event(GLFWwindow* window, int button, int action, int mods);
void motion_event(GLFWwindow* window, double x, double y);
void scroll_event(GLFWwindow* window, double x, double y);
void update(GLFWwindow* window, double delay);
void display(GLFWwindow* window);
void display_ui(GLFWwindow* window);


void init_pch();

// 绘制辅助体
void draw_env();

