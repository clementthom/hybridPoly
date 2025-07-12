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
    - [Data Structures](#data-structures)
    - [Additive Synthesis](#additive-synthesis-code)
    - [Subtractive Synthesis](#subtractive-synthesis-code)
    - [Sample Playback](#sample-playback-code)
    - [Envelope (ADSR)](#envelope-adsr-code)
    - [Synth Render Loop](#synth-render-loop-code)
    - [Audio Output Interface](#audio-output-interface)
    - [Main Entry Point Example](#main-entry-point-example)
8. [Recommended Next Steps](#recommended-next-steps)
9. [Further Resources](#further-resources)

---

## Overview & Requirements

- **Monochrome, ultra-lightweight GUI**
- **Touchscreen support**
- **Real-time sound synthesis: additive, subtractive, and sample playback**
- **Runs on Raspberry Pi (bare-metal or minimal Linux)**
- **Written in C**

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

- Generate rich waveform (saw, square, triangle).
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
  wavetable.h/.c       // Lookup tables for waveforms
  audio_output.h/.c    // Hardware audio output
  utils.h/.c           // Math helpers, etc.
  config.h             // Project-wide constants
```

---

## Example Code Structures

### Data Structures

```c name=synth.h
#pragma once
#include <stdint.h>

typedef enum {
    SYNTH_ADDITIVE,
    SYNTH_SUBTRACTIVE,
    SYNTH_SAMPLE
} SynthType;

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

    // Additive params
    int num_partials;
    float partial_freqs[16];
    float partial_amps[16];

    // Subtractive params
    int osc_type;           // 0=saw,1=square,2=tri
    float filter_cutoff;
    float filter_resonance;
    float osc_phase, filter_state[2];

    // Sample params
    const int16_t *sample_data;
    uint32_t sample_len;
    float sample_pos;
    float sample_rate;

    // Common
    int active;
} Voice;

#define MAX_VOICES 16

typedef struct {
    Voice voices[MAX_VOICES];
    int num_voices;
    float sample_rate;
} Synth;

void synth_init(Synth *synth, float sample_rate);
void synth_render(Synth *synth, float *buffer, int frames);
int  synth_note_on(Synth *synth, int midi_note, float velocity, SynthType type);
void synth_note_off(Synth *synth, int voice_idx);
```

---

### Additive Synthesis Code

```c name=additive.h
#pragma once
#include "synth.h"

float additive_render(Voice *voice, float t);
```

```c name=additive.c
#include "additive.h"
#include <math.h>

float additive_render(Voice *voice, float t) {
    float out = 0.0f;
    for (int i = 0; i < voice->num_partials; ++i) {
        out += voice->partial_amps[i] * sinf(2.0f * M_PI * voice->partial_freqs[i] * t);
    }
    return out;
}
```

---

### Subtractive Synthesis Code

```c name=subtractive.h
#pragma once
#include "synth.h"

float subtractive_render(Voice *voice, float t);
```

```c name=subtractive.c
#include "subtractive.h"
#include <math.h>

static float osc_wave(int type, float phase) {
    switch (type) {
        case 0: // Saw
            return 2.0f * (phase - floorf(phase + 0.5f));
        case 1: // Square
            return phase - floorf(phase) < 0.5f ? 1.0f : -1.0f;
        case 2: // Triangle
            return 2.0f * fabsf(2.0f * (phase - floorf(phase + 0.5f))) - 1.0f;
        default: return 0;
    }
}

static float one_pole_lp(float in, float *state, float cutoff, float sample_rate) {
    float rc = 1.0f / (2.0f * M_PI * cutoff);
    float alpha = 1.0f / (1.0f + rc * sample_rate);
    state[0] += alpha * (in - state[0]);
    return state[0];
}

float subtractive_render(Voice *voice, float t) {
    // osc_phase is between 0.0 and 1.0, incremented per sample
    voice->osc_phase += voice->base_freq / voice->sample_rate;
    if (voice->osc_phase >= 1.0f) voice->osc_phase -= 1.0f;

    float raw = osc_wave(voice->osc_type, voice->osc_phase);
    float filtered = one_pole_lp(raw, voice->filter_state, voice->filter_cutoff, voice->sample_rate);
    return filtered;
}
```

---

### Sample Playback Code

```c name=sample.h
#pragma once
#include "synth.h"

float sample_render(Voice *voice);
```

```c name=sample.c
#include "sample.h"

// Linear interpolation (for simple pitch shift)
static float interp(const int16_t *buf, int len, float pos) {
    int i = (int)pos;
    float frac = pos - i;
    if (i < 0 || i + 1 >= len) return 0.0f;
    return (1.0f - frac) * buf[i] + frac * buf[i+1];
}

float sample_render(Voice *voice) {
    if (voice->sample_pos >= voice->sample_len) {
        voice->active = 0; return 0.0f;
    }
    float out = interp(voice->sample_data, voice->sample_len, voice->sample_pos);
    voice->sample_pos += voice->base_freq / voice->sample_rate; // pitch shift
    return out / 32768.0f; // Normalize 16-bit PCM
}
```

---

### Envelope (ADSR) Code

```c name=envelope.h
#pragma once
#include "synth.h"

float envelope_process(Envelope *env, float dt, int note_on);
```

```c name=envelope.c
#include "envelope.h"

#define ENV_ATTACK 0
#define ENV_DECAY  1
#define ENV_SUSTAIN 2
#define ENV_RELEASE 3
#define ENV_OFF     4

float envelope_process(Envelope *env, float dt, int note_on) {
    switch (env->env_phase) {
        case ENV_ATTACK:
            env->env_level += dt / env->attack;
            if (env->env_level >= 1.0f) {
                env->env_level = 1.0f;
                env->env_phase = ENV_DECAY;
            }
            break;
        case ENV_DECAY:
            env->env_level -= dt * (1.0f - env->sustain) / env->decay;
            if (env->env_level <= env->sustain) {
                env->env_level = env->sustain;
                env->env_phase = ENV_SUSTAIN;
            }
            break;
        case ENV_SUSTAIN:
            // Hold
            break;
        case ENV_RELEASE:
            env->env_level -= dt * env->sustain / env->release;
            if (env->env_level <= 0.0f) {
                env->env_level = 0.0f;
                env->env_phase = ENV_OFF;
            }
            break;
        default:
            break;
    }
    return env->env_level;
}
```

---

### Synth Render Loop Code

```c name=synth.c
#include "synth.h"
#include "additive.h"
#include "subtractive.h"
#include "sample.h"
#include "envelope.h"
#include <string.h>
#include <math.h>

void synth_init(Synth *synth, float sample_rate) {
    memset(synth, 0, sizeof(Synth));
    synth->sample_rate = sample_rate;
}

void synth_render(Synth *synth, float *buffer, int frames) {
    memset(buffer, 0, sizeof(float) * frames);
    float dt = 1.0f / synth->sample_rate;

    for (int v = 0; v < MAX_VOICES; ++v) {
        Voice *voice = &synth->voices[v];
        if (!voice->active) continue;

        for (int i = 0; i < frames; ++i) {
            float t = (float)i * dt;
            float amp = envelope_process(&voice->amp_env, dt, 1); // 1=note-on
            float sample = 0.0f;
            switch (voice->type) {
                case SYNTH_ADDITIVE:   sample = additive_render(voice, t); break;
                case SYNTH_SUBTRACTIVE:sample = subtractive_render(voice, t); break;
                case SYNTH_SAMPLE:     sample = sample_render(voice); break;
            }
            buffer[i] += amp * sample * voice->velocity;
        }
    }
}

// Simple note allocation for demonstration
int synth_note_on(Synth *synth, int midi_note, float velocity, SynthType type) {
    for (int v = 0; v < MAX_VOICES; ++v) {
        Voice *voice = &synth->voices[v];
        if (!voice->active) {
            memset(voice, 0, sizeof(Voice));
            voice->type = type;
            voice->base_freq = 440.0f * powf(2.0f, (midi_note-69)/12.0f);
            voice->velocity = velocity;
            voice->active = 1;
            // Configure specific params...
            return v;
        }
    }
    return -1;
}

void synth_note_off(Synth *synth, int voice_idx) {
    if (voice_idx < 0 || voice_idx >= MAX_VOICES) return;
    synth->voices[voice_idx].active = 0;
}
```

---

### Audio Output Interface

For **bare-metal**, you need to implement this for your hardware (PWM or I2S). For **minimal Linux**, use ALSA.

```c name=audio_output.h
#pragma once
void audio_output_start(float sample_rate, void (*callback)(float *out, int nframes));
```

---

### Main Entry Point Example

```c name=main.c
#include "synth.h"
#include "audio_output.h"

Synth synth;

void audio_callback(float *buffer, int nframes) {
    synth_render(&synth, buffer, nframes);
}

int main(void) {
    synth_init(&synth, 48000.0f);
    audio_output_start(48000.0f, audio_callback);

    // Example: play a note
    synth_note_on(&synth, 60, 1.0f, SYNTH_ADDITIVE);
    while (1) {
        // Handle GUI/touch events, update synth params, etc.
    }
    return 0;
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