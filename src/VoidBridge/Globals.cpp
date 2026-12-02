// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "Globals.h"
#include "VoidColor/ColorEngine.h"

VOID_NAMESPACE_OPEN

namespace EngineGlobals {

ColorEngine* g_ColorEngine = nullptr;

void InitColorEngine()
{
    g_ColorEngine = new ColorEngine;
    g_ColorEngine->Init();
}

} // 

VOID_NAMESPACE_CLOSE
