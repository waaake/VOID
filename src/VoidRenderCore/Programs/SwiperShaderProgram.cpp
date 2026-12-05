// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "SwiperShaderProgram.h"

VOID_NAMESPACE_OPEN

namespace {

inline constexpr std::string_view s_VertexShaderSrc = R"(
#version 410 core
layout (location = 0) in vec3 position;

uniform mat4 uMVP;

void main() {
    gl_Position = uMVP * vec4(position, 1.0);
}
)";

inline constexpr std::string_view s_FragmentShaderSrc = R"(
#version 410 core
out vec4 FragColor;

uniform vec3 uColor;

void main() {
    FragColor = vec4(uColor, 1.0);
}
)";

} // namespace

bool SwiperShaderProgram::Setup()
{
    return Compile(s_VertexShaderSrc, s_FragmentShaderSrc);
}

VOID_NAMESPACE_CLOSE
