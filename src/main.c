#define _POSIX_C_SOURCE 199309L //allows to use CLOCK_MONOTONIC in time.h

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h> // allows to use more types (eg uint64_t)
#include <unistd.h> // to use close() for file descriptors and other (eg timer int) 
#include <portaudio.h>
#include <math.h>
#include <sys/timerfd.h> //for time interrupt
#include <time.h>
#include <poll.h>
#include <pthread.h> // to use threads and associated functions (eg pthread_create)

#include "../include/main.h"
#include "../include/sound/oscillator.h"
#include "../include/sound/envelop.h"


#define SAMPLE_RATE 100000 // 100kHz    
#define TAU 6.28318530717958647692f  // 2 * pi
#define POLYPHONY_NUMBER 1 // number of max voices that can be played simultaneously



int main() {

    Pa_Initialize(); //initialize PortAudio

    int timerfd = timerfd_create(CLOCK_MONOTONIC, 0); //timer construction, fd for file descriptor
    int timer = 0; //the actual timer
    if (timerfd == -1) {
        perror("timerfd_create");
        return 1;
    }
    

    // Timer parameters definitions
    // Set timer to expire every 1 sample (1e4 nanoseconds for 100 kHz)
    // Initialisation
    struct itimerspec timerSpec; //initialisation timer specifications (see parameters below)
    timerSpec.it_value.tv_nsec = pow(10, 9)/SAMPLE_RATE * SAMPLE_RATE /10; //one timer expiration for every sample
    timerSpec.it_value.tv_sec=0; //not used, here as reminder
    // The time interval after each expiration
    timerSpec.it_interval.tv_nsec = pow(10, 9)/SAMPLE_RATE;
    timerSpec.it_interval.tv_sec=0;


    //timer launch
    if (timerfd_settime(timerfd, 0, &timerSpec, NULL) == -1) {
        perror("timerfd_settime");
        close(timerfd);
        return 1;
    }

    //Start timer thread (multitask mandatory)
    pthread_t timer_thread;
    TimerThreadArgs args;
    args.timer = &timer;
    args.timerfd = timerfd;
    pthread_create(&timer_thread, NULL, timerThread, &args); //timerfd can be replaced by a struct regrouping all the arguments
    //counter = timerfd;


    OscillatorSet *allVoices[POLYPHONY_NUMBER];
    for(int i = 0; i < POLYPHONY_NUMBER; i++) {
        allVoices[i] = initialiseOscillator();
    }

    

    
    //test for one frequency : monophonic
    int currentPlayedNote = -19; // compared to A4
    allVoices[0]->frequency=440 * pow(2, (double)currentPlayedNote /12);

    /*
    allVoices[0]->osc1.volume = allVoices[0]->osc1.volume * envelop(allVoices[0]->osc1.volume, 1, 0, 0, 0, 0, LINEAR, timer, (int)SAMPLE_RATE);
    allVoices[0]->osc2.volume = allVoices[0]->osc2.volume * envelop(allVoices[0]->osc2.volume, 1, 0, 0, 0, 0, LINEAR, timer, (int)SAMPLE_RATE); 
    allVoices[0]->osc3.volume = allVoices[0]->osc3.volume * envelop(allVoices[0]->osc3.volume, 1, 0, 0, 0, 0, LINEAR, timer, (int)SAMPLE_RATE);  
    */


    //sound playback
    PaStream *stream;
    struct {
        OscillatorSet **allVoices;
        int *timer;
    } dataToStream;
    dataToStream.allVoices=allVoices;
    dataToStream.timer=&timer;
    Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, 256, audio_callback, &dataToStream);
    Pa_StartStream(stream);

    printf("osc1 frequency : %f Hz.", allVoices[0]->osc1.detuning+allVoices[0]->frequency);
    printf("osc1 frequency : %f Hz.", allVoices[0]->osc2.detuning+allVoices[0]->frequency);
    printf("osc1 frequency : %f Hz.", allVoices[0]->osc3.detuning+allVoices[0]->frequency);
    getchar();

    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();

     // thread leanup
    pthread_cancel(timer_thread);  // Stop timer thread
    close(timerfd);

    // Free allocated oscillators
    for(int i = 0; i < POLYPHONY_NUMBER; i++) {
        free(allVoices[i]);
    }

    return 0; 
}


static int audio_callback(const void *input, void *outputBuffer,
    unsigned long frameCount,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData) {

        struct {
            OscillatorSet **allVoices;
            int *timer;
        } *data;
        data = userData;
        float *out = (float*)outputBuffer;
            
        for (unsigned long i = 0; i < frameCount; i++) {
            out[i] = playOscillator(&((*data->allVoices)[0]));
            out[i] *= envelop(out[i], 50, 0, 0, 0, 0, 
                        LINEAR, *data->timer, (int)SAMPLE_RATE); 
        }    

        return paContinue;
}


// Timer thread function
void *timerThread(void *arg) {
    // to use 2 or more variables as arguments, replace by a struct
    TimerThreadArgs *args = (TimerThreadArgs *)arg;

    //poll setup
    struct pollfd pfd;
    pfd.fd = args->timerfd; //file descriptor of the poll is the same as the one for the timer
    pfd.events=POLLIN;
    uint64_t expirations;

    while (1) {
        poll(&pfd, 1, -1);  // Block until timer expires (1ms) --> -1 is the blocking parameter (see poll.h)
        read(args->timerfd, &expirations, sizeof(expirations));

        // Update all active envelopes
        for (int v = 0; v < POLYPHONY_NUMBER; v++) {
            *(args->timer) += 1;
            //printf("timer : %d \n", *args->timer);
        }
    }
    return NULL;
}
