// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _COLOR_ENGINE_H
#define _COLOR_ENGINE_H

/* Qt */
#include <QObject>
#include <QStringList>

/* Internal */
#include "Definition.h"
#include "VoidCore/Processors/ColorProcessor.h"

VOID_NAMESPACE_OPEN

class VOID_API ColorEngine : public QObject
{
    Q_OBJECT
public:
    explicit ColorEngine(QObject* parent = nullptr);
    /// @brief Inits from VOID Settings/Preferences
    bool Init();
    bool Init(const ColorProcessor::Config& type, const std::string& file = "");

    QStringList Roles() const;
    QStringList Views() const;
    QStringList Displays() const;

    QString WorkingSpace() const;
    QString ActiveView() const { return m_View; };
    QString ActiveDisplay() const { return m_Display; }
    bool IsInverseDirection() const { return m_InverseDirection; }

    void SetWorkingSpace(const QString& colorspace);
    void SetDisplay(const QString& display);
    void SetView(const QString& view);
    void SetInverse(bool inverse);

    QString VersionDescription() const;
    QString Filepath() const;

    ColorProcessor::Config ActiveConfig() const { return m_Type; }
    void Enable();
    void Disable();
    bool Enabled() const { return m_Type < ColorProcessor::Config::None; }

signals:
    void displayChanged();
    void viewChanged();
    void updated();

private:
    QString m_View;
    QString m_Display;
    QString m_ConfigFile;
    ColorProcessor& m_Processor;
    ColorProcessor::Config m_Type;
    bool m_InverseDirection;

private:
    void SetupDefaults();
    void Reset();
};

VOID_NAMESPACE_CLOSE

#endif // _COLOR_ENGINE_H
