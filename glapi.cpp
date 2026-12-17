#include "glapi.h"
#include "utils.h"

using namespace std;

//------------------------------------------------------------------------------

// 忽略的组
// const std::string SKIP_GROUPS[] = {
//    "",
//};

// 版本列表
const std::string EX_FEATURES[] = {
    "GL_VERSION_1_0",
    "GL_VERSION_1_1",
    "GL_VERSION_1_2",
    "GL_VERSION_1_3",
    "GL_VERSION_1_4",
    "GL_VERSION_1_5",
    "GL_VERSION_2_0",
    "GL_VERSION_2_1",
    "GL_VERSION_3_0",
    "GL_VERSION_3_1",
    "GL_VERSION_3_2",
    "GL_VERSION_3_3",
    "GL_VERSION_4_0",
    "GL_VERSION_4_1",
    "GL_VERSION_4_2",
    "GL_VERSION_4_3",
    "GL_VERSION_4_4",
    "GL_VERSION_4_5",
    "GL_VERSION_4_6",
};

// 扩展列表
const std::string EX_EXTENSIONS[] = {
    ""
};

// lua 返回值映射
const std::pair<std::string, int> EX_RESULT_TYPES[] = {
    {   "GLVULKANPROCNV",    LUA_PTR },
    {       "GLbitfield",    LUA_PTR },
    {        "GLboolean",    LUA_INT },
    {           "GLenum",    LUA_INT },
    {          "GLfloat", LUA_NUMBER },
    {      "GLhandleARB",    LUA_INT },
    {            "GLint",    LUA_INT },
    {         "GLintptr",    LUA_INT },
    {          "GLsizei",    LUA_INT },
    {           "GLsync",    LUA_PTR },
    {          "GLubyte",    LUA_PTR }, // glGetString
    {           "GLuint",    LUA_INT },
    {         "GLuint64",    LUA_INT },
    {         "GLushort",    LUA_INT },
    { "GLvdpauSurfaceNV",    LUA_PTR },
    {            "void ",   LUA_VOID },
    {           "void *",    LUA_PTR },
};

// lua 参数映射
// OpenGL 参数类型列表，lua 就使用了两种数据类型 int 和 double
const std::pair<std::string, int> EX_LUA_TYPES[] = {
    {              "GLDEBUGPROC",    LUA_PTR },
    {           "GLDEBUGPROCAMD",    LUA_PTR },
    {           "GLDEBUGPROCARB",    LUA_PTR },
    {           "GLDEBUGPROCKHR",    LUA_PTR },
    {               "GLbitfield",    LUA_INT },
    {                "GLboolean",    LUA_INT },
    {              "GLboolean *",    LUA_PTR },
    {                   "GLbyte",    LUA_INT },
    {                 "GLchar *",    LUA_PTR },
    {              "GLcharARB *",    LUA_PTR },
    {                 "GLclampd", LUA_NUMBER },
    {                 "GLclampf", LUA_NUMBER },
    {                 "GLclampx",    LUA_INT },
    {                 "GLdouble", LUA_NUMBER },
    {               "GLdouble *",    LUA_PTR },
    {     "GLeglClientBufferEXT",    LUA_PTR },
    {            "GLeglImageOES",    LUA_PTR },
    {                   "GLenum",    LUA_INT },
    {                 "GLenum *",    LUA_PTR },
    {                  "GLfixed",    LUA_INT },
    {                "GLfixed *",    LUA_PTR },
    {                  "GLfloat", LUA_NUMBER },
    {                "GLfloat *",    LUA_PTR },
    {                 "GLhalfNV", LUA_NUMBER },
    {              "GLhandleARB",    LUA_INT },
    {            "GLhandleARB *",    LUA_PTR },
    {                    "GLint",    LUA_INT },
    {                  "GLint *",    LUA_PTR },
    {                  "GLint64",    LUA_INT },
    {                "GLint64 *",    LUA_PTR },
    {               "GLint64EXT",    LUA_INT },
    {             "GLint64EXT *",    LUA_PTR },
    {                 "GLintptr",    LUA_INT },
    {              "GLintptrARB",    LUA_INT },
    {                  "GLshort",    LUA_INT },
    {                  "GLsizei",    LUA_INT },
    {                "GLsizei *",    LUA_PTR },
    {               "GLsizeiptr",    LUA_INT },
    {            "GLsizeiptrARB",    LUA_INT },
    {                   "GLsync",    LUA_PTR },
    {                  "GLubyte",    LUA_INT },
    {                "GLubyte *",    LUA_PTR },
    {                   "GLuint",    LUA_INT },
    {                 "GLuint *",    LUA_PTR },
    {                 "GLuint64",    LUA_INT },
    {               "GLuint64 *",    LUA_PTR },
    {              "GLuint64EXT",    LUA_INT },
    {            "GLuint64EXT *",    LUA_PTR },
    {                 "GLushort",    LUA_INT },
    {               "GLushort *",    LUA_PTR },
    {         "GLvdpauSurfaceNV",    LUA_PTR },
    {        "const GLboolean *",    LUA_PTR },
    {       "const GLboolean **",    LUA_PTR },
    {           "const GLbyte *",    LUA_PTR },
    {           "const GLchar *",    LUA_PTR },
    {     "const GLchar *const*",    LUA_PTR },
    {        "const GLcharARB *",    LUA_PTR },
    {       "const GLcharARB **",    LUA_PTR },
    {         "const GLclampf *",    LUA_PTR },
    {         "const GLdouble *",    LUA_PTR },
    {           "const GLenum *",    LUA_PTR },
    {          "const GLfixed *",    LUA_PTR },
    {          "const GLfloat *",    LUA_PTR },
    {         "const GLhalfNV *",    LUA_PTR },
    {            "const GLint *",    LUA_PTR },
    {             "const GLint*",    LUA_PTR },
    {          "const GLint64 *",    LUA_PTR },
    {       "const GLint64EXT *",    LUA_PTR },
    {         "const GLintptr *",    LUA_PTR },
    {          "const GLshort *",    LUA_PTR },
    {          "const GLsizei *",    LUA_PTR },
    {       "const GLsizeiptr *",    LUA_PTR },
    {          "const GLubyte *",    LUA_PTR },
    {           "const GLuint *",    LUA_PTR },
    {         "const GLuint64 *",    LUA_PTR },
    {      "const GLuint64EXT *",    LUA_PTR },
    {         "const GLushort *",    LUA_PTR },
    { "const GLvdpauSurfaceNV *",    LUA_PTR },
    {             "const void *",    LUA_PTR },
    {            "const void **",    LUA_PTR },
    {       "const void *const*",    LUA_PTR },
    {     "struct _cl_context *",    LUA_PTR },
    {       "struct _cl_event *",    LUA_PTR },
    {                   "void *",    LUA_PTR },
    {                  "void **",    LUA_PTR },
};

// lua 函数前缀
std::string prefix(const std::string& str)
{
    return "__lua_" + str;
}

//------------------------------------------------------------------------------

/*
分组：
comment
kinds
types
enums
commands
feature
extensions

<commands namespace="GL">
    <command>
        <proto>void <name>glBegin</name></proto>
        <param group="PrimitiveType"><ptype>GLenum</ptype> <name>mode</name></param>
        <glx type="render" opcode="4"/>
    </command>
</commands>

<feature api="gl" name="GL_VERSION_1_0" number="1.0">
    <require>
        <type name="GLvoid" comment="No longer used in headers"/>
        <enum name="GL_DEPTH_BUFFER_BIT"/>
        <command name="glCullFace"/>
    </require>
</feature>

<extension name="GL_NV_shader_buffer_load" supported="gl|glcore">
    <require>
        <enum name="GL_BUFFER_GPU_ADDRESS_NV"/>
        <command name="glMakeBufferResidentNV"/>
    </require>
</extension>

<enum value="0x0001" name="GL_LINES" group="PrimitiveType"/>
*/

//------------------------------------------------------------------------------

OpenGLAPI::OpenGLAPI()
{
}

int OpenGLAPI::load(const std::string& filename)
{
    doc.load(filename.c_str());
    if (doc.is_null()) {
        return -1;
    }

    xml_node<char> root = doc.nodes("registry");

    std::set<std::string> resultTypes; // 统计所有函数返回值类型
    std::set<std::string> paramTypes;  // 统计所有函数参数类型

    // 枚举
    xml_node<char> enums = root.nodes("enums");
    while (enums) {
        std::string group = enums.attributes("group").value();
        if (group.empty())
            group = "GL"; // enums.attributes("comment").value("none").c_str();

        std::string vendor = enums.attributes("vendor").value("std").c_str();

        xml_node<char> e = enums.nodes("enum");
        while (e) {
            enum_t t;
            t.name   = e.attributes("name").value("none").c_str();
            t.value  = e.attributes("value").value("none").c_str();
            t.group  = e.attributes("group").value("GL").c_str();
            t.vendor = vendor;

            /*
            if (is_exists(es, t.name)) {
                cout << t.name << " is exists" << endl;
            }
            else {
                es[t.name] = 1;
            }
            */

            /*
            if (t.value.length() > 4 && t.value.find("0x0000") != std::string::npos) {
                t.value.erase(t.value.begin() + 2, t.value.begin() + 6);
            }
            */

            /*
            if (is_exists(removed_enums, t.name)) {
                t.profile = profile_type::compatibility;
                t.version = removed_enums[t.name];
            }
            */

            m_enums[t.name] = t;

            // 分组
            {
                std::vector<std::string> groups;
                split(groups, t.group, ',');
                for (auto& g: groups) {
                    m_enumGroups[g].push_back(t.name);
                }
            }

            e = e.next("enum");
        }

        enums = enums.next("enums");
    }

    // 函数
    xml_node<char> commands = root.nodes("commands");
    while (commands) {
        xml_node<char> command = commands.nodes("command");
        while (command) {
            function_t fn;

            xml_node<char> proto = command.nodes("proto"); // 这里大部分是 void
            xml_node<char> ptype = proto.nodes("ptype");   // 函数返回值
            xml_node<char> name  = proto.nodes("name");

            // cout << proto.value("none") << name.value("none") << endl;

            // 返回值
            if (ptype) {
                fn.result = ptype.value().c_str();
            }
            else {
                fn.result = proto.value().c_str();
            }
            resultTypes.insert(fn.result);

            // 函数名字
            fn.name = name.value("-").c_str();

            /*
            if (is_exists(es, f.name)) {
                cout << f.name << " is exists" << endl;
            }
            else {
                es[f.name] = 1;
            }
            */

            /*
            if (is_exists(removed_functions, f.name)) {
                f.profile = profile_type::compatibility;
                f.version = removed_functions[f.name];
            }
            */

            // 参数
            xml_node<char> param = command.nodes("param");
            while (param) {
                std::string type;
                std::string var;

                // 遍历子节点
                xml_node<char> node = param.nodes();
                while (node) {
                    switch (node.type()) {
                    case xml_node_element: // ptype
                        if (node.name() == "ptype") {
                            type += node.value().c_str();
                        }
                        else if (node.name() == "name") {
                            var = node.value("-").c_str();
                        }
                        break;
                    case xml_node_data: // 前缀和后缀
                        type += node.value().c_str();
                        break;
                    default:
                        break;
                    }

                    node = node.next();
                }

                paramTypes.insert(type);
                fn.params.push_back({ type.c_str(), var.c_str() });

                param = param.next("param");
            }

            // 添加到列表
            m_functions[fn.name] = fn;

            command = command.next("command");
        }
        commands = commands.next("commands");
        break;
    }

    cout << "result types:" << endl;
    for (auto t: resultTypes) {
        cout << "  \"" << t << '\"' << endl;
    }
    cout << endl;

    cout << "param types:" << endl;
    for (auto t: paramTypes) {
        cout << "  \"" << t << '\"' << endl;
    }
    cout << endl;

    processFeature();
    processExtensions();

    // 初始化类型映射
    typeMap.clear();
    for (auto item: EX_LUA_TYPES) {
        typeMap.insert(item);
    }

    return 0;
}

// 处理特性
void OpenGLAPI::processFeature()
{
    xml_node<char> root    = doc.nodes("registry");
    xml_node<char> feature = root.nodes("feature");

    cout << "features:" << endl;
    while (feature) {
        std::string featureName = feature.attributes("name").value("-").c_str();
        feature_t& featureData  = m_features[featureName];
        featureData.name        = featureName;
        featureData.api         = feature.attributes("api").value("-").c_str();
        featureData.version     = (int) (feature.attributes("number").to_float() * 100 + 0.5f);

        cout << "  " << featureName << endl;

        xml_node<char> require = feature.nodes("require");
        while (require) {
            xml_node<char> t = require.nodes("type");
            while (t) {
                std::string name = t.attributes("name").value("-").c_str();
                featureData.types.push_back(name);
                t = t.next("type");
            }

            xml_node<char> e = require.nodes("enum");
            while (e) {
                std::string name = e.attributes("name").value("-").c_str();
                featureData.enums.push_back(name);

                // 处理列表
                auto itr = m_enums.find(name);
                if (itr != m_enums.end()) {
                    itr->second.version = featureName;
                }

                e = e.next("enum");
            }

            xml_node<char> c = require.nodes("command");
            while (c) {
                std::string name = c.attributes("name").value("-").c_str();
                featureData.functions.push_back(name);

                // 处理列表
                auto itr = m_functions.find(name);
                if (itr != m_functions.end()) {
                    itr->second.version = featureName;
                }

                c = c.next("command");
            }

            require = require.next("require");
        }

        // 固管排除列表
        if (featureName == "GL_VERSION_3_2") {
            xml_node<char> remove = feature.nodes("remove");
            m_gl320_removed.name  = "compatibility";
            while (remove) {
                // 版本信息
                // std::string comment = remove.attributes("comment").value("-").c_str();

                // enums
                xml_node<char> e = remove.nodes("enum");
                while (e) {
                    std::string name = e.attributes("name").value("-").c_str();
                    m_gl320_removed.enums.push_back(name);
                    m_removedEnums[name] = featureData.version;

                    // 处理列表
                    auto itr = m_enums.find(name);
                    if (itr != m_enums.end()) {
                        itr->second.profile |= PROFILE_REMOVED;
                    }

                    e = e.next("enum");
                }

                // commands
                xml_node<char> c = remove.nodes("command");
                while (c) {
                    std::string name = c.attributes("name").value("-").c_str();
                    m_gl320_removed.functions.push_back(name);
                    m_removedFunctions[name] = featureData.version;

                    // 处理列表
                    auto itr = m_functions.find(name);
                    if (itr != m_functions.end()) {
                        itr->second.profile |= PROFILE_REMOVED;
                    }

                    c = c.next("command");
                }

                remove = remove.next("remove");
            }
        } // if (featureName == "GL_VERSION_3_2")

        {
            xml_node<char> remove = feature.nodes("remove");
            if (remove) {
                cout << "  " << featureName << ": " << "remove" << endl;
            }
        }

        feature = feature.next("feature");
    }
    cout << endl;
}

// 处理扩展
void OpenGLAPI::processExtensions()
{
    xml_node<char> root       = doc.nodes("registry");
    xml_node<char> extensions = root.nodes("extensions");

    std::set<std::string> venders;

    xml_node<char> extension = extensions.nodes("extension");
    while (extension) {
        std::string extensionName = extension.attributes("name").value("-").c_str();
        feature_t& extensionData  = m_extensions[extensionName];
        extensionData.name        = extensionName;
        std::string supported     = extension.attributes("supported").value().c_str();
        int profile               = parse_supported(supported);

        std::string vendor = extensionName.substr(3, extensionName.find('_', 3) - 3);
        venders.insert(vendor);

        /*
        if (profile & (PROFILE_GLES1 | PROFILE_GLES2 | PROFILE_GLSC2 | PROFILE_DISABLED)) {
        }
        else {
            if (!(profile & PROFILE_CORE)) {
                profile |= PROFILE_COMPATIBILITY;
            }
        }
        */

        xml_node<char> require = extension.nodes("require");
        while (require) {
            xml_node<char> t = require.nodes("type");
            while (t) {
                std::string name = t.attributes("name").value("-").c_str();
                extensionData.types.push_back(name);
                t = t.next("type");
            }

            xml_node<char> e = require.nodes("enum");
            while (e) {
                std::string name = e.attributes("name").value("-").c_str();
                extensionData.enums.push_back(name);

                // 处理列表
                auto itr = m_enums.find(name);
                if (itr != m_enums.end()) {
                    if (itr->second.version.empty())
                        itr->second.version = extensionName;
                    itr->second.profile = profile;
                }

                e = e.next("enum");
            }

            xml_node<char> c = require.nodes("command");
            while (c) {
                std::string name = c.attributes("name").value("-").c_str();
                extensionData.functions.push_back(name);

                // 处理列表
                auto itr = m_functions.find(name);
                if (itr != m_functions.end()) {
                    if (itr->second.version.empty())
                        itr->second.version = extensionName;
                    itr->second.profile = profile;
                }

                c = c.next("command");
            }

            require = require.next("require");
        }

        extension = extension.next("extension");
    }

    cout << "vendors:" << endl;
    for (auto v: venders) {
        cout << "  " << v << endl;
    }
    cout << endl;
}

//------------------------------------------------------------------------------

void display_config()
{
    if (ImGui::Begin(u8"设置")) {
        display_vendors();
        ImGui::Separator();
        display_supperted();
    }
    ImGui::End();
}

// 转反射枚举列表名字
std::string to_enum_group_name(const std::string& name)
{
    std::string str = "OPENGL";
    for (size_t i = 0; i < name.length(); ++i) {
        char ch = name[i];
        char prev = (i == 0) ? 'a' : name[i - 1];
        if (isupper(ch) && islower(prev) ) {
            str.push_back('_');
            str.push_back(ch);
        }
        else {
            str.push_back(toupper(ch));
        }
    }
    return str;
}

void OpenGLAPI::display()
{
    m_id = 0;
    if (ImGui::Begin("OpenGL API")) {
        if (ImGui::Button(u8"导出")) {
        }
        ImGui::SameLine();
        if (ImGui::Button(u8"导出 Lua")) {
            std::ofstream out("lua.h");
            extractLua(out);
        }
        ImGui::SameLine();
        if (ImGui::Button(u8"导出版本")) {
            // std::ofstream out(EX_FEATURES[0] + ".h");
            // extractLua(out, EX_FEATURES[0]);
            for (auto f: EX_FEATURES) {
                auto itr         = m_features.find(f);
                std::string file = itr->second.api + std::to_string(itr->second.version) + ".cpp";
                std::ofstream out(file);
                extractLua(out, m_features[f]);

                // break;
            }
        }

        // 导出特性
        if (ImGui::Button(u8"导出特性")) {
            if (m_currentFeature) {
                extractLua(cout, *m_currentFeature);
            }
        }
        ImGui::SameLine();

        static bool profileCore = true;
        if (ImGui::Button(u8"导出头文件")) {
            if (m_currentFeature) {
                std::ofstream out(m_currentFeature->name + ".h");
                extractHeader(out, *m_currentFeature, profileCore);
            }
        }

        ImGui::SameLine();
        if (ImGui::Button(u8"枚举组")) {
            std::ofstream out("enums.cpp");
            for (auto& itr: m_enumGroups) {
                out << "// " << itr.first << endl;
                out << "static const OPENGL_ENUMERATE " << to_enum_group_name(itr.first) << "[] {" << endl;
                for (auto& e: itr.second) {
                    if (!check_enum_extension(e)) {
                        continue;
                    }

                    out << "    CGL_ENUM_ITEM(" << e << "),";
                    if (m_removedEnums.find(e) != m_removedEnums.end()) {
                        out << " // compatibility";
                    }
                    out << endl;
                }
                out << "    { GL_NONE, nullptr, nullptr, nullptr }," << endl;
                out << "};" << endl
                    << endl;
            }
        }

        ImGui::Checkbox(u8"核心模式", &profileCore);

        // XML 文件
        xml_node<char> root = doc.nodes("registry");
        if (ImGui::Button("All")) {
            m_currentFeature = nullptr;
        }
        ImGui::SameLine();
        if (ImGui::Button(u8"固管")) {
            m_currentFeature = &m_gl320_removed;
        }

        ImGui::Separator();

        if (ImGui::BeginChild(u8"特性列表")) {
            displayFeatures(root);
            displayExtensions(root);
            // display_node(m_node);
        }
        ImGui::EndChild();
    }
    ImGui::End();

    if (ImGui::Begin(u8"内容")) {
        if (m_currentFeature) {
            displayFeatureData(*m_currentFeature);
        }
        else {
            displayAll();
        }
    }
    ImGui::End();

    display_config();

    if (ImGui::Begin(u8"属性")) {
        if (!m_currentFunction.empty()) {
            display_function_property(m_functions[m_currentFunction]);
        }
    }
    ImGui::End();
}

//------------------------------------------------------------------------------
// xml 数据显示
//------------------------------------------------------------------------------

void OpenGLAPI::displayFeature(xml_node<char> feature, bool isExtension)
{
    std::string name      = feature.attributes("name").value("-").c_str();
    std::string supported = feature.attributes("supported").value("-").c_str();

    if (isExtension) {
        // 检查扩展
        if (!check_vendor(name)) {
            return;
        }

        // 检查支持
        int filter  = get_supperted();
        int profile = parse_supported(supported);
        if ((profile & filter) == 0) {
            return;
        }
    }

    std::string api = feature.attributes("api").value("-").c_str();
    std::string num = feature.attributes("number").value("-").c_str();

    std::string title = name + " - " + api + " " + num + "(" + supported + ")";
    if (ImGui::Selectable(title.c_str())) {
        if (isExtension) {
            // extractLua(cout, m_extensions[name]);
            m_currentFeature = &m_extensions[name];
        }
        else {
            // extractLua(cout, m_features[name]);
            m_currentFeature = &m_features[name];
        }
    }

    // require
    xml_node<char> require = feature.nodes("require");
    while (require) {
        xml_node<char> t = require.nodes("type");
        if (t && ImGui::TreeNode(imgui_format("types##%d", ++m_id))) {
            while (t) {
                ImGui::Text("%s", t.attributes("name").value("-").c_str());
                t = t.next("type");
            }
            ImGui::TreePop();
        }

        xml_node<char> e = require.nodes("enum");
        if (e && ImGui::TreeNode(imgui_format("enums##%d", ++m_id))) {
            while (e) {
                ImGui::Text("%s", e.attributes("name").value("-").c_str());
                e = e.next("enum");
            }
            ImGui::TreePop();
        }

        xml_node<char> c = require.nodes("command");
        if (c && ImGui::TreeNode(imgui_format("commands##%d", ++m_id))) {
            while (c) {
                ImGui::Text("%s", c.attributes("name").value("-").c_str());
                c = c.next("command");
            }
            ImGui::TreePop();
        }

        require = require.next("require");
    }

    xml_node<char> remove = feature.nodes("remove");
    if (remove && ImGui::TreeNode(imgui_format("remove##%d", ++m_id))) {
        while (remove) {
            // 版本信息
            ImGui::Text("%s", remove.attributes("comment").value("-").c_str());

            // enums
            xml_node<char> e = remove.nodes("enum");
            while (e) {
                std::string name = e.attributes("name").value("-").c_str();
                ImGui::Text("%s", name.c_str());
                e = e.next("enum");
            }

            // commands
            xml_node<char> c = remove.nodes("command");
            while (c) {
                ImGui::Text("%s", c.attributes("name").value("-").c_str());
                c = c.next("command");
            }

            remove = remove.next("remove");
        }
        ImGui::TreePop();
    }
}

void OpenGLAPI::displayFeatures(xml_node<char> root)
{
    if (ImGui::TreeNode("feature")) {
        xml_node<char> feature = root.nodes("feature");
        while (feature) {
            displayFeature(feature, false);
            feature = feature.next("feature");
        }
        ImGui::TreePop();
    }
}

void OpenGLAPI::displayExtensions(xml_node<char> root)
{
    // 扩展
    if (ImGui::TreeNode("extensions")) {
        xml_node<char> extensions = root.nodes("extensions");
        xml_node<char> extension  = extensions.nodes("extension");
        while (extension) {
            // std::string name = extension.attributes("name").value("-").c_str();
            // ImGui::Text("%s", name.c_str());
            displayFeature(extension, true);

            extension = extension.next("extension");
        }
        ImGui::TreePop();
    }
}

//------------------------------------------------------------------------------
// 数据显示
//------------------------------------------------------------------------------

// 显示所有枚举和函数
void OpenGLAPI::displayAll()
{
    if (ImGui::BeginTabBar("##tablebar.all")) {
        // 枚举
        if (ImGui::BeginTabItem(u8"枚举##tabitem.all")) {
            if (ImGui::BeginChild("##child.all.enums")) {
                if (ImGui::BeginTable("##table.all.enums", 5, TABLE_FLAGS_SCROLL)) {
                    format_header(u8"名字", u8"版本", u8"profile", u8"组", u8"发行商");
                    for (auto itr: m_enums) {
                        const enum_t& e = itr.second;

                        if (!check_enum_extension(e.name)) { // 过滤
                            continue;
                        }

                        std::string profile = e.profile & PROFILE_REMOVED ? "compatibility" : "";

                        format_row_selectable<0>(e.name, e.version, profile, e.group, e.vendor);

                        /*
                        if (e.profile == profile_type::compatibility) {
                            ImGui::TextColored(ImColors::gray, "%s = %s", e.name.c_str(), e.value.c_str(), e.version);
                        }
                        else {
                            ImGui::Text("%s = %s", e.name.c_str(), e.value.c_str());
                        }
                        */
                    }
                    ImGui::EndTable();
                }
            }
            ImGui::EndChild();
            ImGui::EndTabItem();
        }

        // 枚举组
        if (ImGui::BeginTabItem(u8"枚举组##tabitem.all")) {
            if (ImGui::BeginChild("##child.all.enum_group")) {
            }
            ImGui::EndChild();
            ImGui::EndTabItem();
        }

        // 函数
        if (ImGui::BeginTabItem(u8"函数##tabitem.all")) {
            static char filter[256] = { 0 };
            ImGui::InputText("filter", filter, sizeof(filter));
            size_t size = strlen(filter);

            if (ImGui::BeginChild("##child.all.functions")) {
                if (size) {
                    for (auto itr: m_functions) {
                        if (itr.second.name.find(filter) != std::string::npos) {
                            if (display_function(itr.second)) {
                                extractFunction(cout, itr.second);
                                m_currentFunction = itr.second.name;
                            }
                        }
                    }
                }
                else {
                    for (auto itr: m_functions) {
                        if (display_function(itr.second)) {
                            extractFunction(cout, itr.second);
                            m_currentFunction = itr.second.name;
                        }
                    }
                }
            }
            ImGui::EndChild();
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
}

void OpenGLAPI::displayFeatureData(const feature_t& feature)
{
    // static int id = 0;
    if (ImGui::BeginTabBar("##tablebar.feature")) {
        if (ImGui::BeginTabItem(u8"枚举##tabitem.feature")) {
            if (ImGui::BeginTable("##table.feature.enums", 5, TABLE_FLAGS_SCROLL)) {
                format_header(u8"名字", u8"版本", u8"profile", u8"组", u8"发行商");
                for (auto name: feature.enums) {
                    const enum_t& e = m_enums[name];

                    if (!check_enum_extension(e.name)) { // 过滤
                        continue;
                    }

                    std::string profile = e.profile & PROFILE_REMOVED ? "compatibility" : "";

                    format_row(e.name, e.version, profile, e.group, e.vendor);

                    /*
                    if (e.profile == profile_type::compatibility) {
                        ImGui::TextColored(ImColors::gray, "%s = %s", e.name.c_str(), e.value.c_str(), e.version);
                    }
                    else {
                        ImGui::Text("%s = %s", e.name.c_str(), e.value.c_str());
                    }
                    */
                }
                ImGui::EndTable();
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem(u8"函数##tabitem.feature.functions")) {
            static char filter[256] = { 0 };
            ImGui::InputText("filter", filter, sizeof(filter));
            size_t size = strlen(filter);

            if (size) {
                for (auto name: feature.functions) {
                    if (name.find(filter) != std::string::npos) {
                        auto itr = m_functions.find(name);
                        if (display_function(itr->second)) {
                            extractFunction(cout, itr->second);
                            m_currentFunction = name;
                        }
                    }
                }
            }
            else {
                for (auto name: feature.functions) {
                    auto itr = m_functions.find(name);
                    if (display_function(itr->second)) {
                        extractFunction(cout, itr->second);
                        m_currentFunction = name;
                    }
                }
            }
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
}

//------------------------------------------------------------------------------
// 导出
//------------------------------------------------------------------------------

// 输出函数
void OpenGLAPI::extractFunction(std::ostream& out, const function_t& fn)
{
    out << "static int " << prefix(fn.name) << "(lua_State* L)" << endl;
    out << "{" << endl;

    // 读取参数
    int id = 1;
    for (auto p: fn.params) {
        out << "    " << p.type << " " << p.var << " = (" << p.type << ")";

        auto itr = typeMap.find(p.type);
        if (itr != typeMap.end()) {
            switch (itr->second) {
            case LUA_INT:
                out << " luaL_checkinteger(L, " << id << ");" << endl;
                break;
            case LUA_NUMBER:
                out << " luaL_checknumber(L, " << id << ");" << endl;
                break;
            case LUA_PTR:
                out << " lua_pushlightuserdata(L, " << id << ");" << endl; // lua_pushlightuserdata(L, ptr)
                break;
            default:
                break;
            }
        }
        else {
            out << " todo... ;" << endl;
        }
        ++id;
    }

    // 调用 OpenGL 函数
    out << "    ";

    // 返回值
    int n = 0;
    if (fn.result != "void ") {
        out << fn.result << " result = ";
        n = 1;
    }

    // 函数体
    out << fn.name << "(";
    for (size_t i = 0; i < fn.params.size(); ++i) {
        out << fn.params[i].var;
        if (fn.params.size() > 1 && i != fn.params.size() - 1) { // 逗号
            out << ", ";
        }
    }
    out << ");" << endl;

    // 把返回值压入堆栈，默认直接使用 integer
    // GLubyte 解析错误，glGetString()
    // GLboolean: lua_pushboolean(L, result);
    if (fn.result != "void ") {
        out << "    lua_pushinteger(L, (LUA_INTEGER) result);" << endl;
    }

    // end function
    out << "    return " << n << ";" << endl;
    out << "}" << endl;
    out << endl;

    if (fn.result != "void ") {
        // cout << "\"" << fn.result << "\"" << endl;
    }
}

// 输出所有枚举和函数
void OpenGLAPI::extractLua(std::ostream& out)
{
    // 输出所有 enums
    out << "static VAR vars[] = {" << endl;
    for (auto name: EX_FEATURES) {
        auto& feature = m_features[name];

        out << "// " << feature.api << " " << feature.version << endl;

        for (auto e: feature.enums) {
            auto itr = m_enums.find(e);
            out << "    DEF_VAR(" << itr->second.name << ", " << itr->second.value << ")," << endl;
        }

        out << endl;
    }
    out << "};" << endl;
    out << endl;

    // 输出所有 函数
    for (auto name: EX_FEATURES) {
        auto& feature = m_features[name];

        for (auto name: feature.functions) {
            auto itr = m_functions.find(name);
            if (itr != m_functions.end()) {
                extractFunction(out, itr->second);
            }
        }
    }
    out << endl;

    // 输出函数列表
    out << "static luaL_Reg funcs[] = {" << endl;
    for (auto name: EX_FEATURES) {
        auto& feature = m_features[name];

        for (auto name: feature.functions) {
            auto itr = m_functions.find(name);
            auto& f  = itr->second;

            // out << "    { " << f.name << ", " << prefix(f.name) << " }," << endl;
            out << "    DEF_FN(" << f.name << ")," << endl;
        }
    }
    out << "};" << endl;
    out << endl;
}

// 输出一个扩展的枚举和函数
void OpenGLAPI::extractLua(std::ostream& out, const feature_t& feature)
{
    std::string baseName = feature.api + std::to_string(feature.version);

    // 预定义
    out << "#include \"lua_gl.h\"" << endl;
    out << endl;
    out << "struct VAR { const char* name; LUA_INTEGER value; };" << endl;
    out << "#define DEF_VAR(name, value) { #name, value }" << endl;
    out << "#define DEF_FN(f) { #f, __lua_##f }" << endl;
    out << endl;

    // 输出所有 enums
    out << "static VAR " << baseName << "_vars[] = {" << endl;
    // out << "// " << feature.api << " " << feature.version << endl;
    for (auto e: feature.enums) {
        auto itr = m_enums.find(e);
        out << "    DEF_VAR(" << itr->second.name << ", " << itr->second.value << ")," << endl;
    }
    out << endl;
    out << "};" << endl;
    out << endl;

    // 输出所有 函数
    for (auto name: feature.functions) {
        auto itr = m_functions.find(name);
        if (itr != m_functions.end()) {
            extractFunction(out, itr->second);
        }
    }
    out << endl;

    // 输出函数列表
    out << "static luaL_Reg " << baseName << "_fn[] = {" << endl;
    for (auto name: feature.functions) {
        auto itr = m_functions.find(name);
        auto& f  = itr->second;

        // out << "    { " << fn.name << ", " << prefix(fn.name) << " }," << endl;
        out << "    DEF_FN(" << f.name << ")," << endl;
    }
    out << "};" << endl;
    out << endl;

    // 注册
    out << "void install_" << baseName << "(lua_State* L)" << endl;
    out << "{" << endl;
    out << "    // 注册函数" << endl;
    out << "    for (auto fn: " << baseName << "_fn) {" << endl;
    out << "        if (fn.name && fn.func) {" << endl;
    out << "            lua_register(L, fn.name, fn.func);" << endl;
    out << "        }" << endl;
    out << "    }" << endl;
    out << endl;
    out << "    // lua.ver >= 502" << endl;
    out << "    // lua_newtable(L); luaL_setfuncs(L, funcs, 0);" << endl;
    out << endl;
    out << "    // 注册常量" << endl;
    out << "    for (auto var : " << baseName << "_vars) {" << endl;
    out << "        lua_pushnumber(L, var.value);" << endl;
    out << "        lua_setglobal(L, var.name);" << endl;
    out << "    }" << endl;
    out << "}" << endl;
    // LUA_LOG("install OpenGL ok.\n");
}

// 输出兼容函数
void OpenGLAPI::extractCompatibility(std::ostream& out)
{
}

// 输出头文件
void OpenGLAPI::extractHeader(std::ostream& out, const feature_t& feature, bool core)
{
    out << "#ifndef GL_LUA_INCLUDE" << endl;
    out << "#include <GL/glew.h>" << endl;
    out << "extern \"C\"" << endl;
    out << "{" << endl;
    out << "#include <lua/lua.h>" << endl;
    out << "#include <lua/lualib.h>" << endl;
    out << "#include <lua/lauxlib.h>" << endl;
    out << "}" << endl;
    out << "#endif" << endl;

    out << "#ifdef GL_LUA_VAR" << endl;
    // 枚举
    {
        for (auto e: feature.enums) {
            auto itr = m_enums.find(e);
            if (itr == m_enums.end()) {
                continue;
            }

            // 判断是否移除
            if (core && itr->second.is_removed()) {
                continue;
            }

            out << "    DEF_VAR(" << itr->second.name << ", " << itr->second.value << ")," << endl;
        }
    }
    out << "#elif defined(GL_LUA_FN)" << endl;
    // 函数
    {
        for (auto name: feature.functions) {
            auto itr = m_functions.find(name);
            if (itr == m_functions.end()) {
                continue;
            }

            // 判断是否移除
            if (core && itr->second.is_removed()) {
                continue;
            }

            extractFunction(out, itr->second);
        }
    }
    out << "#elif defined(GL_LUA_FN_LIST)" << endl;
    // 函数列表
    {
        for (auto name: feature.functions) {
            auto itr = m_functions.find(name);
            if (itr == m_functions.end()) {
                continue;
            }

            // 判断是否移除
            if (core && itr->second.is_removed()) {
                continue;
            }

            out << "    DEF_FN(" << itr->second.name << ")," << endl;
        }
    }
    out << "#endif" << endl;
}

//------------------------------------------------------------------------------
