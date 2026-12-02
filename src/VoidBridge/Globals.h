// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_ENGINE_GLOBALS_H
#define _VOID_ENGINE_GLOBALS_H

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

class ColorEngine;

namespace EngineGlobals {

extern VOID_API ColorEngine* g_ColorEngine;

VOID_API ColorEngine* ColorController() { return g_ColorEngine; }
VOID_API void InitColorEngine();

} // namespace EngineGlobals

VOID_NAMESPACE_CLOSE

#endif // _VOID_ENGINE_GLOBALS_H
