#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <cmath>
#include <iostream>

const float PI = 3.14159265f;

void audioCallback
(
    ma_device* device,
    void* output,
    const void* input,
    ma_uint32 frameCount
)
{
    static float phase = 0.0f;

    const float amplitude = 0.1f;
    const float frequency = 220.0f;
    const float sampleRate = 48000.0f;

    const float phaseIncrement = 2.0f * 3.14159265f * frequency / sampleRate;

    float* outputSamples = (float*)output;

    for (ma_uint32 i = 0; i < frameCount; i++)
    {
        float sample = phase > PI ? 1.0f : -1.0f;

        outputSamples[i * 2] = sample * amplitude;
        outputSamples[i * 2 + 1] = sample * amplitude;

        phase += phaseIncrement;

        if (phase >= 2.0f * PI) { phase -= 2.0f * PI; }
    }
}

int main()
{
    ma_device device;
    ma_device_config config = ma_device_config_init(ma_device_type_playback);

    config.dataCallback = audioCallback;
    config.playback.format = ma_format_f32;
    config.playback.channels = 2;

    ma_result result = ma_device_init(nullptr, &config, &device);
    if (result != MA_SUCCESS) { throw std::runtime_error("could not initialize audio device"); }

    std::cout << "audio device initialized" << std::endl;

    result = ma_device_start(&device);

    if (result != MA_SUCCESS)
    {
        ma_device_uninit(&device);
        throw std::runtime_error("cound not start audio device");
    }

    std::cout << "audio device started, playing square wave..." << std::endl;

    ma_sleep(3000);

    std::cout << "done!" << std::endl;

    ma_device_uninit(&device);
}