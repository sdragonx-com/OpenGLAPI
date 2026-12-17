#include "glewpaser.h"

enum ParseState
{
};

GLEWPaser::GLEWPaser()
{
}

int GLEWPaser::load(const std::string& filename)
{
    std::ifstream in(filename);

    if (in.fail()) {
        return -1;
    }

    std::string line;
    std::string tag;
    std::string str;

    feature_t* feature = nullptr;
    std::string space;
    std::string result;
    std::string name;
    std::vector<std::string> params;

    while (!in.eof()) {
        std::getline(in, line);

        // skip empty line
        if (line.empty()) {
            continue;
        }

        std::stringstream stm(line);
        stm >> tag;

        if (!feature) {
            if (tag == "/*") { // 查找块
                stm >> str;

                if (str.empty()) {
                    continue;
                }

                if (str[0] == '-') {
                    stm >> str;

                    if (str == "GLU") {
                        continue;
                    }

                    if (str == "*/") {
                        break;
                    }

                    space         = str;
                    feature       = &m_data[str];
                    feature->name = str;
                    m_features.push_back(feature);

                    // std::cout << str << std::endl;
                }
            }
        }
        else {
            if (tag == "#endif" && line.find(space) != std::string::npos) { // #endif /* GL_VERSION_1_1 */
                feature = nullptr;
            }
            else if (tag == "#define") {
                stm >> str;

                if (str == space) { // #define GL_VERSION_1_1 1
                    // todo...
                }
                else if (str[0] == 'G' && str[1] == 'L' && str[2] == '_') { // enum
                    enum_t e;
                    e.name = str;
                    stm >> e.value;
                    m_enums[e.name] = e;
                    feature->enums.push_back(e.name);
                }
                else {
                    // std::cout << str << std::endl;
                }
            }
            else if (tag == "GLAPI") { // 函数
                stm >> result;
                stm >> str;
                stm >> name;

                size_t pos1 = line.find_last_of('(') + 1;
                size_t pos2 = line.find_last_of(')') + 0;

                split(params, line.begin() + pos1, line.begin() + pos2, ',');

                // std::cout << result << " " << name << " " << line.substr(pos1, pos2 - pos1) << std::endl;
                function_t func;
                func.result = result;
                func.name   = name;

                for (auto p: params) {
                    size_t pos = p.find_last_of(" *") + 1;
                    // func.params.push_back(std::make_pair(p.substr(0, pos), p.substr(pos)));
                }

                m_functions[func.name] = func;
                feature->functions.push_back(func.name);
            }
            else if (tag == "typedef") {
                stm >> result;
                stm >> str;

                if (str == "GLAPIENTRY") { // 函数
                    stm >> name;
                    std::cout << result << " " << name << std::endl;
                }
                else if (str == "(GLAPIENTRY") { // 函数指针
                }
            }
            else {
                // std::cout << tag << std::endl;
            }
        }
    }

    std::cout.flush();

    return 0;
}

void GLEWPaser::display()
{
    if (ImGui::Begin("OpenGL API")) {
        for (auto feature: m_features) {
            if (ImGui::CollapsingHeader(feature->name.c_str())) {
                if (ImGui::TreeNode("enum")) {
                    for (auto e: feature->enums) {
                        // ImGui::Text("%s = %s", e.name.c_str(), e.value.c_str());
                    }
                    ImGui::TreePop();
                }
                if (ImGui::TreeNode("functions")) {
                    /*
                    for (auto f: v->functions) {
                        std::string str;
                        str = f.result + " " + f.name.c_str();

                        str.push_back('(');
                        for (auto p: f.params) {
                            str += p.first;
                            str += " = ";
                            str += p.second;
                            str += ", ";
                        }
                        str.push_back(')');

                        ImGui::Text("%s", str.c_str());
                    }
                    */

                    for (auto f: feature->functions) {
                        /*
                        ImGui::TextColored(ImColors::blue, "%s", f.result.c_str());
                        ImGui::SameLine();
                        ImGui::Text("%s (", f.name.c_str());
                        for (auto p: f.params) {
                            ImGui::SameLine();
                            // ImGui::TextColored(ImColors::blue, "%s", p.first.c_str());
                            // ImGui::SameLine();
                            // ImGui::Text("%s", p.second.c_str());
                        }
                        ImGui::SameLine();
                        ImGui::Text(")");
                        */
                    }

                    ImGui::TreePop();
                }
            }
        }
    }
    ImGui::End();
}
