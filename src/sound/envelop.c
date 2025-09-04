#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

#include "../../include/sound/envelop.h"

float envelop(float input, float aCommand, float hCommand, float dCommand, float sCommand, float rCommand, 
    enum envelopType envelopType, int timer, int sampleRate) {

    float output = input;
    float secondsPassed = (float)timer/ (float)sampleRate;

    if(secondsPassed/100 < aCommand && input < 1) {
        output = attack(input, aCommand, envelopType, secondsPassed);
    }
    else if(secondsPassed/100 < hCommand+aCommand && secondsPassed/100 < hCommand+aCommand+dCommand) {
        return output;
    }

    return output;
}

float attack(float input, float aCommand, enum envelopType envelopType, float secondsPassed) {
    float amp = (secondsPassed*100/(aCommand));
    if(envelopType == LINEAR && amp < 1) {
        printf("attack : %f\n", amp);
        return input * amp ;
    }
    return input;
}