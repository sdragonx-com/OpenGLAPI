#include "utils.h"

//------------------------------------------------------------------------------
// 开发商
//------------------------------------------------------------------------------

struct VENDOR_T
{
    const char* name;
    bool checked;
};

VENDOR_T VENDORS[] = {
    {    "3DFX", true },
    {     "AMD", true },
    { "ANDROID", true },
    {   "ANGLE", true },
    {   "APPLE", true },
    {     "ARB", true },
    {     "ARM", true },
    {     "ATI", true },
    {     "DMP", true },
    {     "EXT", true },
    {      "FJ", true },
    { "GREMEDY", true },
    {      "HP", true },
    {     "IBM", true },
    {     "IMG", true },
    {    "INGR", true },
    {   "INTEL", true },
    {     "KHR", true },
    {    "MESA", true },
    {   "MESAX", true },
    {      "NV", true },
    {     "NVX", true },
    {     "OES", true },
    {     "OML", true },
    {     "OVR", true },
    {     "PGI", true },
    {    "QCOM", true },
    {    "REND", true },
    {      "S3", true },
    {     "SGI", true },
    {    "SGIS", true },
    {    "SGIX", true },
    {     "SUN", true },
    {    "SUNX", true },
    {     "VIV", true },
    {     "WIN", true },
};

// 显示开发商列表
void display_vendors()
{
    if (ImGui::Button(u8"全选##vendors")) {
        for (size_t i = 0; i < countof(VENDORS); ++i) {
            VENDORS[i].checked = true;
        }
    }
    ImGui::SameLine();
    if (ImGui::Button(u8"全部取消##vendors")) {
        for (size_t i = 0; i < countof(VENDORS); ++i) {
            VENDORS[i].checked = false;
        }
    }
    for (size_t i = 0; i < countof(VENDORS); ++i) {
        ImGui::Checkbox(VENDORS[i].name, &VENDORS[i].checked);
    }
}

// 检查开发商
// GL_ATI_vertex_array_object
bool check_vendor(const std::string& name)
{
    std::string vendor = name.substr(3, name.find('_', 3) - 3);
    for (size_t i = 0; i < countof(VENDORS); ++i) {
        if (VENDORS[i].checked && VENDORS[i].name == vendor) {
            return true;
        }
    }
    return false;
}

// 检查枚举扩展开发商
// GL_OBJECT_BUFFER_SIZE_ATI
bool check_enum_extension(const std::string& name)
{
    size_t pos         = name.find_last_of('_');
    std::string vendor = name.substr(pos + 1, name.length() - pos - 1);

    for (size_t i = 0; i < countof(VENDORS); ++i) {
        if (VENDORS[i].name == vendor) {
            return VENDORS[i].checked;
        }
    }
    return true;
}

// 检查函数扩展开发商
// glFragmentShaderDestMaskATI
bool check_function_extension(const std::string& name)
{
    for (size_t i = 0; i < countof(VENDORS); ++i) {
//        if (VENDORS[i].checked && VENDORS[i].name == vendor) {
//            return true;
//        }
    }
    return true;
}

//------------------------------------------------------------------------------
// API 支持
//------------------------------------------------------------------------------

struct SUPPORTS_T
{
    const char* name;
    uint32_t profile;
    bool checked;
};

SUPPORTS_T SUPPORTS[] = {
    {       "gl", PROFILE_COMPATIBILITY, true },
    {   "glcore",          PROFILE_CORE, true },
    {    "gles2",         PROFILE_GLES2, true },
    {    "glsc2",         PROFILE_GLSC2, true },
    { "disabled",      PROFILE_DISABLED, true },
};

void display_supperted()
{
    for (size_t i = 0; i < countof(SUPPORTS); ++i) {
        if (i != 0) {
            // ImGui::SameLine();
        }
        ImGui::Checkbox(SUPPORTS[i].name, &SUPPORTS[i].checked);
    }
}

int get_supperted()
{
    int filter = 0;
    for (size_t i = 0; i < countof(SUPPORTS); ++i) {
        if (SUPPORTS[i].checked) {
            filter |= SUPPORTS[i].profile;
        }
    }

    return filter;
}

// supported="gl|glcore|gles2|glsc2|disabled"
int parse_supported(const std::string& supported)
{
    std::vector<std::string> list;
    split(list, supported, '|');
    int profile = 0;

    for (auto s: list) {
        int p = 0;
        if (s == "gl") {
            p |= PROFILE_COMPATIBILITY;
        }
        if (s == "glcore") {
            p |= PROFILE_CORE;
        }
        if (s == "gles1") {
            p |= PROFILE_GLES1;
        }
        if (s == "gles2") {
            p |= PROFILE_GLES2;
        }
        if (s == "glsc2") {
            p |= PROFILE_GLSC2;
        }
        if (s == "disabled") {
            p |= PROFILE_DISABLED;
        }

        if (p != 0) {
            profile |= p;
        }
        else {
            printf("unknown supported: %s\n", s.c_str());
        }
    }

    return profile;
}

//------------------------------------------------------------------------------
// 显示函数
//------------------------------------------------------------------------------

bool display_function(const function_t& fn)
{
    ImGui::TextColored(ImColors::blue, "%s", fn.result.c_str());
    ImGui::SameLine();
    bool click = false;
    if (fn.profile & PROFILE_COMPATIBILITY) {
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(128, 128, 0, 255));
        click = ImGui::Selectable(fn.name.c_str());
        ImGui::PopStyleColor(1);
    }
    else if (fn.profile & PROFILE_REMOVED) {
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(128, 128, 128, 255));
        click = ImGui::Selectable(fn.name.c_str());
        ImGui::PopStyleColor(1);
    }
    else {
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(0, 0, 0, 255));
        click = ImGui::Selectable(fn.name.c_str());
        ImGui::PopStyleColor(1);
    }

    ImGui::SameLine();
    ImGui::Text("(");
    ImGui::SameLine();
    for (auto param: fn.params) {
        ImGui::SameLine();
        ImGui::TextColored(ImColors::blue, "%s", param.type.c_str());
        ImGui::SameLine();
        ImGui::Text("%s", param.var.c_str());
    }
    ImGui::SameLine();
    ImGui::Text(")");

    return click;
}

// 显示函数属性
void display_function_property(const function_t& fn)
{
    ImGui::Text("%s", fn.name.c_str());
    ImGui::Separator();
    if (fn.profile & PROFILE_COMPATIBILITY) {
        ImGui::Text("compatibility");
    }
    if (fn.profile & PROFILE_CORE) {
        ImGui::Text("core");
    }
    if (fn.profile & PROFILE_REMOVED) {
        ImGui::Text("removed");
    }
}
