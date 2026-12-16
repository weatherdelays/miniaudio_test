#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <iostream>

void audioCallback
(
    ma_device* device,
    void* output,
    const void* input,
    ma_uint32 frameCount
)
{
    float* outputSamples = (float*)output;

    for (ma_uint32 i = 0; i < frameCount; i++)
    {
        outputSamples[i] = 0.0f;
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

    std::cout << "audio device started" << std::endl;

    ma_sleep(3000);

    ma_device_uninit(&device);
}