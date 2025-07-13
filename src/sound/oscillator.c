#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <portaudio.h>

#include "../../include/sound/oscillator.h" 

#define SAMPLE_RATE 100000 // 100kHz 
#define TAU 6.28318530717958647692f  // 2 * pi




int oscillator() {
    printf("osc1 frequency : %f Hz.", 50.0);
    Pa_Initialize(); //initialize PortAudio
    Oscillator oscillator = {0};
    oscillator.frequency = 440.0f;

    PaStream *stream;
    Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, 256, audio_callback, &oscillator);
    Pa_StartStream(stream);

    printf("osc1 frequency : %f Hz.", oscillator.frequency);
    getchar();

    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();

    return 0;
}


static int audio_callback(const void *input, void *output,
    unsigned long frameCount,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData) {
    Oscillator *osc = (Oscillator*)userData;
    float *out = (float*)output;
    for (unsigned long i = 0; i < frameCount; i++) {
        float sample = 0.2f * sinf(osc->phase);
        out[i] = sample / 2.0f; // prevent clipping
        for (int v = 0; v < 2; v++) {
            osc->phase += TAU * osc->frequency / SAMPLE_RATE;
            if (osc->phase >= TAU) osc->phase -= TAU;
        }
    }
    return paContinue;
}
