#ifndef MAIN_H
#define MAIN_H



typedef struct {
    float phase[2];
    float freq[2];
} PolyOsc;


static int audio_callback(const void *input, void *output,
    unsigned long frameCount,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData); 


#endif