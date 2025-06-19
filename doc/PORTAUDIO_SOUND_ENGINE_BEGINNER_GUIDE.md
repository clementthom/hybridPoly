# Beginner’s Guide to Creating a Sound Engine in C with PortAudio  
*For Real-Time Synth and Audio Programming on Linux (Solus)*

---

## Table of Contents

1. Introduction: Why Use PortAudio?
2. PortAudio Concepts and Architecture
   - Streams, Buffers, Audio Callbacks
   - Sample Formats and Rates
   - Channels (Mono, Stereo, etc.)
3. Installing and Setting Up PortAudio on Solus Linux
4. Creating a Basic Project Structure
5. Your First Sound: Hello, Sine Wave!
   - Step-by-Step Explanation
   - Building and Running
6. Polyphony and Multiple Oscillators
7. Generating Different Waveforms (Sine, Saw, Square, etc.)
8. Buffer Handling, Clipping, and Signal Scaling
9. Handling Note Events (e.g. MIDI-style)
10. Troubleshooting Common PortAudio Problems
11. Useful Utilities (WAV file output, Debugging)
12. References and Further Reading

---

## 1. Introduction: Why Use PortAudio?

PortAudio is a free, cross-platform, open-source audio I/O library written in C.  
- **Real-time sound:** Generate and process audio on-the-fly.
- **Cross-platform:** Runs on Linux, Windows, macOS.
- **Low-level but easy to use:** Ideal for learning sound engine fundamentals.

You’ll use PortAudio to write the real-time audio code for your synth engine, and port this to the Raspberry Pi later.

---

## 2. PortAudio Concepts and Architecture

### 2.1. **Streams**
- The main object: an open connection to an audio device (your speakers).
- You “open” a stream, process/generate audio, and “close” it.

### 2.2. **Audio Buffers**
- Audio is sent in small chunks (buffers), not one sample at a time.
- Buffer size: usually 64–1024 samples (latency vs. CPU tradeoff).

### 2.3. **Audio Callbacks**
- You provide a function. PortAudio calls it when it needs more audio data.
- The callback fills the buffer with new samples.

### 2.4. **Sample Formats and Rates**
- Most common: 32-bit float (`paFloat32`), 44,100 or 48,000 Hz.

### 2.5. **Channels**
- Mono (1), stereo (2), or more.
- Stereo: samples are interleaved (left, right, left, right, ...).

---

## 3. Installing and Setting Up PortAudio on Solus Linux

```bash
sudo eopkg install portaudio-devel
```

**For compiling/linking:**
- Add `-lportaudio` to your gcc/clang command.
- E.g., `gcc -o myprog myprog.c -lportaudio -lm`

---

## 4. Creating a Basic Project Structure

```bash
mkdir synth_portaudio
cd synth_portaudio
touch main.c
```

**Optional Makefile:**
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

## 5. Your First Sound: Hello, Sine Wave!

### 5.1. **Code Explanation**

- **Step 1:** Initialize PortAudio.
- **Step 2:** Define a callback function that fills the buffer with sine wave data.
- **Step 3:** Open a stream with this callback.
- **Step 4:** Start the stream.
- **Step 5:** Wait (e.g., for user input), then close and clean up.

### 5.2. **Hello Sine Wave Example**

```c name=main.c
#include <stdio.h>
#include <math.h>
#include <portaudio.h>

#define SAMPLE_RATE 44100
#define TAU 6.28318530717958647692f  // 2 * pi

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
        out[i] = 0.2f * sinf(osc->phase); // 0.2 = volume scaling
        osc->phase += TAU * osc->freq / SAMPLE_RATE;
        if (osc->phase >= TAU) osc->phase -= TAU;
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

### 5.3. **Build and Run**

```bash
make
./main
```

---

## 6. Polyphony and Multiple Oscillators

You can extend your callback to mix several voices for chords or polyphony.

**Example: Two Sine Waves, Play a Fifth**

```c name=polyphony.c
typedef struct {
    float phase[2];
    float freq[2];
} PolyOsc;

static int audio_callback(const void *input, void *output,
                         unsigned long frameCount,
                         const PaStreamCallbackTimeInfo* timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void *userData) {
    PolyOsc *osc = (PolyOsc*)userData;
    float *out = (float*)output;
    for (unsigned long i = 0; i < frameCount; i++) {
        float sample = 0.2f * sinf(osc->phase[0]) + 0.2f * sinf(osc->phase[1]);
        out[i] = sample / 2.0f; // prevent clipping
        for (int v = 0; v < 2; v++) {
            osc->phase[v] += TAU * osc->freq[v] / SAMPLE_RATE;
            if (osc->phase[v] >= TAU) osc->phase[v] -= TAU;
        }
    }
    return paContinue;
}
```

In `main()`, set `osc.freq[0]=440.0f; osc.freq[1]=660.0f;`.

---

## 7. Generating Different Waveforms

**Sine:** `sinf(phase)`

**Sawtooth:** `2.0f * (phase/TWO_PI - floorf(phase/TWO_PI + 0.5f))`

**Square:** `(phase < M_PI ? 1.0f : -1.0f)`

**Triangle:** `2.0f * fabsf(2.0f * (phase/TWO_PI - floorf(phase/TWO_PI + 0.5f))) - 1.0f`

**Example: Switching Waveforms**

```c
float osc_wave(float phase, int type) {
    switch(type) {
        case 0: return sinf(phase);
        case 1: return (phase < M_PI ? 1.0f : -1.0f);
        // Add more cases for triangle, saw, etc.
        default: return 0.0f;
    }
}
```

---

## 8. Buffer Handling, Clipping, and Signal Scaling

- Always scale mixed signals to avoid exceeding [-1.0, 1.0].
- For N voices: divide sum by N, or use a limiter.
- For stereo: interleave samples (L,R,L,R,...).

---

## 9. Handling Note Events (MIDI-style)

- For prototyping, trigger notes in code or from keyboard input.
- For real MIDI: Use [RtMidi](https://github.com/thestk/rtmidi) or ALSA MIDI later.

**Example: Trigger a note every second**
```c
if (frameCount % SAMPLE_RATE == 0) osc.freq = new_freq;
```

---

## 10. Troubleshooting Common PortAudio Problems

- **No sound:** Check your audio device, volume, and that PortAudio is installed.
- **Crackling or dropouts:** Increase buffer size (e.g., 512 or 1024).
- **Compile errors:** Check header paths, link with `-lportaudio -lm`.
- **Multiple streams:** Only open one stream per output device for simplicity.

---

## 11. Useful Utilities

- **Write to WAV for debugging:** 
  - Use `libsndfile` or write your own minimal WAV header.
- **Print buffer values:** Debug NaNs, silence, or clipping.
- **Use Audacity to visualize output.**

---

## 12. References and Further Reading

- [PortAudio API Docs](http://files.portaudio.com/docs/v19-doxydocs/)
- [PortAudio Sine Example](http://files.portaudio.com/docs/v19-doxydocs/paex__sine_8c-example.html)
- [Audio Programming Book (MIT)](https://mitpress.mit.edu/9780262014465/the-audio-programming-book/)
- [DSP Guide: Synthesizing Audio](https://www.dspguide.com/ch20/5.htm)
- [PortAudio on Solus](https://dev.getsol.us/source/portaudio/)

---

## **Appendix: Advanced Example — Stereo, Polyphonic Synth**

```c name=advanced_polyphonic.c
#define NUM_VOICES 8

typedef struct {
    float phase[NUM_VOICES];
    float freq[NUM_VOICES];
    int active[NUM_VOICES];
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
        int n = 0;
        for (int v = 0; v < NUM_VOICES; v++) {
            if (synth->active[v]) {
                sample += 0.2f * sinf(synth->phase[v]);
                synth->phase[v] += TAU * synth->freq[v] / SAMPLE_RATE;
                if (synth->phase[v] >= TAU) synth->phase[v] -= TAU;
                n++;
            }
        }
        out[i] = n ? sample / n : 0.0f;
    }
    return paContinue;
}
```
- Activate/deactivate voices by setting `synth->active[v]` and assigning frequencies.

---

**Now you’re ready to prototype your synth’s sound engine in C with PortAudio!**