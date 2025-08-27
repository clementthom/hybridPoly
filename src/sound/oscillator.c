#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <portaudio.h>
#include <string.h>

#include "../../include/sound/oscillator.h" 

#define SAMPLE_RATE 100000 // 100kHz 
#define TAU 6.28318530717958647692f  // 2 * pi




OscillatorSet *initialiseOscillator() {
    OscillatorSet *oscillator = malloc(sizeof(OscillatorSet));

    oscillator->osc1.phase = 0;
    oscillator->osc1.detuning = 0.0f;
    oscillator->osc1.dutyCycle = 0.5f;
    oscillator->osc1.volume=0.3f;
    oscillator->osc1.waveform=SAW;

    oscillator->osc2.phase = 0;
    oscillator->osc2.detuning = 1.0f;
    oscillator->osc2.dutyCycle = 0.5f;
    oscillator->osc2.volume=0.3f;
    oscillator->osc2.waveform=SAW;

    oscillator->osc3.phase = 0;
    oscillator->osc3.detuning = -1.0f;
    oscillator->osc3.dutyCycle = 0.5f;
    oscillator->osc3.volume=0.3f;
    oscillator->osc3.waveform=SAW;

    return oscillator;
}

float playOscillator(OscillatorSet *oscillator) {
    float out = 0;
    for (unsigned long i = 0; i < 1; i++) {
        float sample = sampleOsc(oscillator->osc1)
                    +  sampleOsc(oscillator->osc2)
                    +  sampleOsc(oscillator->osc3);
        out = sample / 2.0f; // prevent clipping
        oscillator->osc1.phase += TAU * (oscillator->osc1.detuning+oscillator->frequency) / SAMPLE_RATE;
        oscillator->osc2.phase += TAU * (oscillator->osc2.detuning+oscillator->frequency) / SAMPLE_RATE;
        oscillator->osc3.phase += TAU * (oscillator->osc3.detuning+oscillator->frequency) / SAMPLE_RATE;
        //reset phases
        if (oscillator->osc1.phase >= TAU) oscillator->osc1.phase -= TAU;
        if (oscillator->osc2.phase >= TAU) oscillator->osc2.phase -= TAU;
        if (oscillator->osc3.phase >= TAU) oscillator->osc3.phase -= TAU;
    }
    return out;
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