// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _WINDOWS_AUDIO_STREAM_H
#define _WINDOWS_AUDIO_STREAM_H

/* STD */
#include <atomic>

/* Windows */
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

struct EndpointNotifier;

class AudioStream
{
public:
    AudioStream(int samplerate, int channels);
    ~AudioStream();

    bool Start();
    void Stop();

    bool WriteSamples(const void* buffer, std::size_t size, int samples);
    void Clear();

    void SetVolume(float volume);
    float Volume() const { return m_Volume; }
    bool Muted() const { return m_Volume == 0; }

    double Latency() const;
    uint32_t QueuedSamples() const;

private:
    IMMDeviceEnumerator* m_Enumerator;
    IMMDevice* m_Device;
    IAudioClient* m_AudioClient;
    IAudioRenderClient* m_AudioRenderClient;
    WAVEFORMATEX* m_Wfx;
    EndpointNotifier* m_Notification;

    int m_Samplerate, m_Channels;
    float m_Volume;
    std::atomic_bool m_Running;

private:
    UINT32 AvailableFrames();
    void ReinitDevice();

    friend EndpointNotifier;
};

struct EndpointNotifier : public IMMNotificationClient
{
    // IUnknown
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_RefCount); }
    ULONG STDMETHODCALLTYPE Release() override;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override;

    // IMMNotificationClient
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR pwstrDeviceId, DWORD dwNewState) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR pwstrDeviceId) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR pwstrDeiceId) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR pwstrDefaultDeviceId) override;
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR pwstrDeviceId, PROPERTYKEY key) override { return S_OK; }

    void SetAudioStream(AudioStream* stream) { m_AudioStream = stream; }

private:
    LONG m_RefCount             = 1;
    AudioStream* m_AudioStream  = nullptr;
};

VOID_NAMESPACE_CLOSE

#endif // _WINDOWS_AUDIO_STREAM_H
