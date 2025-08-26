#include <stdlib.h>
#include <stdio.h>
#include <portaudio.h>
#include <math.h>


#include "../include/main.h"
#include "../include/sound/oscillator.h"


#define SAMPLE_RATE 100000 // 100kHz 
#define TAU 6.28318530717958647692f  // 2 * pi



int main() {

    Pa_Initialize(); //initialize PortAudio
    OscillatorSet *allVoices[16];
    *allVoices[0] = initialiseOscillator();

    PaStream *stream;
    Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, 256, audio_callback, &allVoices);
    Pa_StartStream(stream);

    printf("osc1 frequency : %f Hz.", allVoices[0]->osc1.frequency);
    printf("osc1 frequency : %f Hz.", allVoices[0]->osc2.frequency);
    printf("osc1 frequency : %f Hz.", allVoices[0]->osc3.frequency);
    getchar();

    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();

    return 0; 
}


static int audio_callback(const void *input, void *outputBuffer,
    unsigned long frameCount,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData) {

        OscillatorSet **allVoices = (OscillatorSet**) userData;
        float *out = (float*)outputBuffer;
            
        for (unsigned long i = 0; i < frameCount; i++) {
            out[i] = playOscillator(&((*allVoices)[0]));
        }    

        return paContinue;
}
