#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <portaudio.h>
#include <string.h>

#include "../../include/sound/oscillator.h" 

#define SAMPLE_RATE 100000 // 100kHz 
#define TAU 6.28318530717958647692f  // 2 * pi




int oscillator() {
    Pa_Initialize(); //initialize PortAudio
    OscillatorSet oscillator = {0};

    oscillator.osc1.phase = 0;
    oscillator.osc1.frequency = 220.0f;
    oscillator.osc1.dutyCycle = 0.5f;
    oscillator.osc1.volume=0.5f;
    oscillator.osc1.waveform=SAW;

    oscillator.osc2.phase = 0;
    oscillator.osc2.frequency = 221.0f;
    oscillator.osc2.dutyCycle = 0.7f;
    oscillator.osc2.volume=0.5f;
    oscillator.osc2.waveform=SQUARE;

    oscillator.osc3.phase = 0;
    oscillator.osc3.frequency = 219.0f;
    oscillator.osc3.dutyCycle = 0.5f;
    oscillator.osc3.volume=0.5f;
    oscillator.osc3.waveform=SAW;


    PaStream *stream;
    Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, 256, audio_callback, &oscillator);
    Pa_StartStream(stream);

    printf("osc1 frequency : %f Hz.", oscillator.osc1.frequency);
    printf("osc2 frequency : %f Hz.", oscillator.osc2.frequency);
    printf("osc3 frequency : %f Hz.", oscillator.osc3.frequency);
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
    OscillatorSet* oscillator = (OscillatorSet*)userData;
    float *out = (float*)output;
    for (unsigned long i = 0; i < frameCount; i++) {
        float sample = sampleOsc(oscillator->osc1)
                    +  sampleOsc(oscillator->osc2)
                    +  sampleOsc(oscillator->osc3) ;
        out[i] = sample / 2.0f; // prevent clipping
        oscillator->osc1.phase += TAU * oscillator->osc1.frequency / SAMPLE_RATE;
        oscillator->osc2.phase += TAU * oscillator->osc2.frequency / SAMPLE_RATE;
        oscillator->osc3.phase += TAU * oscillator->osc3.frequency / SAMPLE_RATE;
        //reset phases
        if (oscillator->osc1.phase >= TAU) oscillator->osc1.phase -= TAU;
        if (oscillator->osc2.phase >= TAU) oscillator->osc2.phase -= TAU;
        if (oscillator->osc3.phase >= TAU) oscillator->osc3.phase -= TAU;
    }
    return paContinue;
}


float square(float phase, float dutyCycle) {
    if (phase > TAU/2*dutyCycle) {
        return 0;
    }
    else {
        return 1;
    }
}


float saw(float phase) {
    if (phase != 0) {
        return phase/TAU;
    }
    else {
        return 0;
    }
}

float triangle(float phase) {
    if (phase < TAU/4) {
        return phase/TAU;
    }
    else {
        return 1 - (phase/TAU);
    }
}

float noise() {
    return (float)(rand()) / (float)(RAND_MAX);
}

float sampleOsc(Oscillator osc) {
    switch (osc.waveform) {
    case SINE:
        return (osc.volume * sin(osc.phase));

    case SQUARE:
        return (osc.volume * square(osc.phase, osc.dutyCycle));
    
    case TRIANGLE:
        return (osc.volume * triangle(osc.phase));

    case SAW:
        return (osc.volume * saw(osc.phase));

    case NOISE:
        return (osc.volume * noise());

    default:
        return 0;
    }
}