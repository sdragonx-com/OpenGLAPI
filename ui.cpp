#include "ui.h"

static bool _m_aboutWindow = false;
static bool _m_lightingWindow = false;

void display_about(GLFWwindow* window);
void display_lighting(GLFWwindow* window);

// 主菜单
void display_main_menu(GLFWwindow* window)
{
    if (ImGui::BeginMainMenuBar()) {
        ImVec2 size = ImGui::GetItemRectSize();

        // 文件
        if (ImGui::BeginMenu(u8"文件")) {
            if (ImGui::MenuItem(u8"新建\tCtrl+N")) {
            }
            if (ImGui::MenuItem(u8"打开")) {
                //ui_open_dialog.state = glui_state::show;

                // 打开模型
                //GLFWwindow* window = glfwGetCurrentContext();
                //HWND hwnd = glfwGetWin32Window(window);
                //std::string filename = show_open(hwnd, ".", model_filter);
                //if (!filename.empty()) {
                //    //singleton<assets>::instance.
                //    hero.dispose();
                //    hero.load(filename);
                //}
            }
            if (ImGui::MenuItem(u8"保存")) {
            }
            if (ImGui::MenuItem(u8"另存为...")) {
            }
            if (ImGui::MenuItem(u8"关闭")) {
            }

            ImGui::Separator();

            if (ImGui::MenuItem(u8"退出")) {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }

            ImGui::EndMenu();
        }

        // 渲染
        if (ImGui::BeginMenu(u8"渲染")) {
            /*
            if (ImGui::BeginMenu(u8"填充")) {
                if (ImGui::RadioButton(u8"点", state.fillMode == GL_POINT)) {
                    state.fillMode = GL_POINT;
                }
                if (ImGui::RadioButton(u8"线", state.fillMode == GL_LINE)) {
                    state.fillMode = GL_LINE;
                }
                if (ImGui::RadioButton(u8"填充", state.fillMode == GL_FILL)) {
                    state.fillMode = GL_FILL;
                }
                ImGui::EndMenu();
            }
            */
            ImGui::Text(u8"填充");
            if (ImGui::RadioButton(u8"点", state.fillMode == GL_POINT)) {
                state.fillMode = GL_POINT;
            }
            if (ImGui::RadioButton(u8"线", state.fillMode == GL_LINE)) {
                state.fillMode = GL_LINE;
            }
            if (ImGui::RadioButton(u8"填充", state.fillMode == GL_FILL)) {
                state.fillMode = GL_FILL;
            }
            ImGui::Separator();
            ImGui::Checkbox(u8"背面剔除", &state.cullFace);
            ImGui::Checkbox(u8"深度测试", &state.depthTest);
            ImGui::Checkbox(u8"Alpha 测试", &state.alphaTest);
            ImGui::Checkbox(u8"纹理映射", &state.textureMap);
            ImGui::Checkbox(u8"光照", &state.lighting);
            ImGui::BeginDisabled(state.lighting == false);
            ImGui::Checkbox(u8"阴影", &state.shadowMap);
            ImGui::EndDisabled();
            ImGui::Separator();
            if (ImGui::Checkbox(u8"垂直同步", &state.vsync)) {
                glfwSwapInterval(state.vsync ? 1 : 0);
            }

            ImGui::EndMenu();
        }

        // 查看
        if (ImGui::BeginMenu(u8"查看")) {
            ImGui::Checkbox(u8"地面", &state.showPlane);
            ImGui::Checkbox(u8"坐标", &state.showCoordinates);
            ImGui::Checkbox(u8"网格", &state.showGrids);
            ImGui::Separator();
            if (ImGui::MenuItem(u8"光源材质", nullptr)) {
                _m_lightingWindow = true;
            }

            ImGui::EndMenu();
        }

        // 场景
        if (ImGui::BeginMenu(u8"场景")) {


            ImGui::EndMenu();
        }

        // help
        if (ImGui::BeginMenu(u8"帮助")) {
            if (ImGui::MenuItem(u8"关于")) {
                _m_aboutWindow = true;
            }

            ImGui::EndMenu();
        }

        // mouse
        double x, y;
        glfwGetCursorPos(window, &x, &y);
        ImGui::Indent(size.x - 320.0f);
        ImGui::Text(u8"mouse: %0.2lf, %0.2lf", x, y);

        // fps
        float fps = ImGui::GetIO().Framerate;
        ImVec4 color;
        if (fps < 20.0f) {
            color = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
        }
        else if (fps < 40.0f) {
            color = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);
        }
        else {
            color = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);
        }
        ImGui::Indent(200.0f);
        ImGui::TextColored(color, "fps: %0.2f", fps);
    }
    ImGui::EndMainMenuBar();

    // about
    display_about(window);

    // lighting
    display_lighting(window);
}

void display_about(GLFWwindow* window)
{
    if (_m_aboutWindow) {
        if (ImGui::Begin(u8"About", &_m_aboutWindow, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings)) {
            ImGui::SetWindowSize(ImVec2(400.0f, 300.0f));
            ImGui::Text(u8"OpenGL Application...");
        }
        ImGui::End();
    }
}

// 光照材质窗口
void display_lighting(GLFWwindow* window)
{
    if (_m_lightingWindow) {
        if (ImGui::Begin(u8"光照##lighting", &_m_lightingWindow)) {
            display_lights(lights, countof(lights));
            display_material(material);
            display_fog(fog);
        }
        ImGui::End();
    }
}
