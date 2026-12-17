// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "StrokeShaderProgram.h"

VOID_NAMESPACE_OPEN

namespace {

inline constexpr std::string_view s_VertexShaderSrc = R"(
#version 410 core
layout (location = 0) in vec2 position;
layout (location = 1) in vec2 normal;

uniform mat4 uMVP;
uniform float uThickness;

void main() {
    // Offset by half of thickness
    // vec2 offset = normal * uThickness * 0.5;

    // gl_Position = uMVP * vec4(position + offset, 0.0, 1.0);
    gl_Position = uMVP * vec4(position, 0.0, 1.0);
}
)";

inline constexpr std::string_view s_FragmentShaderSrc = R"(
#version 410 core
out vec4 FragColor;

uniform vec3 uColor;
uniform float uOpacity;

void main() {
    FragColor = vec4(uColor, uOpacity);
}
)";

} // namespace 

bool StrokeShaderProgram::Setup()
{
    return Compile(s_VertexShaderSrc, s_FragmentShaderSrc);
}

VOID_NAMESPACE_CLOSE
