# Embedded Synthesizer Architecture Report

This document summarizes the approach to building an embedded synthesizer system in C, supporting **additive**, **subtractive**, and **sample playback** synthesis, suitable for an ultra-lightweight, touchscreen-compatible GUI (inspired by Synclavier 9600/Fairlight Series III) on a Raspberry Pi (bare-metal or minimal Linux).

---

## Table of Contents

1. [Overview & Requirements](#overview--requirements)
2. [Platform Choices](#platform-choices)
3. [GUI Library Options](#gui-library-options)
4. [Sound Generation Strategies](#sound-generation-strategies)
    - [Additive Synthesis](#additive-synthesis)
    - [Subtractive Synthesis](#subtractive-synthesis)
    - [Sample Playback](#sample-playback)
5. [System Architecture & Modules](#system-architecture--modules)
6. [Audio Output](#audio-output)
7. [Example Code Structures](#example-code-structures)
8. [Recommended Next Steps](#recommended-next-steps)
9. [Further Resources](#further-resources)

---

## Overview & Requirements

- **Monochrome, ultra-lightweight GUI**
- **Touchscreen support**
- **Real-time sound synthesis: additive, subtractive, and sample playback**
- **Runs on Raspberry Pi (bare-metal or minimal Linux)**
- **C language**

---

## Platform Choices

**A. Bare-Metal (No Linux)**
- Ultimate control and performance
- You must handle display, touchscreen, and audio drivers yourself

**B. Minimal Linux**
- Slightly higher overhead, but easier access to drivers
- Use stripped-down userland (e.g., with Buildroot)

---

## GUI Library Options

- **[LVGL](https://lvgl.io/):** Highly modular, supports monochrome, C, touchscreen, bare-metal and RTOS.
- **[uGFX](https://ugfx.io/):** Lightweight, C, embedded, touchscreen, monochrome.
- **[µGUI](https://github.com/achimdoebler/UGUI):** Tiny, C, monochrome, touchscreen via callbacks.

---

## Sound Generation Strategies

### Additive Synthesis

- Sum multiple sine waves (partials) per voice.
- Each voice: frequency, amplitude, phase per partial.
- Formula: `sample = Σ (amplitude_n * sin(2π * freq_n * t + phase_n))`

### Subtractive Synthesis

- Generate rich waveform (saw, square).
- Process through digital filters (e.g., low-pass, resonant).
- Apply envelopes (ADSR) to amplitude/filter.

### Sample Playback

- Store and play back sampled PCM data.
- Pitch-shifting via interpolation.
- Loop points, simple envelope shaping.

---

## System Architecture & Modules

**Recommended File Structure:**
```
src/
  main.c               // Entry point, main loop, audio callback
  synth.h/.c           // Synthesis engine, voice handling, render loop
  additive.h/.c        // Additive synth code
  subtractive.h/.c     // Subtractive synth code
  sample.h/.c          // Sample playback code
  envelope.h/.c        // ADSR/envelope code
  audio_output.h/.c    // Hardware audio output
  utils.h/.c           // Math helpers, etc.
  config.h             // Project-wide constants
```

**Key Data Structures:**
```c
typedef enum { SYNTH_ADDITIVE, SYNTH_SUBTRACTIVE, SYNTH_SAMPLE } SynthType;

typedef struct {
    float attack, decay, sustain, release;
    float env_level, env_pos;
    int   env_phase;
} Envelope;

typedef struct {
    SynthType type;
    float base_freq;
    float velocity;
    Envelope amp_env;
    Envelope filter_env;
    // Synthesis-specific params...
    // Additive: partials
    // Subtractive: osc/filter state
    // Sample: playback state
    int active;
} Voice;

#define MAX_VOICES 16

typedef struct {
    Voice voices[MAX_VOICES];
    int num_voices;
    float sample_rate;
} Synth;
```

---

## Audio Output

- **Bare-metal:** Implement minimal audio driver (PWM or I2S). See [Circle](https://github.com/rsta2/circle) for reference.
- **Minimal Linux:** Use ALSA (libasound), or write directly to `/dev/dsp` if available.

**Basic Interface:**
```c
void audio_output_start(float sample_rate, void (*callback)(float *out, int nframes));
```

---

## Example Code Structures

**Additive Synthesis:**
```c
float additive_render(Voice *voice, float t) {
    float out = 0.0f;
    for (int i = 0; i < voice->num_partials; ++i) {
        out += voice->partial_amps[i] * sinf(2.0f * M_PI * voice->partial_freqs[i] * t);
    }
    return out;
}
```

**Subtractive Synthesis:**
- Oscillators (saw, square, triangle)
- Simple 1-pole filter:
```c
float one_pole_lp(float in, float *state, float cutoff, float sample_rate) {
    float rc = 1.0f / (2.0f * M_PI * cutoff);
    float alpha = 1.0f / (1.0f + rc * sample_rate);
    state[0] += alpha * (in - state[0]);
    return state[0];
}
```

**Sample Playback:**
```c
float interp(const int16_t *buf, int len, float pos) {
    int i = (int)pos;
    float frac = pos - i;
    if (i < 0 || i+1 >= len) return 0.0f;
    return (1.0f - frac) * buf[i] + frac * buf[i+1];
}
```

**Envelope:**
```c
float envelope_process(Envelope *env, float dt, int note_on) {
    // Implement ADSR logic for each envelope phase...
}
```

**Synth Render Loop:**
```c
void synth_render(Synth *synth, float *buffer, int frames) {
    memset(buffer, 0, sizeof(float) * frames);
    // For each voice, for each frame, sum synthesis output into buffer
}
```

**Main Example:**
```c
void audio_callback(float *buffer, int nframes) {
    synth_render(&synth, buffer, nframes);
}

int main(void) {
    synth_init(&synth, 48000.0f);
    audio_output_start(48000.0f, audio_callback);
    // Handle UI/events...
}
```

---

## Recommended Next Steps

1. **Select display + touchscreen hardware for Pi.**
2. **Choose platform:** bare-metal (Ultibo, Circle) or minimal Linux (Buildroot).
3. **Set up toolchain:** arm-none-eabi-gcc for bare-metal; GCC/cross for Linux.
4. **Integrate GUI library:** LVGL/uGFX/µGUI.
5. **Write/port minimal audio output code.**
6. **Implement synthesis engines per above.**
7. **Design GUI for parameter editing.**
8. **Test, optimize, and profile for real-time performance.**

---

## Further Resources

- [LVGL Docs (Monochrome)](https://docs.lvgl.io/latest/en/html/get-started/monochrome.html)
- [Ultibo bare-metal Pi framework](https://ultibo.org/)
- [Circle bare-metal Pi C++ framework](https://github.com/rsta2/circle)
- [TinySoundFont](https://github.com/schellingb/TinySoundFont)
- [Music DSP Archive](https://musicdsp.org/)
- [Bare-metal Pi audio example](https://github.com/rsta2/circle/tree/master/addons/sound)

---

**For more detailed code, reference implementations, or specific questions on any part, consult this document or reach out for additional help.**