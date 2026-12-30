// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "TextboxShaderProgram.h"

VOID_NAMESPACE_OPEN

namespace {

inline constexpr std::string_view s_VertexShaderSrc = R"(
#version 410 core
layout (location = 0) in vec2 position;

out vec2 FragPos;

uniform mat4 uMVP;

void main() {
    FragPos = position;
    gl_Position = uMVP * vec4(position, 0.0, 1.0);
}
)";

inline constexpr std::string_view s_FragmentShaderSrc = R"(
#version 410 core
in vec2 FragPos;
out vec4 FragColor;

uniform vec2 u_resolution;
uniform vec2 u_min;
uniform vec2 u_max;

void main()
{
    const float thickness = 4.0;
    const float dashsize = 14.0;

    vec2 line = thickness / u_resolution;

    float width  = u_max.x - u_min.x;
    float height = u_max.y - u_min.y;

    bool border =
        FragPos.x <= u_min.x + line.x ||
        FragPos.x >= u_max.x - line.x ||
        FragPos.y <= u_min.y + line.y ||
        FragPos.y >= u_max.y - line.y;

    if (!border)
        discard;

    float x = FragPos.x - u_min.x;
    float y = FragPos.y - u_min.y;

    float position;

    if (FragPos.y <= u_min.y + line.y)
        position = x;
    else if (FragPos.x >= u_max.x - line.x)
        position = width + y;
    else if (FragPos.y >= u_max.y - line.y)
        position = width + height + (width - x);
    else
        position = 2.0 * width + height + (height - y);

    float pattern = mod(floor((position * u_resolution.x) / dashsize), 2.0);
    vec3 color = pattern < 1.0 ? vec3(1.0) : vec3(0.0);

    FragColor = vec4(color, 0.5);
}
)";

} // namespace

bool TextBoxShaderProgram::Setup()
{
    return Compile(s_VertexShaderSrc, s_FragmentShaderSrc);
}

VOID_NAMESPACE_CLOSE
