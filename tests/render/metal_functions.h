#pragma once
// Functions of a generated Metal text as GLSL, to run them alone: the GLSL text has small functions inside their callers.
#include <stdexcept>
#include <string>

inline std::string metalFunction(const std::string& metal, const std::string& head) {
    const auto at = metal.find(head + "(");
    if (at == std::string::npos) throw std::runtime_error("no function " + head);
    std::string text = metal.substr(at, metal.find("\n}", at) + 3 - at);
    for (const char* size : {"2", "3", "4"})
        for (auto i = text.find(std::string("float") + size); i != std::string::npos; i = text.find(std::string("float") + size))
            text.replace(i, 6, std::string("vec") + size);
    return text;
}
