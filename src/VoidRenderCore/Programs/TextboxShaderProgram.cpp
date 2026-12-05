// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "TextboxShaderProgram.h"
#include "VoidCore/Logging.h"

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
uniform vec3 uColor;
uniform float uThickness;

void main() {
    bool border = (FragPos.x <= uMin.x + uThickness || FragPos.x >= uMax.x - uThickness ||
                   FragPos.y <= uMin.y + uThickness || FragPos.y >= uMax.y - uThickness);

    if (border)
        FragColor = vec4(uColor, 1.f);
    else
        discard;
}
)";

} // namespace

bool TextBoxShaderProgram::Setup()
{
    return Compile(s_VertexShaderSrc, s_FragmentShaderSrc);
}

VOID_NAMESPACE_CLOSE
