// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_APPLICATION_BRIDGE_H
#define _VOID_APPLICATION_BRIDGE_H

/* Qt */
#include <QObject>

/* Internal */
#include "Definition.h"
#include "VoidObjects/Core/Task.h"

VOID_NAMESPACE_OPEN

class VOID_API VoidEngineBridge : public QObject
{
    Q_OBJECT
    VoidEngineBridge() = default;
public:
    static VoidEngineBridge& Instance();

    void QueueTask(Task* task) { emit taskQueued(task); }
    // std::string FramerateString() const;

    bool IsDarkTheme() const { return m_Dark; }
    void SetLuminance(bool isdark) { m_Dark = isdark; }

signals:
    void taskQueued(Task*);

private:
    bool m_Dark { false };
};

#define _EngineBridge VoidEngineBridge::Instance()

VOID_NAMESPACE_CLOSE

#endif // _VOID_APPLICATION_BRIDGE_H
