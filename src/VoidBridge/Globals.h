// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_ENGINE_GLOBALS_H
#define _VOID_ENGINE_GLOBALS_H

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

class ColorEngine;

namespace EngineGlobals {

extern ColorEngine* g_ColorEngine;
extern float g_Framerate;
extern bool g_AudioEnabled;

VOID_API inline ColorEngine* ColorController() { return g_ColorEngine; }
VOID_API void InitColorEngine(bool enable = true);
VOID_API void SetFramerate(float rate);
VOID_API inline float Framerate() { return g_Framerate; }
VOID_API void ToggleAudio(bool enable);
VOID_API inline bool AudioEnabled() { return g_AudioEnabled; }

} // namespace EngineGlobals

VOID_NAMESPACE_CLOSE

#endif // _VOID_ENGINE_GLOBALS_H
