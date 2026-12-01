// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "Player.h"
#include "ViewerBuffer.h"
#include "VoidAudio/Core/Engine.h"
#include "VoidColor/ColorEngine.h"

VOID_NAMESPACE_OPEN

PlayerCore::PlayerCore(TimelineController* tcon, ColorEngine* ceng)
    : m_AudioEngine(new AudioEngine)
    , m_ColorEngine(ceng)
    , m_TimelineController(tcon)
{
    m_ViewBufferA = new ViewerBuffer(tcon, "A");
    m_ViewBufferB = new ViewerBuffer(tcon, "B");

    m_ViewBufferB->SetColor(QColor(70, 180, 220));      // Blue

    m_ActiveViewBuffer = m_ViewBufferA;
    m_ViewBufferA->SetActive(true);
}

PlayerCore::~PlayerCore()
{
    delete m_AudioEngine;
    m_AudioEngine = nullptr;

    m_ActiveViewBuffer = nullptr;

    m_ViewBufferA->deleteLater();
    delete m_ViewBufferA;
    m_ViewBufferA = nullptr;

    m_ViewBufferB->deleteLater();
    delete m_ViewBufferB;
    m_ViewBufferB = nullptr;
}

void PlayerCore::SetVolume(int volume)
{
    m_AudioEngine->SetVolume(volume);
}

void PlayerCore::PauseCache()
{
    m_ViewBufferA->PauseCaching();
    m_ViewBufferB->PauseCaching();
}

void PlayerCore::DisableCache()
{
    m_ViewBufferA->DisableCaching();
    m_ViewBufferB->DisableCaching();
}

void PlayerCore::StopCache()
{
    m_ViewBufferA->StopCaching();
    m_ViewBufferB->StopCaching();
}

void PlayerCore::Recache()
{
    m_ActiveViewBuffer->Recache();
}

void PlayerCore::ResumeCache()
{
    m_ActiveViewBuffer->ResumeCaching();
}

void PlayerCore::ClearCache()
{
    m_ViewBufferA->ClearCache();
    m_ViewBufferB->ClearCache();
}

void PlayerCore::InitAudio()
{
    m_AudioEngine->Start();
}

void PlayerCore::RenderAudio(const SharedFrameAudio& audio)
{
    m_AudioEngine->Play(audio);
}

void PlayerCore::AddAnnotation(v_frame_t frame, const Renderer::SharedAnnotation& annotation)
{
    m_ActiveViewBuffer->SetAnnotation(frame, annotation);
    m_TimelineController->MarkAnnotated(frame);    
}

void PlayerCore::RemoveAnnotation(v_frame_t frame)
{
    m_ActiveViewBuffer->RemoveAnnotation(frame);
    m_TimelineController->RemoveAnnotated(frame);
}

VOID_NAMESPACE_CLOSE
