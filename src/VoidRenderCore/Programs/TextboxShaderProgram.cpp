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

uniform vec2 uMin;
uniform vec2 uMax;

void main() {
    float thickness = 0.004;
    float dashsize  = 0.018;

    bool border = ( FragPos.x <= uMin.x + thickness ||
                    FragPos.x >= uMax.x - thickness ||
                    FragPos.y <= uMin.y + thickness ||
                    FragPos.y >= uMax.y - thickness );

    if (!border)
        discard;

    float width = uMax.x - uMin.x;
    float height = uMax.y - uMin.y;

    float x = FragPos.x - uMin.x;
    float y = FragPos.y - uMin.y;

    // position along the perimeter of the rect border
    float position = 0.0;

    if (FragPos.y <= uMin.y + thickness)
        position = x;
    else if (FragPos.x >= uMax.x - thickness)
        position = width + y;
    else if (FragPos.y >= uMax.y - thickness)
        position = width + height + (width - x);
    else
        position = 2.0 * width + height + (height - y);

    float pattern = mod(floor(position / dashsize), 2.0);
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
