#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <cmath>
#include <iostream>

const float PI = 3.14159265f;

int selectedWave = 0;
bool playSound = false;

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

    if(playSound)
    {
        for (ma_uint32 i = 0; i < frameCount; i++)
        {   
            float sample;

            if(selectedWave == 0)
            {
                sample = sinf(phase);
            }
            else if(selectedWave == 1)
            {
                sample = phase > PI ? 1.0f : -1.0f;
            }
            else if(selectedWave == 2)
            {
                sample = phase / PI;
            }

            outputSamples[i * 2] = sample * amplitude;
            outputSamples[i * 2 + 1] = sample * amplitude;

            phase += phaseIncrement;

            if (phase >= 2.0f * PI) { phase -= 2.0f * PI; }
        }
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

    std::cout << "0 - sine"   << std::endl;
    std::cout << "1 - square" << std::endl;
    std::cout << "2 - saw"    << std::endl;

    std::cout << "select a waveform: ";

    bool inputValid = false;

    while(!inputValid)
    {
        if(std::cin >> selectedWave && selectedWave <= 2 && selectedWave >= 0)
        {
            inputValid = true;
            break;
        }
        else
        {
            std::cout << "invalid input, try again: ";
        }

    }

    playSound = true;
    ma_sleep(3000);

    std::cout << "done!" << std::endl;

    ma_device_uninit(&device);
}