#include <stdio.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 100000 // 100kHz 
#define TAU 6.28318530717958647692f  // 2 * pi



static int audio_callback(const void *input, void *output,
    unsigned long frameCount,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData); 

typedef struct {
    float phase[2];
    float freq[2];
} PolyOsc;


int main() {
    Pa_Initialize();
    PolyOsc osc = {0};
    osc.freq[0] = 440.0f; // A4 ; osc1
    osc.freq[1]=1320.0f; // osc2

    PaStream *stream;
    Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, 256, audio_callback, &osc);
    Pa_StartStream(stream);

    printf("Playing 440 Hz sine wave. Press Enter to stop.\n");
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
PolyOsc *osc = (PolyOsc*)userData;
float *out = (float*)output;
for (unsigned long i = 0; i < frameCount; i++) {
float sample = 0.2f * sinf(osc->phase[0]) + 0.2f * sinf(osc->phase[1]);
out[i] = sample / 2.0f; // prevent clipping
for (int v = 0; v < 2; v++) {
osc->phase[v] += TAU * osc->freq[v] / SAMPLE_RATE;
if (osc->phase[v] >= TAU) osc->phase[v] -= TAU;
}
}
return paContinue;
}
