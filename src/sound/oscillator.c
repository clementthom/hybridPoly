#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <portaudio.h>

#include "oscillator.h" 





int oscillator(int argc, char* argv[]) {
    
    return 0;
}

static int audio_callback(const void *input, void *output,
    unsigned long frameCount,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData) {
    OscillatorSet *osc = (OscillatorSet*)userData;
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