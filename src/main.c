#include <stdlib.h>
#include <stdio.h>
#include <portaudio.h>
#include <math.h>


#include "../include/main.h"
#include "../include/sound/oscillator.h"


#define SAMPLE_RATE 100000 // 100kHz 
#define TAU 6.28318530717958647692f  // 2 * pi



int main() {

    oscillator();
    return 0; 
}


