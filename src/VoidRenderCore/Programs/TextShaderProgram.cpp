// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "TextShaderProgram.h"
#include "VoidCore/Logging.h"

VOID_NAMESPACE_OPEN

namespace {

inline constexpr std::string_view s_VertexShaderSrc = R"(
#version 410 core
layout (location = 0) in vec2 position;
layout (location = 1) in vec2 vTexCoord;
out vec2 TexCoord;

uniform mat4 uMVP;
uniform float uThickness;

void main() {
    gl_Position = uMVP * vec4(position, 0.0, 1.0);
    TexCoord = vTexCoord;
}
)";

inline constexpr std::string_view s_FragmentShaderSrc = R"(
#version 410 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D uText;
uniform vec3 uColor;

void main() {
    // Alpha is used for blending to create smooth edges
    // Samples red channel of the glyph texture
    float alpha = texture(uText, TexCoord).r;

    FragColor = vec4(uColor, alpha);
}
)";

} // namespace

bool TextShaderProgram::Setup()
{
    return Compile(s_VertexShaderSrc, s_FragmentShaderSrc);
}

VOID_NAMESPACE_CLOSE
