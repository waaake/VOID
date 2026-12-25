// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "ViewerGuideShaderProgram.h"

VOID_NAMESPACE_OPEN

namespace {

inline constexpr std::string_view s_VertexShaderSrc = R"(
#version 410 core
layout (location = 0) in vec2 position;

out vec2 v_uv;

void main() {
    v_uv = position * 0.5;
    gl_Position = vec4(position, 0.0, 1.0);
}
)";

inline constexpr std::string_view s_FragmentShaderSrc = R"(
#version 410 core
in vec2 v_uv;
out vec4 FragColor;

uniform vec4 u_color1;
uniform vec4 u_color2;
uniform vec4 u_color3;
uniform vec2 u_resolution;

uniform float u_aspect_ratio;
uniform float u_opacity;

uniform float u_action_safe;
uniform float u_title_safe;

uniform bool u_show_action_safe;
uniform bool u_show_title_safe;

const float line_width = 1.f;

bool on_boundary(vec2 p, float hx, float hy, float line_x, float line_y)
{
    float edge_x = abs(abs(p.x) - hx);
    float edge_y = abs(abs(p.y) - hy);

    return (edge_x < line_x && abs(p.y) <= hy) || (edge_y < line_y && abs(p.x) <= hx);
}

void main() {
    vec2 p = v_uv;

    float screen_aspect = u_resolution.x / u_resolution.y;
    float half_width = 0.5;
    float half_height = 0.5;

    if (screen_aspect > u_aspect_ratio)
    {
        half_width = 0.5 * u_aspect_ratio / screen_aspect;
    }
    else
    {
        half_height = 0.5 * screen_aspect / u_aspect_ratio;
    }

    // check if we're inside the viewing region
    bool inside_frame = abs(p.x) <= half_width && abs(p.y) <= half_height;

    float alpha = inside_frame ? 0.0 : u_opacity;
    vec3 color = vec3(0.0);

    float line_x = line_width / u_resolution.x;
    float line_y = line_width / u_resolution.y;

    if (on_boundary(p, half_width, half_height, line_x, line_y))
    {
        color = u_color1.rgb;
        alpha = u_color1.a;
    }

    // Action Safe
    if (u_show_action_safe)
    {
        float ax = half_width * u_action_safe;
        float ay = half_height * u_action_safe;

        if (on_boundary(p, ax, ay, line_x, line_y))
        {
            color = u_color2.rgb;
            alpha = u_color2.a;
        }
    }

    // Title Safe
    if (u_show_title_safe)
    {
        float tx = half_width * u_title_safe;
        float ty = half_height * u_title_safe;

        if (on_boundary(p, tx, ty, line_x, line_y))
        {
            color = u_color3.rgb;
            alpha = u_color3.a;
        }
    }

    FragColor = vec4(color, alpha);
}
)";

} // namespace

bool ViewerGuideShaderProgram::Setup()
{
    return Compile(s_VertexShaderSrc, s_FragmentShaderSrc);
}

VOID_NAMESPACE_CLOSE
