#ifndef GLAPI_H
#define GLAPI_H

#include "pch.h"
#include <cgl/io/xml.hpp>

enum profile_type
{
    PROFILE_ANY           = 0,
    PROFILE_COMPATIBILITY = 1,
    PROFILE_CORE          = 2,
    PROFILE_GLES1         = 4,
    PROFILE_GLES2         = 8,
    PROFILE_GLSC2         = 32,
    PROFILE_REMOVED       = 0x40000000,
    PROFILE_DISABLED      = 0x80000000,
};

// lua 的数据类型
enum LuaType
{
    LUA_VOID,
    LUA_INT,
    LUA_NUMBER,
    LUA_PTR,
};

// GL 枚举
struct enum_t
{
    std::string name;   // 名字
    std::string value;  // 值

    std::string vendor; // default: std
    std::string group;  // default: GL

    int profile;
    std::string version;

    enum_t()
    {
        profile = PROFILE_ANY;
    }

    bool is_compatibility() const
    {
        return profile & PROFILE_COMPATIBILITY;
    }

    bool is_core() const
    {
        return !is_compatibility();
    }

    bool is_removed() const
    {
        return profile & PROFILE_REMOVED;
    }
};

// GL 函数参数
struct param_t
{
    std::string type; // 类型
    std::string var;  // 变量
};

// GL 函数
struct function_t
{
    std::string result;          // 返回值
    std::string name;            // 函数名
    std::vector<param_t> params; // 参数列表

    int profile;
    std::string version;

    function_t()
    {
        profile = PROFILE_ANY;
    }

    bool is_compatibility() const
    {
        return profile & PROFILE_COMPATIBILITY;
    }

    bool is_core() const
    {
        return !is_compatibility();
    }

    bool is_removed() const
    {
        return profile & PROFILE_REMOVED;
    }
};

/*
// 版本或者扩展
struct version_t
{
    std::string name;
    std::list<enum_t> enums;
    std::list<function_t> functions;
};
*/

// 特性
struct feature_t
{
    std::string name;
    std::string api;
    int version;

    std::vector<std::string> types;
    std::vector<std::string> enums;
    std::vector<std::string> functions;
};

class OpenGLAPI
{
public:
    OpenGLAPI();

    int load(const std::string& filename);

    void display();

private:
    xml_document<char> doc;
    xml_node<char> m_node;

    std::map<std::string, enum_t> m_enums;         // 所有枚举
    std::map<std::string, function_t> m_functions; // 所有函数

    std::map<std::string, feature_t> m_features;   // 各版本标准
    std::map<std::string, feature_t> m_extensions; // 扩展标准

    // 固管
    feature_t m_gl320_removed;
    std::map<std::string, int> m_removedEnums; // <名字, 移除的版本号>
    std::map<std::string, int> m_removedFunctions;

    // 枚举组。<组名字, 枚举列表>
    std::map<std::string, std::vector<std::string> > m_enumGroups;

    // Lua 类型映射
    std::map<std::string, int> typeMap;

    feature_t* m_currentFeature = nullptr; // 当前选择的特性
    std::string m_currentEnum;             // 当前选择的枚举
    std::string m_currentFunction;         // 当前选择的函数

    void processFeature();                 // 处理特性
    void processExtensions();              // 处理扩展

    // imgui 控件 id
    int m_id;
    void displayFeature(xml_node<char> feature, bool isExtension);
    void displayFeatures(xml_node<char> root);
    void displayExtensions(xml_node<char> root);

    void displayAll(); // 显示所有枚举和函数
    void displayFeatureData(const feature_t& feature);

    // 输出函数
    void extractFunction(std::ostream& out, const function_t& fn);

    // 输出所有枚举和函数
    void extractLua(std::ostream& out);

    // 输出一个扩展的枚举和函数
    void extractLua(std::ostream& out, const feature_t& feature);

    // 输出兼容函数
    void extractCompatibility(std::ostream& out);

    // 输出头文件
    void extractHeader(std::ostream& out, const feature_t& feature, bool core);
};

// 列表显示节点
CGL_API void display_node(xml_node<char> node)
{
    std::string value = node.value("");

    if (ImGui::TreeNode(
            imgui_format(
                "%s : %s = %s##%p",
                node.name().c_str(),
                xml_node_type_to_string(node.type()).c_str(),
                value.c_str(),
                node
            )
        )) {

        xml_node<char> subnode = node.nodes();
        while (subnode) {
            display_node(subnode);
            subnode = subnode.next();
        }
        ImGui::TreePop();
    }
}

#endif // GLAPI_H
