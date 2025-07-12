# Real-Time Sound Generation in C on Solus Linux  
**A Guide for Synth Engine Prototyping**

---

## Table of Contents

1. Introduction
2. Concepts: Real-Time Audio on Linux
3. Choosing a Library for Audio Output
4. Installing Prerequisites on Solus
5. Setting Up a Basic Project Structure
6. Writing a Simple Real-Time Sound Program in C
7. Example: Generating a Sine Wave in Real Time
8. Example: Polyphonic Synth (Multiple Waves Simultaneously)
9. Troubleshooting and Tips
10. References and Further Reading

---

## 1. Introduction

To prototype your synth’s sound engine on your computer before porting to Raspberry Pi, you need to generate and hear audio in real time. This guide will teach you how to do this on Solus Linux in C, using a cross-platform library (PortAudio) and provide example code for generating single and multiple simultaneous waveforms.

---

## 2. Concepts: Real-Time Audio on Linux

- **Real-Time Audio:** Sound is generated and sent to the audio card continuously ("live"), with very low latency.
- **Callback Model:** Your program provides a function that fills audio buffers with samples (for example, 512 samples at a time).
- **Sample Format:** Most common is 16-bit or 32-bit floating-point, at 44100 or 48000 Hz.
- **Channels:** Mono (1) or stereo (2).

---

## 3. Choosing a Library for Audio Output

For C on Linux, the most beginner-friendly and portable option is **PortAudio**.  
- **Why PortAudio?**
  - Cross-platform (Linux, Mac, Windows)
  - Well-documented, open source
  - Used in many synths and DAWs

Alternatives: ALSA (Linux-only, lower-level), RtAudio (good alternative, similar API).

---

## 4. Installing Prerequisites on Solus

**Install PortAudio development files:**

```bash
sudo eopkg install portaudio-devel
```

**Install GCC or Clang if not already present:**

```bash
sudo eopkg install gcc clang
```

**(Optional) For advanced plotting/debugging:**  
- Audacity for viewing generated .wav files (`sudo eopkg install audacity`)

---

## 5. Setting Up a Basic Project Structure

```bash
mkdir synth_realtime
cd synth_realtime
touch main.c
```

**Project directory:**
```
synth_realtime/
  main.c
  Makefile      # (optional, for easier building)
```

**Sample Makefile:**
```makefile
CC=gcc
CFLAGS=-Wall -O2
LIBS=-lportaudio -lm

all: main
main: main.c
	$(CC) $(CFLAGS) -o main main.c $(LIBS)
clean:
	rm -f main
```

---

## 6. Writing a Simple Real-Time Sound Program in C

### 6.1. Basic PortAudio Setup

1. **Initialize PortAudio**
2. **Open an audio stream**
3. **Define a callback function to fill audio buffer**
4. **Start the stream and play sound**
5. **Cleanup on exit**

### 6.2. Audio Callback Function

PortAudio will call your function like this:

```c
static int audio_callback(const void *input, void *output,
                         unsigned long frameCount,
                         const PaStreamCallbackTimeInfo* timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void *userData) {
    float *out = (float*)output;
    // Fill 'out' with 'frameCount' samples (interleaved if stereo)
    return paContinue; // or paComplete to stop
}
```

---

## 7. Example: Generating a Sine Wave in Real Time

```c name=main.c
#include <stdio.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define TAU 6.283185307179586476925286766559

typedef struct {
    float phase;
    float freq;
} SineOsc;

static int audio_callback(const void *input, void *output,
                         unsigned long frameCount,
                         const PaStreamCallbackTimeInfo* timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void *userData) {
    SineOsc *osc = (SineOsc*)userData;
    float *out = (float*)output;
    for (unsigned long i = 0; i < frameCount; i++) {
        out[i] = 0.2f * sinf(osc->phase); // 0.2 = volume
        osc->phase += TAU * osc->freq / SAMPLE_RATE;
        if (osc->phase > TAU) osc->phase -= TAU;
    }
    return paContinue;
}

int main() {
    Pa_Initialize();
    SineOsc osc = {0};
    osc.freq = 440.0f; // A4

    PaStream *stream;
    Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, 256, audio_callback, &osc);
    Pa_StartStream(stream);

    printf("Playing 440 Hz sine wave. Press Enter to stop.\n");
    getchar();

    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();
    return 0;
}
```

**Build and run:**
```bash
make
./main
```
You should hear a continuous 440 Hz tone.

---

## 8. Example: Polyphonic Synth (Multiple Waves Simultaneously)

Below is code for a simple two-oscillator polyphonic synth (sine and square wave).

```c name=main.c
#include <stdio.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define TAU 6.283185307179586476925286766559

typedef struct {
    float phase;
    float freq;
    float (*func)(float phase);
} Osc;

float sine_wave(float phase) {
    return sinf(phase);
}
float square_wave(float phase) {
    return phase < M_PI ? 1.0f : -1.0f;
}

typedef struct {
    Osc oscs[2];
} PolySynth;

static int audio_callback(const void *input, void *output,
                         unsigned long frameCount,
                         const PaStreamCallbackTimeInfo* timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void *userData) {
    PolySynth *synth = (PolySynth*)userData;
    float *out = (float*)output;
    for (unsigned long i = 0; i < frameCount; i++) {
        float sample = 0.0f;
        // Sum both oscillators
        for (int v = 0; v < 2; v++) {
            sample += 0.2f * synth->oscs[v].func(synth->oscs[v].phase);
            synth->oscs[v].phase += TAU * synth->oscs[v].freq / SAMPLE_RATE;
            if (synth->oscs[v].phase > TAU) synth->oscs[v].phase -= TAU;
        }
        out[i] = sample / 2.0f; // average to avoid clipping
    }
    return paContinue;
}

int main() {
    Pa_Initialize();
    PolySynth synth = {0};
    synth.oscs[0].freq = 440.0f;
    synth.oscs[0].func = sine_wave;
    synth.oscs[1].freq = 550.0f;
    synth.oscs[1].func = square_wave;

    PaStream *stream;
    Pa_OpenDefaultStream(&stream, 0, 1, paFloat32, SAMPLE_RATE, 256, audio_callback, &synth);
    Pa_StartStream(stream);

    printf("Playing two voices (sine and square). Press Enter to stop.\n");
    getchar();

    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();
    return 0;
}
```

- Try editing `synth.oscs[0].freq` and `synth.oscs[1].freq` for chords or intervals.
- Add more oscillators by increasing the size of `oscs` and updating the callback.

---

## 9. Troubleshooting and Tips

- **No sound:** Check your system volume, audio output selection, and that PortAudio installed correctly.
- **Choppy or distorted sound:** Try increasing buffer size (e.g., 512 or 1024 in `Pa_OpenDefaultStream`). Check CPU load.
- **Clipping:** Average or scale down summed signals.
- **Multi-channel (stereo):** Use `out[i*2]`, `out[i*2+1]` for left/right.

---

## 10. References and Further Reading

- [PortAudio Documentation](http://portaudio.com/docs/)
- [PortAudio C API Examples](http://files.portaudio.com/docs/v19-doxydocs/paex__sine_8c-example.html)
- [Solus Linux PortAudio Package](https://dev.getsol.us/source/portaudio/)
- [Audio Programming Book (MIT)](https://mitpress.mit.edu/9780262014465/the-audio-programming-book/)
- [Sound Synthesis in C (Paul Batchelor’s Soundpipe)](https://paulbatchelor.github.io/proj/soundpipe.html)
- [Learn how digital oscillators work (DSP guide)](https://www.dspguide.com/ch20/5.htm)

---

## **Next Steps**

- Implement envelopes, filters, or basic MIDI handling in your PC testbed.
- Once your code works and sounds good, port the core logic to your Raspberry Pi bare-metal or Linux project, adapting audio output as needed.

---