#include <stdlib.h>
#include <stdio.h>
#include <portaudio.h>
#include <math.h>


#include "../include/main.h"
#include "../include/sound/oscillator.h"


#define SAMPLE_RATE 100000 // 100kHz 
#define TAU 6.28318530717958647692f  // 2 * pi
#define POLYPHONY_NUMBER 1 // number of max voices that can be played simultaneously



int main() {

    Pa_Initialize(); //initialize PortAudio
    OscillatorSet *allVoices[POLYPHONY_NUMBER];
    for(int i = 0; i < POLYPHONY_NUMBER; i++) {
        allVoices[i] = initialiseOscillator();
    }
    
    //test for one frequency : monophonic
    int currentPlayedNote = -20;
    allVoices[0]->frequency=440 * pow(2, (double)currentPlayedNote /12); 

    PaStream *stream;
    Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, 256, audio_callback, &allVoices);
    Pa_StartStream(stream);

    printf("osc1 frequency : %f Hz.", allVoices[0]->osc1.detuning+allVoices[0]->frequency);
    printf("osc1 frequency : %f Hz.", allVoices[0]->osc2.detuning+allVoices[0]->frequency);
    printf("osc1 frequency : %f Hz.", allVoices[0]->osc3.detuning+allVoices[0]->frequency);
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
