#include <portaudio.h>
#ifndef OSCILLATOR_H
#define OSCILLATOR_H


//enums

enum waveform {
    SINE,
    SQUARE,
    TRIANGLE,
    SAW,
    NOISE
};

//structs

typedef struct {

    float phase;
    float detuning;
    float dutyCycle;
    float volume;

    enum waveform waveform;

}Oscillator;


typedef struct {

    float frequency;

    Oscillator osc1;
    Oscillator osc2;
    Oscillator osc3;

}OscillatorSet;


//functions declaration
OscillatorSet *initialiseOscillator();
float playOscillator(OscillatorSet *oscillator);

float square(float phase, float dutyCycle);
float saw(float phase);
float triangle(float phase);
float noise();

float sampleOsc(Oscillator osc);

#endif