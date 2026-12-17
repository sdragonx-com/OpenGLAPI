#ifndef UTILS_H
#define UTILS_H

#include "glapi.h"

void display_vendors();                     // 显示开发商列表
bool check_vendor(const std::string& name); // 检查开发商

// 检查枚举扩展开发商
bool check_enum_extension(const std::string& name);

// 检查函数扩展开发商
bool check_function_extension(const std::string& name);

void display_supperted();
int get_supperted();
int parse_supported(const std::string& supported);

// 显示函数
bool display_function(const function_t& fn);

// 显示函数属性
void display_function_property(const function_t& fn);

#endif // UTILS_H
