// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* STD */
#include <cstring>
// #include <thread>

/* Internal */
#include "Win.h"
#include "VoidCore/Logging.h"

VOID_NAMESPACE_OPEN

/// EndPointNotifier

ULONG EndpointNotifier::Release()
{
    ULONG count = InterlockedDecrement(&m_RefCount);
    if (count == 0) delete this;
    return count;
}

HRESULT EndpointNotifier::QueryInterface(REFIID riid, void** ppvObject)
{
    if (!ppvObject)
        return E_POINTER;
    
    *ppvObject = nullptr;
    if (riid == __uuidof(IUnknown) || riid == __uuidof(IMMNotificationClient))
    {
        *ppvObject = static_cast<IMMNotificationClient*>(this);
        AddRef();
        return S_OK;
    }

    return E_NOINTERFACE;
}

HRESULT EndpointNotifier::OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR pwstrDefaultDeviceId)
{
    if (flow == eRender && role == eConsole)
    {
        if (m_AudioStream) m_AudioStream->ReinitDevice();
    }

    return S_OK;
}

/// AudioStream

AudioStream::AudioStream(int samplerate, int channels)
    : m_Enumerator(nullptr)
    , m_Device(nullptr)
    , m_AudioClient(nullptr)
    , m_AudioRenderClient(nullptr)
    , m_Wfx(nullptr)
    , m_Notification(nullptr)
    , m_Samplerate(samplerate)
    , m_Channels(channels)
    , m_Volume(1.f)
    , m_Running(false)
{
    CoInitializeEx(NULL, COINIT_MULTITHREADED);

    CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&m_Enumerator);

    m_Notification = new EndpointNotifier;
    m_Notification->SetAudioStream(this);
    m_Enumerator->RegisterEndpointNotificationCallback(m_Notification);

    m_Enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &m_Device);

    m_Device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, NULL, (void**)&m_AudioClient);
    m_AudioClient->GetMixFormat(&m_Wfx);
    m_AudioClient->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, 10000000, 0, m_Wfx, NULL);
    m_AudioClient->GetService(__uuidof(IAudioRenderClient), (void**)&m_AudioRenderClient);
}

AudioStream::~AudioStream()
{
    if (m_Wfx) CoTaskMemFree(m_Wfx);
    if (m_AudioRenderClient) m_AudioRenderClient->Release();
    if (m_AudioClient) m_AudioClient->Release();
    if (m_Device) m_Device->Release();
    if (m_Enumerator) m_Enumerator->Release();
    if (m_Notification)
    {
        m_Enumerator->UnregisterEndpointNotificationCallback(m_Notification);
        m_Notification->Release();
    }
    CoUninitialize();
}

bool AudioStream::Start()
{
    HRESULT hr = m_AudioClient->Start();
    if (FAILED(hr)) return false;
    m_Running.store(true, std::memory_order_relaxed);
    return true;
}

void AudioStream::Stop()
{
    m_AudioClient->Stop();
    m_Running.store(false, std::memory_order_relaxed);
}

bool AudioStream::WriteSamples(const void* buffer, std::size_t size, int samples)
{
    if (!m_Running.load(std::memory_order_relaxed))
        return false;

    // UINT32 inframes = size / m_Wfx->nChannels;
    UINT32 inframes = static_cast<UINT32>(samples);
    UINT32 framesAvailable = AvailableFrames();

    if (framesAvailable > 0)
    {
        BYTE* data;
        HRESULT hr = m_AudioRenderClient->GetBuffer(framesAvailable, &data);
        if (FAILED(hr))
        {
            VOID_LOG_ERROR("GetBuffer failed");
            return false;
        }

        UINT32 frames = (framesAvailable < inframes) ? framesAvailable : inframes;
        /// Based on how many frames can be pushed into the buffer for playback
        const std::size_t count = static_cast<std::size_t>(frames) * m_Wfx->nChannels;
        if (count > 0)
        {
            if (m_Volume == 1.f)
            {
                std::memcpy(data, buffer, count * sizeof(float));
            }
            else
            {
                const float* src = static_cast<const float*>(buffer);
                float* dest = reinterpret_cast<float*>(data);

                for (std::size_t i = 0; i < count; ++i)
                    dest[i] = src[i] * m_Volume;
            }
        }

        hr = m_AudioRenderClient->ReleaseBuffer(frames, 0);
        if (FAILED(hr))
        {
            VOID_LOG_ERROR("ReleaseBuffer failed");
            return false;
        }
    }

    return true;
}

void AudioStream::Clear()
{
    HRESULT hr = m_AudioClient->Stop();
    if (FAILED(hr))
    {
        VOID_LOG_ERROR("AudioStream: Unable to stop client.")
        return;
    }
    hr = m_AudioClient->Reset();
    if (FAILED(hr))
    {
        VOID_LOG_ERROR("AudioStream: Unable to reset buffer");
    }

    m_AudioClient->Start();
}

void AudioStream::SetVolume(float volume)
{
    m_Volume = (volume < 0.f) ? 0.f : ((volume > 1.f) ? 1.f : volume);
}

double AudioStream::Latency() const
{
    REFERENCE_TIME latency;
    m_AudioClient->GetStreamLatency(&latency);

    return latency / 10000.0; // nanoseconds to ms
}

uint32_t AudioStream::QueuedSamples() const
{
    uint32_t padding;
    m_AudioClient->GetCurrentPadding(&padding);
    return padding;
}

UINT32 AudioStream::AvailableFrames()
{
    UINT32 bufsize;
    UINT32 framesPadding;
    m_AudioClient->GetBufferSize(&bufsize);
    m_AudioClient->GetCurrentPadding(&framesPadding);
    return bufsize - framesPadding;
}

void AudioStream::ReinitDevice()
{
    Stop();

    if (m_Wfx) CoTaskMemFree(m_Wfx);
    if (m_AudioRenderClient) m_AudioRenderClient->Release();
    if (m_AudioClient) m_AudioClient->Release();
    if (m_Device) m_Device->Release();

    m_Enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &m_Device);

    m_Device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, NULL, (void**)&m_AudioClient);
    m_AudioClient->GetMixFormat(&m_Wfx);
    m_AudioClient->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, 10000000, 0, m_Wfx, NULL);
    m_AudioClient->GetService(__uuidof(IAudioRenderClient), (void**)&m_AudioRenderClient);

    Start();
}

VOID_NAMESPACE_CLOSE
