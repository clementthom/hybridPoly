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


#endif 