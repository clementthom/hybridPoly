#ifndef ENVELOP_H
#define ENVELOP_H

//enums

enum envelopType {
    LINEAR,
    EXPONENTIAL
};


//structs

typedef struct {
    
    float attack;
    float hold;
    float decay;
    float sustain;
    float release;

    enum envelopType envelopType;  

}Envelop;

//function declarations 

float envelop(float input, float aCommand, float hCommand, float dCommand, float sCommand, float rCommand, 
    enum envelopType envelopType, int timer, int sampleRate); 

float attack(float input, float aCommand, enum envelopType envelopType, float secondsPassed);


#endif 