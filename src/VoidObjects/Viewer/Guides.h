// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* STD */
#include <vector>

/* Qt */
#include <QObject>

/* Internal */
#include "Definition.h"
#include "FrameGuide.h"

VOID_NAMESPACE_OPEN

class VOID_API ViewerGuideRegistry : public QObject
{
    Q_OBJECT
public:
    ViewerGuideRegistry(QObject* parent = nullptr);

    void Register(const FrameGuide& guide);
    std::vector<FrameGuide> Guides() const { return m_Guides; }

signals:
    void updated();

private:
    std::vector<FrameGuide> m_Guides;

private:
    void Setup();
};

VOID_NAMESPACE_CLOSE
