// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_BASIC_SHADER_PROGRAM_H
#define _VOID_BASIC_SHADER_PROGRAM_H

/* GLEW */
#include <GL/glew.h>

/* STD */
#include <string_view>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

namespace Uniforms {

inline constexpr const char* u_mvp              = "uMVP";
inline constexpr const char* u_color            = "uColor";
inline constexpr const char* u_text             = "uText";
inline constexpr const char* u_texture_a        = "uTexture";
inline constexpr const char* u_texture_b        = "uTextureB";

inline constexpr const char* u_exposure         = "exposure";
inline constexpr const char* u_gamma            = "gamma";
inline constexpr const char* u_gain             = "gain";
inline constexpr const char* u_channel_mode     = "channelMode";
inline constexpr const char* u_comparison_mode  = "comparisonMode";
inline constexpr const char* u_blend_mode       = "blendMode";

inline constexpr const char* u_swipe_x          = "swipeX";
inline constexpr const char* u_peel_factor      = "peelFactor";

inline constexpr const char* u_thickness        = "uThickness";
inline constexpr const char* u_min              = "uMin";
inline constexpr const char* u_max              = "uMax";

} // namespace Uniforms

class ShaderProgram
{
public:
    virtual ~ShaderProgram();

    bool Initialize();
    bool Reinitialize();

    unsigned int Id() const { return m_Program; }
    bool Bind() { glUseProgram(m_Program); return true; }
    void Release() { glUseProgram(0); }

protected:
    virtual bool Setup() = 0;
    bool Compile(const std::string_view vertex, const std::string_view fragment);

protected:
    unsigned int m_Program;
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_BASIC_SHADER_PROGRAM_H
