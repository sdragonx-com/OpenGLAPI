#include "pch.h"
#include <cgl/source.hpp>

using namespace std;
using namespace cgl;
using namespace cgl::graphics;

#if 0

// http://developer.download.nvidia.com/devzone/devcenter/gamegraphics/files/OptimusRenderingPolicies.pdf
// The following line is to favor the high performance NVIDIA GPU if there are multiple GPUs
// Has to be .exe module to be correctly detected.
extern "C" __declspec(dllexport) uint32_t NvOptimusEnablement = 0x00000001;

// And the AMD equivalent
// Also has to be .exe module to be correctly detected.
extern "C" __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 0x00000001;

#endif

std::string assetsDir = "x:/bin/assets/";

vec2i screen = vec2i(1280, 720);

vec2f mouse;
vec2f lastpos;
int mouse_button = -1;

glpipeline_state state;

// camera
glcamera camera;

// shader
glprogram program;

// matrix
mat4f projection;
mat4f view;
mat4f model;

// light & materials
gllight lights[MAX_LIGHTS];
glmaterial material;
glfog fog;

// model
static glaxis _m_axis;
static glmesh _m_gridline;
glmesh mesh;
glmesh cube;
glmesh sphere;
glmesh sphereWire;

glmodel heroModel;

// texture
glimage texEmpty;       // 白色 2x2 纹理
glimage texTest;



void init_pch()
{
    //
    // 纹理
    //

    vec4ub data[] = { vec4ub(255), vec4ub(255), vec4ub(255), vec4ub(255) };
    texEmpty.create(2, 2, GL_RGBA, data, GL_RGBA, false, false, true);
    singleton<glimage, CGL_WHITE_TEXTURE>::instance = texEmpty;

    texTest.load(assetsDir + "images/test.png"); // , false, false, true, true);

    //
    // 材质
    //

    material = glmaterial::lighting_material();

    //
    // 模型
    //

    vertex_array va;
    int n = 32;

    // 坐标轴
    _m_axis.init();

    // 网格线
    va.dispose();
    make_smooth_circular_gridline(va, 0.0f, 100);
    _m_gridline.init(va);
    _m_gridline.set_material(glmaterial::default_material());

    // 线框球体
    va.dispose();
    make_wire_sphere(va, 1.0f, n, n);
    sphereWire.init(va);

    // 实心球体
    va.dispose();
    make_sphere(va, 1.0f, n, n);
    sphere.init(va);
}

// 绘制辅助体
void draw_env()
{
    int st = CGL_STATE_TEXTURE | CGL_STATE_LIGHTING;
    program.update("state", st);
    program.update("model", mat4f(1.0f));

    if (state.showGrids) {
        _m_gridline.paint(program);
    }

    if (state.showCoordinates) {
        //set_material(program, glmaterial::default_material());
        //draw_coordinate(program, 1000.0f);
        set_material(program, glmaterial::lighting_material());
        _m_axis.draw(program, view, 0, screen.y - 128, 128);
    }
    
    if (state.showPlane) {
        set_material(program, material);
        draw_plane(program, 0.0f, 0.0f, 0.0f, 20.0f, 0.0f, 0.0f, 8.0f, 8.0f);
    }
}
