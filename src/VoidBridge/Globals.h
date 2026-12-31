// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_ENGINE_GLOBALS_H
#define _VOID_ENGINE_GLOBALS_H

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

class ColorEngine;
class ViewerGuideRegistry;

namespace EngineGlobals {

extern VOID_API ColorEngine* g_ColorEngine;
extern VOID_API ViewerGuideRegistry* g_ViewerGuideRegistry;
extern VOID_API float g_Framerate;
extern VOID_API bool g_AudioEnabled;

VOID_API ColorEngine* ColorController();
VOID_API ViewerGuideRegistry* GetViewerGuideRegistry();
VOID_API void SetViewerGuideRegistry(ViewerGuideRegistry* reg);
VOID_API void InitColorEngine(bool enable = true);
VOID_API void SetFramerate(float rate);
VOID_API float Framerate();
VOID_API void ToggleAudio(bool enable);
VOID_API bool AudioEnabled();

} // namespace EngineGlobals

VOID_NAMESPACE_CLOSE

#endif // _VOID_ENGINE_GLOBALS_H
