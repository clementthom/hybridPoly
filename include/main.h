#ifndef MAIN_H
#define MAIN_H


//functions declarations

static int audio_callback(const void *input, void *output,
    unsigned long frameCount,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData); 
    
void *timerThread(void *arg); //timer thread actions

#endif