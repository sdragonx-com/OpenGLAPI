#include "pch.h"
#include "ui.h"
#include "glapi.h"
#include "glewpaser.h"

using namespace std;
using namespace cgl;
using namespace cgl::graphics;

//
// 变量
//

OpenGLAPI api;
GLEWPaser glewPaser;

//
// 函数
//


// main
int main(int argc, char* argv[])
{
    // init window
    GLFWwindow* window = init_glfw("OpenGL", screen.x, screen.y, true);

    // event callbacks
    glfwSetFramebufferSizeCallback(window, reshape_event);
    glfwSetKeyCallback(window, keyboard_event);
    glfwSetMouseButtonCallback(window, mouse_event);
    glfwSetCursorPosCallback(window, motion_event);
    glfwSetScrollCallback(window, scroll_event);
    // glfwSetWindowRefreshCallback(window, display);

    init_pch();
    init_imgui(window);

    // program
    program.load("x:/bin/assets/shaders/phong_shading.vs", "x:/bin/assets/shaders/phong_shading.fs");

    lights[0] = gllight::direction_light(vec3f(1.0f), vec3f(1.0f));

    // textures
    // models

    api.load("GL/gl.xml");
    // glewPaser.load("glew/glew.h");
    // tc.load("glew/glew.h");

    // camera
    camera.set_speed(1.0f);
    camera.lookat(vec3f(5.0f, 5.0, 5.0f), vec3f(0.0f), axis_y);

    double t = glfwGetTime();
    double delay;
    while (glfwWindowShouldClose(window) == GLFW_FALSE) {
        glfwPollEvents();

        // update
        delay = glfwGetTime() - t;
        cgl::update(window, camera, delay);
        update(window, delay);
        t = glfwGetTime();

        // display
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        display(window);
        display_ui(window);

        // swap buffers
        glfwSwapBuffers(window);
    }

    imgui_shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

void reshape_event(GLFWwindow* window, int width, int height)
{
    if (width == 0 || height == 0) { // Window size cannot be 0
        return;
    }
    screen = vec2i(width, height);
    glViewport(0, 0, width, height);
}

void keyboard_event(GLFWwindow* window, int key, int scancode, int action, int modifier)
{
    if (action == GLFW_PRESS) {
        state.input(window, key);
    }

    if (ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows | ImGuiFocusedFlags_AnyWindow)) {
        return;
    }

    switch (action) {
    case GLFW_PRESS:
        switch (key) {
        case GLFW_KEY_1:
            break;
        case GLFW_KEY_2:
            break;
        case GLFW_KEY_3:
            break;
        case GLFW_KEY_4:
            break;

        case GLFW_KEY_SPACE:
            break;

        default:
            break;
        }
        break;
    case GLFW_RELEASE:
        break;
    case GLFW_REPEAT:
        break;
    default:
        break;
    }
}

void mouse_event(GLFWwindow* window, int button, int action, int mods)
{
    if (ImGui::IsWindowHovered(ImGuiHoveredFlags_RootAndChildWindows | ImGuiHoveredFlags_AnyWindow | ImGuiHoveredFlags_AllowWhenBlockedByPopup)) {
        return;
    }

    switch (action) {
    case GLFW_PRESS:
        lastpos      = mouse;
        mouse_button = button;
        switch (button) {
        case GLFW_MOUSE_BUTTON_LEFT:
            // printf("mouse left button down\n");
            break;
        case GLFW_MOUSE_BUTTON_MIDDLE:
            break;
        case GLFW_MOUSE_BUTTON_RIGHT:
            break;
        default:
            break;
        }
        break;
    case GLFW_RELEASE:
        switch (button) {
        case GLFW_MOUSE_BUTTON_LEFT:
            // printf("mouse left button up\n");
            break;
        case GLFW_MOUSE_BUTTON_MIDDLE:
            break;
        case GLFW_MOUSE_BUTTON_RIGHT:
            break;
        default:
            break;
        }
        mouse_button = -1;
        break;
    default:
        break;
    }
}

void motion_event(GLFWwindow* window, double x, double y)
{
    // printf("mouse move : %d, %d\n", int(x), int(y));
    mouse = vec2f(x, y);

    if (ImGui::IsWindowHovered(ImGuiHoveredFlags_RootAndChildWindows | ImGuiHoveredFlags_AnyWindow | ImGuiHoveredFlags_AllowWhenBlockedByPopup)) {
        if (mouse_button != -1) {
            lastpos = mouse;
        }
        return;
    }

    vec2f offset;
    switch (mouse_button) {
    case GLFW_MOUSE_BUTTON_LEFT:
        offset = mouse - lastpos;

        camera.touch(-offset.x, -offset.y);

        lastpos = mouse;
        break;
    case GLFW_MOUSE_BUTTON_RIGHT:
        break;
    case GLFW_MOUSE_BUTTON_MIDDLE:
        break;
    default:
        break;
    }
}

void scroll_event(GLFWwindow* window, double x, double y)
{
    // printf("scroll : %0.3lf, %0.3lf\n", x, y);

    if (ImGui::IsWindowHovered(ImGuiHoveredFlags_RootAndChildWindows | ImGuiHoveredFlags_AnyWindow | ImGuiHoveredFlags_AllowWhenBlockedByPopup)) {
        return;
    }
}

void update(GLFWwindow* window, double delay)
{
    cgl::update(window, camera, delay);
}

void display(GLFWwindow* window)
{
    state.use();

    float aspect = static_cast<float>(screen.x) / screen.y;
    projection   = glm::perspective(glm::radians(60.0f), aspect, 1.0f, 1000.0f);
    view         = camera.matrix();
    model        = mat4f(1.0f);

    program.begin();
    program.update("projection", projection);
    program.update("view", view);
    program.update("model", model);
    program.update("view_position", camera.position());

    for (int i = 0; i < MAX_LIGHTS; ++i) {
        set_light(program, i, lights[i]);
    }

    // env
    draw_env();

    // todo...

    set_material(program, material);
    texTest.bind();
    fill_cube(program, vec3f(0.0f), 1.0f);

    program.end();
}

void display_ui(GLFWwindow* window)
{
    glViewport(0, 0, screen.x, screen.y);

    // imgui
    imgui_begin();
    display_main_menu(window);
    display_dock_space();

    api.display();
    glewPaser.display();

    imgui_end();
}
