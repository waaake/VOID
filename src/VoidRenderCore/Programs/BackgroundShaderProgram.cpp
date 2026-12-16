// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "BackgroundShaderProgram.h"

VOID_NAMESPACE_OPEN

namespace {

inline constexpr std::string_view s_VertexShaderSrc = R"(
#version 410 core

layout (location = 0) in vec2 position;

void main()
{
    gl_Position = vec4(position, 0.0, 1.0);
}
)";

inline constexpr std::string_view s_FragmentShaderSrc = R"(
#version 410 core

out vec4 FragColor;

uniform int u_bg_type;

uniform vec3 u_bg_color1;
uniform vec3 u_bg_color2;

uniform float u_checker_size;

void main()
{
    if (u_bg_type == 0)
    {
        FragColor = vec4(u_bg_color1, 1.0);
    }
    else
    {
        vec2 cell = floor(gl_FragCoord.xy / u_checker_size);
        float pattern = mod(cell.x + cell.y, 2.0);

        FragColor = mix(vec4(u_bg_color1, 1.0), vec4(u_bg_color2, 1.0), pattern);
    }
}
)";

} // namespace

bool BackgroundShaderProgram::Setup()
{
    return Compile(s_VertexShaderSrc, s_FragmentShaderSrc);
}

VOID_NAMESPACE_CLOSE
