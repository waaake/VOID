// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _SHADER_TYPES_H
#define _SHADER_TYPES_H

/* STD */
#include <concepts>

/* Internal */
#include "Definition.h"
#include "Image.h"

VOID_NAMESPACE_OPEN

namespace Shader {

inline constexpr const char* u_mvp              = "uMVP";
inline constexpr const char* u_color            = "uColor";
inline constexpr const char* u_opacity          = "uOpacity";
inline constexpr const char* u_text             = "uText";
inline constexpr const char* u_texture_a        = "uTexture";
inline constexpr const char* u_texture_b        = "uTextureB";

inline constexpr const char* u_exposure         = "exposure";
inline constexpr const char* u_gamma            = "gamma";
inline constexpr const char* u_gain             = "gain";
inline constexpr const char* u_channel_mode     = "channelMode";
inline constexpr const char* u_comparison_mode  = "u_comparison_mode";
inline constexpr const char* u_blend_mode       = "u_blend_mode";

inline constexpr const char* u_swipe_x          = "u_swipe_x";
inline constexpr const char* u_peel_factor      = "u_peel_factor";

inline constexpr const char* u_thickness        = "uThickness";
inline constexpr const char* u_min              = "u_min";
inline constexpr const char* u_max              = "u_max";

inline constexpr const char* u_resolution       = "u_resolution";
inline constexpr const char* u_aspect_ratio     = "u_aspect_ratio";
inline constexpr const char* u_color1           = "u_color1";
inline constexpr const char* u_color2           = "u_color2";
inline constexpr const char* u_color3           = "u_color3";
inline constexpr const char* u_opacity_         = "u_opacity";
inline constexpr const char* u_action_safe      = "u_action_safe";
inline constexpr const char* u_title_safe       = "u_title_safe";
inline constexpr const char* u_show_action_safe = "u_show_action_safe";
inline constexpr const char* u_show_title_safe  = "u_show_title_safe";

inline constexpr const char* u_projection_a     = "u_projection_a";
inline constexpr const char* u_inverse_proj_a   = "u_inverse_projection_a";
inline constexpr const char* u_inverse_proj_b   = "u_inverse_projection_b";

template <int _TexCount = 1>
struct ImageUniforms
{
    int projection[_TexCount];
    int texture[_TexCount];

    // Image props
    int exposure;
    int gamma;
    int gain;
    int channels;

    // Blending
    int comparison;
    int blending;
    int peel;
    int swiper;
};

struct AnnotationUniforms
{
    int projection;
    int texture;

    // Bounding box
    int boxmin;
    int boxmax;

    // Attribs
    int thickness;
    int color;
    int opacity;
};

struct ViewerGuideUniforms
{
    int resolution;
    int aspect;
    int color1;
    int color2;
    int color3;
    int opacity;
    int actionSafe;
    int titleSafe;
    int showActionSafe;
    int showTitleSafe;
};

struct BufferDesc
{
    unsigned int format;
    unsigned int pixformat;
    std::size_t size;

    constexpr BufferDesc() : BufferDesc(0, 0, 0) {}
    constexpr BufferDesc(unsigned int f, unsigned int pixf, std::size_t s)
        : format(f), pixformat(pixf), size(s) {}

    template <typename _Ty> requires (std::integral<_Ty> || std::floating_point<_Ty>)
    bool IsSameAs(const std::shared_ptr<Image<_Ty>>& image) const
    {
        return image->format == format && image->pixfmt == pixformat && image->Size() == size;
    }
    void Reset()
    {
        format      = 0;
        pixformat   = 0;
        size        = 0;
    }

    template <typename _Ty> requires (std::integral<_Ty> || std::floating_point<_Ty>)
    static BufferDesc FromImage(const std::shared_ptr<Image<_Ty>>& image)
    {
        return BufferDesc(image->format, image->pixfmt, image->Size());
    }
};

} // namespace Shader

VOID_NAMESPACE_CLOSE

#endif // _SHADER_TYPES_H
