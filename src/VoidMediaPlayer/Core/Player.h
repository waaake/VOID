// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _CORE_PLAYER_H
#define _CORE_PLAYER_H

/* Internal */
#include "Definition.h"
#include "Audio.h"
#include "VoidRenderCore/Internal/RenderTypes.h"

VOID_NAMESPACE_OPEN

class AudioEngine;
class ColorEngine;
class ViewerBuffer;
class TimelineController;

class VOID_API PlayerCore
{
public:
    PlayerCore(TimelineController* tcon, ColorEngine* ceng);
    ~PlayerCore();

    ColorEngine* ColorController() { return m_ColorEngine; }
    ViewerBuffer* ActiveViewer() const { return m_ActiveViewBuffer; }
    void SetVolume(int volume);

    void PauseCache();
    void DisableCache();
    void StopCache();
    void Recache();
    void ResumeCache();
    void ClearCache();

protected:
    ViewerBuffer* m_ViewBufferA;
    ViewerBuffer* m_ViewBufferB;
    ViewerBuffer* m_ActiveViewBuffer;

    AudioEngine* m_AudioEngine;
    ColorEngine* m_ColorEngine;
    TimelineController* m_TimelineController;

protected:
    void InitAudio();
    void RenderAudio(const SharedFrameAudio& audio);
    void AddAnnotation(v_frame_t frame, const Renderer::SharedAnnotation& annotation);
    void RemoveAnnotation(v_frame_t frame);
};

VOID_NAMESPACE_CLOSE

#endif // _CORE_PLAYER_H
