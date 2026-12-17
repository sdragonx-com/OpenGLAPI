#ifndef GLEWPASER_H
#define GLEWPASER_H

#include "pch.h"
#include "glapi.h"
#include <unordered_map>

class GLEWPaser
{
public:
    GLEWPaser();

    int load(const std::string& filename);

    void display();

private:
    std::map<std::string, enum_t> m_enums;         // 所有枚举
    std::map<std::string, function_t> m_functions; // 所有函数

    std::unordered_map<std::string, feature_t> m_data;
    std::vector<feature_t*> m_features;
};

#endif // GLEWPASER_H
