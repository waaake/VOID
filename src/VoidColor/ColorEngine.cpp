// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* STD */
#include <sstream>
#include <filesystem>

/* Qt */
#include <QByteArray>
#include <QFile>

/* Internal */
#include "ColorEngine.h"
#include "VoidCore/Logging.h"
#include "VoidObjects/Preferences/Preferences.h"

VOID_NAMESPACE_OPEN

namespace OCIO = OCIO_NAMESPACE;

ColorEngine::ColorEngine(QObject* parent)
    : QObject(parent)
    , m_Processor(ColorProcessor::Instance())
    , m_InverseDirection(false)
    , m_Type(ColorProcessor::Config::None)
{
    connect(&VoidPreferences::Instance(), &VoidPreferences::updated, this, &ColorEngine::Reset);
}

bool ColorEngine::Init()
{
    const VoidPreferences& pref = VoidPreferences::Instance();
    const auto config = static_cast<ColorProcessor::Config>(pref.GetSetting(Settings::ColorConfigType).toInt());
    if (config == ColorProcessor::Config::File)
    {
        auto file = pref.GetSetting(Settings::ColorConfigFile).toString();
        return Init(ColorProcessor::Config::File, file.toStdString());
    }
    if (config == ColorProcessor::Config::None)
    {
        Disable();
        return true;
    }

    return Init(config);
}

bool ColorEngine::Init(const ColorProcessor::Config& type, const std::string& file)
{
    if (type == ColorProcessor::Config::File)
    {
        VOID_LOG_INFO("Trying to load OCIO Config from file: {}", file);
        if (std::filesystem::is_regular_file(file))
        {
            m_ConfigFile = file.c_str();
            m_Type = ColorProcessor::Config::File;
            m_Processor.SetConfig(file);

            SetupDefaults();
            return true;
        }
        return false;
    }

    if (type == ColorProcessor::Config::Environment)
    {
        const char* env_ = std::getenv("OCIO");
        if (env_)
        {
            VOID_LOG_INFO("Using Color Config from Environment.");
            m_Processor.SetConfig(ColorProcessor::Config::Environment);
            m_Type = ColorProcessor::Config::Environment;

            SetupDefaults();
            return true;
        }

        return false;
    }

    if (type == ColorProcessor::Config::Internal)
    {
        QFile ff(":resources/config/void-default.ocio");
        if (ff.open(QIODevice::ReadOnly))
        {
            VOID_LOG_INFO("Using Void Default Color Config.");
            QByteArray data = ff.readAll();
            std::istringstream stream(data.toStdString());
            m_Processor.SetConfig(stream);
            m_Type = ColorProcessor::Config::Internal;

            SetupDefaults();
            return true;
        }

        return false;
    }

    /// Default
    VOID_LOG_INFO("Using Builtin Color Config.");
    m_Processor.SetConfig(ColorProcessor::Config::Builtin);
    m_Type = ColorProcessor::Config::Builtin;

    SetupDefaults();
    return true;
}

QStringList ColorEngine::Roles() const
{
    QStringList r;
    const OCIO::ConstConfigRcPtr& config = m_Processor.OCIOConfig();

    const int num = config->getNumRoles();
    r.reserve(num);

    for (int i = 0; i < num; ++i)
        r.append(config->getRoleName(i));

    return r;
}

QStringList ColorEngine::Views() const
{
    QStringList v;
    const OCIO::ConstConfigRcPtr& config = m_Processor.OCIOConfig();

    const std::string& display = m_Display.toStdString();
    const int num = config->getNumViews(display.c_str());
    v.reserve(num);

    for (int i = 0; i < num; ++i)
        v.append(config->getView(display.c_str(), i));

    return v;
}

QStringList ColorEngine::Displays() const
{
    QStringList d;
    const OCIO::ConstConfigRcPtr& config = m_Processor.OCIOConfig();

    const int num = config->getNumDisplays();
    d.reserve(num);

    for (int i = 0; i < num; ++i)
        d.append(config->getDisplay(i));

    return d;
}

QString ColorEngine::WorkingSpace() const
{
    return m_Processor.WorkingSpace().c_str();
}

void ColorEngine::SetWorkingSpace(const QString& colorspace)
{
    m_Processor.SetWorkingSpace(colorspace.toStdString());
    m_Processor.Set(m_Display.toStdString(), m_View.toStdString(), m_InverseDirection);

    emit updated();
}

void ColorEngine::SetDisplay(const QString& display)
{
    m_Display = display;
    const std::string& d = display.toStdString();
    m_View = m_Processor.DefaultView(d).c_str();
    m_Processor.Set(d, m_View.toStdString(), m_InverseDirection);

    emit displayChanged();
    emit updated();
}

void ColorEngine::SetView(const QString& view)
{
    m_View = view;
    m_Processor.Set(m_Display.toStdString(), view.toStdString(), m_InverseDirection);

    emit viewChanged();
    emit updated();
}

void ColorEngine::SetInverse(bool inverse)
{
    m_InverseDirection = inverse;
    m_Processor.Set(m_Display.toStdString(), m_View.toStdString(), m_InverseDirection);

    emit updated();
}

QString ColorEngine::VersionDescription() const
{
    return QString("OpenColorIO v%1").arg(OCIO_VERSION_FULL_STR);
}

QString ColorEngine::Filepath() const
{
    if (m_Type == ColorProcessor::Config::File)
        return m_ConfigFile;

    if (m_Type == ColorProcessor::Config::Environment)
        return QString(std::getenv("OCIO"));

    return {};
}

void ColorEngine::Enable()
{
    VOID_LOG_INFO("Using Builtin Color Config.");
    m_Processor.SetConfig(ColorProcessor::Config::Builtin);
    m_Type = ColorProcessor::Config::Builtin;

    SetupDefaults();
}

void ColorEngine::Disable()
{
    m_Processor.Disable();
    m_Type = ColorProcessor::Config::None;

    emit displayChanged();
    emit viewChanged();
    emit updated();
}

void ColorEngine::SetupDefaults()
{
    /// Setup the defaults
    const std::string& display = m_Processor.DefaultDisplay();
    m_View = m_Processor.DefaultView(display).c_str();
    m_Display = display.c_str();

    m_Processor.Set(display, m_View.toStdString(), m_InverseDirection);

    emit displayChanged();
    emit viewChanged();
    emit updated();
}

void ColorEngine::Reset()
{
    auto config = static_cast<ColorProcessor::Config>(VoidPreferences::Instance().GetSetting(Settings::ColorConfigType).toInt());
    if (config == m_Type)
        return;

    Init();
}

VOID_NAMESPACE_CLOSE
