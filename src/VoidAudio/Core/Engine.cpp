// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "Engine.h"

#if defined(_VOID_PLATFORM_WINDOWS)
#include "VoidAudio/Stream/Win.h"
#elif defined(_VOID_PLATFORM_APPLE)
#include "VoidAudio/Stream/Mac.h"
#else
#include "VoidAudio/Stream/Linux.h"
#endif

#include "VoidCore/Logging.h"
#include "Internal/Descriptors.h"

VOID_NAMESPACE_OPEN

namespace {

inline constexpr uint32_t MAX_QUEUED_SAMPLES = 2048;

} // namespace

AudioEngine::AudioEngine()
{
    #if defined(_VOID_PLATFORM_LINUX)
    m_AudioStream = new AudioStream(Audio::OutSamplerate, Audio::OutChannels, PA_SAMPLE_FLOAT32);
    #else
    m_AudioStream = new AudioStream(Audio::OutSamplerate, Audio::OutChannels);
    #endif // _VOID_PLATFORM_LINUX
}

AudioEngine::~AudioEngine()
{
    Stop();
}

bool AudioEngine::Start()
{
    return m_AudioStream->Start();
}

void AudioEngine::Stop()
{
    m_AudioStream->Stop();
}

void AudioEngine::SetVolume(int volume)
{
    m_AudioStream->SetVolume((float)volume / 10);
}

// void AudioEngine::SetVolume(float volume)
// {
//     m_AudioStream->SetVolume(volume);
// }

void AudioEngine::Play(const SharedFrameAudio& buffer)
{
    /// There's no point (atleast what I think) in pushing samples, multiplying everything by 0 and then copying
    /// them onto the dervice buffer if we're muted, so better return from here
    if (m_AudioStream->Muted() || !buffer || buffer->Empty())
        return;

    std::size_t size = buffer->Size();
    const std::size_t queued = static_cast<std::size_t>(m_AudioStream->QueuedSamples());

    /// This ensures we don't queue too many samples for playback at once,
    /// Which may lead to a latency against the current video frame being displayed...
    if (queued > MAX_QUEUED_SAMPLES)
    {
        std::size_t diff = queued - MAX_QUEUED_SAMPLES;
        size -= diff;
        // return;
    }

    // VOID_LOG_INFO("Writing {} bytes with {} samplecount", buffer->Bytes(), buffer->samplecount);
    #if defined(_VOID_PLATFORM_LINUX)
    m_AudioStream->WriteSamples(buffer->Data(), buffer->Bytes(), buffer->samplecount);
    #else
    m_AudioStream->WriteSamples(buffer->Data(), size, buffer->samplecount);
    #endif
}

VOID_NAMESPACE_CLOSE
