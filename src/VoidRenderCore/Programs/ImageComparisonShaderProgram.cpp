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

uniform mat4 u_projection_a;
out vec2 TexCoord;

void main() {
    gl_Position = u_projection_a * vec4(position, 0.0, 1.0);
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
uniform int comparisonMode;
uniform int blendMode;

// Swipe
uniform float swipeX;
uniform float peelFactor;

uniform int u_tex_mode;

// OCIO SHADER PLACEHOLDER //

void main() {
    // Out Color
    vec4 color = vec4(0.f);

    // Clamped swipe to Texture Coordinates
    // float swipe = clamp(swipeX, 0.0, 1.0);
    float swipe = swipeX;

    vec4 colorA = vec4(0.0);
    vec4 colorB = vec4(0.0);

    if (u_tex_mode == 0)
        colorA = texture(uTexture, TexCoord);
    else
        colorB = texture(uTextureB, TexCoord);

    if (comparisonMode == 0)
    {
        color = colorA;
    }

    else if (comparisonMode == 1)
    {
        // Outcolor considers blend mode
        // Two Blend Modes work with Wipe
        switch (blendMode)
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
    else if (comparisonMode == 2)
    {
        // Outcolor based on blend mode
        switch (blendMode)
        {
            case 0: // A Under B
                color = colorB;
                break;
            case 1: // A Over B
                color = colorA;
                break;
            case 2: // Onion Peel
                color = mix(colorA, colorB, peelFactor * colorB.a);
                break;
            case 3: // Minus
                color = vec4(max(colorA.rgb - colorB.rgb, 0.0), 1.0);
                break;
            case 4: // Difference
                color = vec4(abs(colorA.rgb - colorB.rgb), 1.0);
                break;
            case 5: // Invert & Add
                color = vec4(clamp((1 - colorA.rgb) + colorB.rgb, 0.0, 1.0), 1.0);
                break;
            default:
                color = colorA; 
        }
    }
    else if (comparisonMode == 3)
    {
        // Outcolor uses both textures (Left side is Texture A | Right Side is Texture B)
        // Split by half (0.5)
        if (TexCoord.x < 0.5 && u_tex_mode == 0)
        {
            // Multiply the x of the TexCoord by 2 to cover off the entire screen worth of pixels (fragments)
            // [0.0, 0.5] when multiplied gives [0.0 - 1.0]
            vec2 texCoordA = vec2(TexCoord.x * 2.0, TexCoord.y);
            color = texture(uTexture, texCoordA);
        }
        else if (TexCoord.x >= 0.5 && u_tex_mode == 1)
        {
            // Multiply the x of the TexCoord by 2 to cover off the entire screen worth of pixels (fragments)
            // [0.5, 1.0] when multiplied gives [0.0 - 1.0] effectively covering entire device coordinates
            vec2 texCoordB = vec2((TexCoord.x - 0.5) * 2.0, TexCoord.y);
            color = texture(uTextureB, texCoordB);
        }
    }
    else
    {
        // Outcolor uses both textures (Top is Texture A | Bottom is Texture B)
        // Split Height by half (0.5)
        if (TexCoord.y < 0.5 && u_tex_mode == 0)
        {
            // The Top Half of the screen
            // When Multiplied gives the y range as [0.0 - 1.0]
            vec2 texCoordA = vec2(TexCoord.x, TexCoord.y * 2.0);
            color = texture(uTexture, texCoordA);
        }
        else if (TexCoord.y >= 0.5 && u_tex_mode == 1)
        {   
            // The Bottom Half of the screen
            // When Multiplied gives the y range as [0.0 - 1.0]
            vec2 texCoordB = vec2(TexCoord.x, (TexCoord.y - 0.5) * 2.0);
            color = texture(uTextureB, texCoordB);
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
