// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "ImageComparisonShaderProgram.h"
#include "VoidCore/VoidTools.h"
#include "VoidCore/Processors/ColorProcessor.h"

VOID_NAMESPACE_OPEN

namespace {

inline constexpr std::string_view s_VertexShaderSrc = R"(
#version 410 core
layout (location = 0) in vec2 position;
layout (location = 1) in vec2 v_TexCoord;

// uniform mat4 u_projection_a;
out vec2 TexCoord;

void main() {
    // gl_Position = u_projection_a * vec4(position, 0.0, 1.0);

    gl_Position = vec4(position, 0.0, 1.0);
    TexCoord = v_TexCoord;
}
)";

std::string FragmentShader(const std::string& ocioShader)
{
    std::string fragmentShaderSrc = R"(
#version 410 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D uTexture;
uniform sampler2D uTextureB;

// Viewer Proprties
uniform float exposure;
uniform float gamma;
uniform float gain;

// Channels to display
uniform int channelMode;

// Comparison
uniform int u_comparison_mode;
uniform int u_blend_mode;

// Swipe
uniform float u_swipe_x;
uniform float u_peel_factor;

uniform mat4 u_inverse_projection_a;
uniform mat4 u_inverse_projection_b;

// float normalized_swipex(float x, mat4 inverse_projection)
// {
//     float ndx = x * 2.0 - 1.0;
//     vec4 local_pos = inverse_projection * vec4(ndx, 0.0, 0.0, 1.0);
//     return (local_pos.x / local_pos.w + 1.0) * 0.5;
// }

vec2 calculate_uv_coord(vec2 tex_coord, mat4 inverse_projection)
{
    // We'd want our tex coord to be in device coords
    vec2 ndc = tex_coord * 2.0 - 1.0;
    vec4 local_pos = inverse_projection * vec4(ndc, 0.0, 1.0);
    return (local_pos.xy / local_pos.w + 1.0) * 0.5;
}

vec4 sample_texture(vec2 tex_coord, mat4 inverse_projection, sampler2D tex_sampler)
{
    vec2 uv = calculate_uv_coord(tex_coord, inverse_projection);
    if (all(greaterThanEqual(uv, vec2(0.0))) && all(lessThanEqual(uv, vec2(1.0))))
    {
        return texture(tex_sampler, uv);
    }
    
    return vec4(0.0);
}

vec4 invert_add(vec4 color_a, vec4 color_b)
{
    // In case we don't have any alpha on the color -- it's going to be the default outcolor that we have
    float alpha = max(color_a.a, color_b.a);
    return vec4(clamp((1 - color_a.rgb) + color_b.rgb, 0.0, 1.0), alpha);
}

// OCIO SHADER PLACEHOLDER //

void main() {
    // Out Color -- default
    vec4 color = vec4(0.f);

    // Clamped swipe to Texture Coordinates
    float swipe = clamp(u_swipe_x, 0.0, 1.0);

    if (u_comparison_mode > 2)
    {
        if (u_comparison_mode == 3)
        {
            // Outcolor uses both textures (Left side is Texture A | Right Side is Texture B)
            // Split by half (0.5)
            if (TexCoord.x < 0.5)
            {
                // Multiply the x of the TexCoord by 2 to cover off the entire screen worth of pixels (fragments)
                // [0.0, 0.5] when multiplied gives [0.0 - 1.0]
                vec2 texCoordA = vec2(TexCoord.x * 2.0, TexCoord.y);
                color = sample_texture(texCoordA, u_inverse_projection_a, uTexture);
            }
            else if (TexCoord.x >= 0.5)
            {
                // Multiply the x of the TexCoord by 2 to cover off the entire screen worth of pixels (fragments)
                // [0.5, 1.0] when multiplied gives [0.0 - 1.0] effectively covering entire device coordinates
                vec2 texCoordB = vec2((TexCoord.x - 0.5) * 2.0, TexCoord.y);
                color = sample_texture(texCoordB, u_inverse_projection_b, uTextureB);
            }
        }
        else
        {
            // Outcolor uses both textures (Top is Texture A | Bottom is Texture B)
            // Split Height by half (0.5)
            if (TexCoord.y < 0.5)
            {
                // The Top Half of the screen
                // When Multiplied gives the y range as [0.0 - 1.0]
                vec2 texCoordA = vec2(TexCoord.x, TexCoord.y * 2.0);
                color = sample_texture(texCoordA, u_inverse_projection_a, uTexture);
            }
            else if (TexCoord.y >= 0.5)
            {   
                // The Bottom Half of the screen
                // When Multiplied gives the y range as [0.0 - 1.0]
                vec2 texCoordB = vec2(TexCoord.x, (TexCoord.y - 0.5) * 2.0);
                color = sample_texture(texCoordB, u_inverse_projection_b, uTextureB);
            }
        }
    }
    else
    {
        vec4 colorA = sample_texture(TexCoord, u_inverse_projection_a, uTexture);
        vec4 colorB = sample_texture(TexCoord, u_inverse_projection_b, uTextureB);
    
        if (u_comparison_mode == 0)
        {
            color = colorA;
        }
    
        else if (u_comparison_mode == 1)
        {
            // Outcolor considers blend mode
            // Two Blend Modes work with Wipe
            switch (u_blend_mode)
            {
                case 0: // A Under B
                    if (TexCoord.x < swipe)
                        color = colorB;
                    else
                        color = colorA;
        
                    break;
                case 1: // A Over B
                default:
                    if (TexCoord.x < swipe)
                        color = colorA;
                    else
                        color = colorB;
            }
        }
        else if (u_comparison_mode == 2)
        {
            // Outcolor based on blend mode
            switch (u_blend_mode)
            {
                case 0: // A Under B
                    color = colorB;
                    break;
                case 1: // A Over B
                    color = colorA;
                    break;
                case 2: // Onion Peel
                    color = mix(colorA, colorB, u_peel_factor * colorB.a);
                    break;
                case 3: // Minus
                    color = vec4(max(colorA.rgb - colorB.rgb, 0.0), 1.0);
                    break;
                case 4: // Difference
                    color = vec4(abs(colorA.rgb - colorB.rgb), 1.0);
                    break;
                case 5: // Invert & Add
                    // color = vec4(clamp((1 - colorA.rgb) + colorB.rgb, 0.0, 1.0), 1.0);
                    color = invert_add(colorA, colorB);
                    break;
                default:
                    color = colorA; 
            }
        }
    }

    // Once the pixel is converted to linear color space
    // Add the viewer transform to that linear pixel
    vec4 transformed = OCIOViewerTransform(color);

    // Apply linear gain multiplier
    transformed.rgb *= gain;

    // Apply exposure adjustment
    // +1 Exposure doubles the light and -1 Exposure halves the light
    // To mimic that behaviour the rgb is multiplied by 2^exposure
    transformed.rgb *= pow(2.f, exposure);

    // Apply gamma correction
    transformed.rgb = pow(transformed.rgb, vec3(1.0 / gamma));

    // Render a channel based on the color
    // 0 = R; 1 = G; 2 = B; 3 = A; 4 = RGB; 5 = RGBA (All)
    switch (channelMode)
    {
        case 0: // Red Channels only 
            FragColor = vec4(transformed.r, transformed.r, transformed.r, 1.f);
            break;
        case 1: // Green Channels only
            FragColor = vec4(transformed.g, transformed.g, transformed.g, 1.f);
            break;
        case 2: // Blue Channels only
            FragColor = vec4(transformed.b, transformed.b, transformed.b, 1.f);
            break;
        case 3: // Only Alpha
            FragColor = vec4(transformed.a, transformed.a, transformed.a, 1.f);
            break;
        case 4: // RGB without alpha
            FragColor = vec4(transformed.rgb, 1.f);
            break;
        case 5:
        default: // Show all channels -- default
            FragColor = transformed;
    }
}
    )";

    Tools::find_replace(fragmentShaderSrc, "// OCIO SHADER PLACEHOLDER //", ocioShader);
    return fragmentShaderSrc;
}

} // namespace

bool ImageComparisonShaderProgram::Setup()
{
    const std::string fragment = FragmentShader(ColorProcessor::Instance().Shader("OCIOViewerTransform"));
    return Compile(s_VertexShaderSrc, fragment);
}

VOID_NAMESPACE_CLOSE
