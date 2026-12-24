// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "Guides.h"

VOID_NAMESPACE_OPEN

ViewerGuideRegistry::ViewerGuideRegistry(QObject* parent)
    : QObject(parent)
{
    Setup();
}

void ViewerGuideRegistry::Register(const FrameGuide& guide)
{
    m_Guides.push_back(guide);
    emit updated();
}

void ViewerGuideRegistry::Setup()
{
    m_Guides.reserve(10);

    m_Guides.emplace_back(GuideAspect(1.f, 1.f));
    m_Guides.emplace_back(GuideAspect(4.f, 5.f));
    m_Guides.emplace_back(GuideAspect(9.f, 16.f));
    m_Guides.emplace_back(GuideAspect(16.f, 9.f));
    m_Guides.emplace_back(GuideAspect(1.33f, 1.f));
    m_Guides.emplace_back(GuideAspect(1.66f, 1.f));
    m_Guides.emplace_back(GuideAspect(1.77f, 1.f));
    m_Guides.emplace_back(GuideAspect(1.85f, 1.f));
    m_Guides.emplace_back(GuideAspect(2.35f, 1.f));
    m_Guides.emplace_back(GuideAspect(2.39f, 1.f));
}

VOID_NAMESPACE_CLOSE
