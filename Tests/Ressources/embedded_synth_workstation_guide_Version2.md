# Comprehensive Guide: Building a Complete Embedded Synth Workstation in C  
**For Raspberry Pi (bare-metal or minimal Linux), with Monochrome Touchscreen GUI**

---

## Table of Contents

1. [Introduction: Vision & Scope](#introduction-vision--scope)
2. [System Requirements & Design Philosophy](#system-requirements--design-philosophy)
3. [Platform and Hardware Selection](#platform-and-hardware-selection)
    - [A. Raspberry Pi Model](#a-raspberry-pi-model)
    - [B. Display and Touchscreen](#b-display-and-touchscreen)
    - [C. Audio Output Options](#c-audio-output-options)
    - [D. Storage and Connectivity](#d-storage-and-connectivity)
4. [Operating System Strategy](#operating-system-strategy)
    - [A. Bare-Metal](#a-bare-metal)
    - [B. Minimal Linux](#b-minimal-linux)
    - [C. RTOS (optional)](#c-rtos-optional)
5. [Development Environment & Toolchain](#development-environment--toolchain)
    - [Cross-Compilation](#cross-compilation)
    - [Flashing and Debugging](#flashing-and-debugging)
6. [GUI: Monochrome Touchscreen Interface](#gui-monochrome-touchscreen-interface)
    - [A. Library Choices](#a-library-choices)
    - [B. Touchscreen Integration](#b-touchscreen-integration)
    - [C. GUI Design Principles](#c-gui-design-principles)
    - [D. Example GUI Architecture](#d-example-gui-architecture)
7. [Audio Engine Architecture](#audio-engine-architecture)
    - [A. Voice Management](#a-voice-management)
    - [B. Synthesis Engines](#b-synthesis-engines)
        - [1. Additive Synthesis](#1-additive-synthesis)
        - [2. Subtractive Synthesis](#2-subtractive-synthesis)
        - [3. FM Synthesis](#3-fm-synthesis)
        - [4. Sample Playback](#4-sample-playback)
        - [5. Filtering (IIR, Biquad, State-Variable, etc.)](#5-filtering-iir-biquad-state-variable-etc)
        - [6. FFT Processing and Spectral Effects](#6-fft-processing-and-spectral-effects)
    - [C. Modulation Matrix & Routing](#c-modulation-matrix--routing)
    - [D. Effects Processing](#d-effects-processing)
    - [E. Audio Output & Real-Time Constraints](#e-audio-output--real-time-constraints)
8. [File and Project Structure](#file-and-project-structure)
9. [Real-Time MIDI and Sequencing](#real-time-midi-and-sequencing)
10. [Persistence: Patch Management and Storage](#persistence-patch-management-and-storage)
11. [Optimization Tips](#optimization-tips)
12. [Testing and Debugging](#testing-and-debugging)
13. [Appendix: Detailed Code and DSP Implementations](#appendix-detailed-code-and-dsp-implementations)
    - [A. Example Data Structures](#a-example-data-structures)
    - [B. Additive Synthesis Code Snippets](#b-additive-synthesis-code-snippets)
    - [C. Subtractive Synthesis Code Snippets](#c-subtractive-synthesis-code-snippets)
    - [D. FM Synthesis Implementation](#d-fm-synthesis-implementation)
    - [E. Sample Playback and Interpolation](#e-sample-playback-and-interpolation)
    - [F. Filtering Algorithms](#f-filtering-algorithms)
    - [G. FFT and Spectral Processing](#g-fft-and-spectral-processing)
    - [H. Envelope Generators](#h-envelope-generators)
    - [I. Audio Output (PWM/I2S)](#i-audio-output-pwmi2s)
    - [J. Modulation Matrix Example](#j-modulation-matrix-example)
    - [K. GUI Skeleton in LVGL](#k-gui-skeleton-in-lvgl)
    - [L. Project Makefile Example](#l-project-makefile-example)
14. [Further Resources & Recommended Reading](#further-resources--recommended-reading)
15. [Conclusion & Advice](#conclusion--advice)

---

## Introduction: Vision & Scope

This guide aims to empower you to build a **complete standalone audio workstation** on Raspberry Pi, capable of:
- Additive, subtractive, FM synthesis, and sample playback
- Filtering (IIR, biquad, state-variable, etc.)
- FFT-based analysis and spectral effects
- Real-time, polyphonic voice management
- Touchscreen monochrome graphical interface (in the style of classic Synclavier/Fairlight)
- Patch storage, sequencing, and real-time control

**You will build every layer:** from real-time audio rendering in C to the GUI and storage, with performance and minimalism in mind.

---

## System Requirements & Design Philosophy

- **Performance:** Real-time audio (low latency, no glitches)
- **Minimalism:** Lightweight, boot-to-music in seconds
- **Modularity:** Each synth engine and effect as a module
- **Transparency:** Easy to test, debug, and expand
- **Portability:** C code, minimal libraries, cross-platform potential

---

## Platform and Hardware Selection

### A. Raspberry Pi Model

- **Pi Zero 2 W:** Ultra-cheap, compact, less RAM, sufficient for basic polyphony
- **Pi 3/4:** More RAM, faster CPU, ideal for higher polyphony, FFT, and large samples
- **Audio output:** Most Pis have basic PWM audio, but quality improves with I2S DACs or USB audio interfaces

### B. Display and Touchscreen

- **Monochrome LCD or OLED:** SPI/I2C, e.g., ST7565, SSD1306, ILI9341 (with only black/white mode)
- **Larger DPI or HDMI screens:** For more complex GUIs (with resistive/capacitive touch overlays)
- **Touch controller:** XPT2046 (SPI), FT6206 (I2C), or similar

### C. Audio Output Options

- **PWM audio:** Built-in, simple, limited fidelity
- **I2S DAC:** Best for fidelity (PCM5102, WM8731, etc.), requires wiring and driver support
- **USB audio:** Works out-of-the-box with Linux, not bare-metal

### D. Storage and Connectivity

- **SD card:** For system, patches, and samples
- **USB or Wi-Fi:** For file transfer, MIDI, or remote control (optional)

---

## Operating System Strategy

### A. Bare-Metal

- **No OS kernel:** Fastest boot, minimal overhead
- **You must code all drivers:** Display, touch, audio, storage
- **Frameworks:** [Ultibo](https://ultibo.org/), [Circle](https://github.com/rsta2/circle)
- **Recommended for maximal performance/minimalism**

### B. Minimal Linux

- **Tiny kernel and userland:** Built with [Buildroot](https://buildroot.org/) or [Yocto](https://www.yoctoproject.org/)
- **Standard drivers:** For display, touch, audio, file I/O, etc.
- **Faster to prototype, slightly more overhead**

### C. RTOS (optional)

- **FreeRTOS, Zephyr:** Useful for preemptive scheduling, but not required for most synths

---

## Development Environment & Toolchain

### Cross-Compilation

- **Toolchain:** `arm-none-eabi-gcc` (bare-metal), or `arm-linux-gnueabihf-gcc` (Linux)
- **CMake or Makefiles** for project builds
- **Debugging:** UART, JTAG, or USB-serial for remote logs

### Flashing and Debugging

- **SD card images:** For Pi
- **Direct upload:** For rapid prototyping, use NFS or SSH (Linux)
- **Emulators:** QEMU for initial logic testing (not real-time audio)

---

## GUI: Monochrome Touchscreen Interface

### A. Library Choices

- **LVGL:** Highly customizable, supports monochrome, modular (recommended)
- **uGFX:** Lightweight, C, monochrome
- **µGUI:** Minimalist, for ultra-small displays

### B. Touchscreen Integration

- **Bare-metal:** Implement touch driver for your controller, map to screen coordinates
- **Linux:** Use `/dev/input` events (evdev, tslib)

### C. GUI Design Principles

- **Clarity:** Large, readable fonts and buttons
- **Minimal color:** Black, white, dithering for depth
- **Direct manipulation:** Parameter knobs, sliders, XY pads
- **Hierarchical menus:** Synth engine selection, patch management, settings

### D. Example GUI Architecture

- **Main Screen:** Engine selection, patch load/save, performance view
- **Parameter Pages:** Each engine has its own page with all editable params
- **Mixer Page:** Per-voice levels, panning, effects
- **Modulation Matrix Page:** Source/destination mapping
- **Spectral/Scope Page:** For FFT visualization

---

## Audio Engine Architecture

### A. Voice Management

- **Voice struct:** Holds all state for one note (engine, params, envelopes, active status)
- **Voice pool:** Fixed-size array for polyphony (e.g., 16–64 voices)
- **Voice allocation:** Priority/stealing when polyphony exceeded

### B. Synthesis Engines

#### 1. Additive Synthesis

- **Oscillator bank:** Each voice has N sine oscillators (partials)
- **Phase accumulator:** For each partial
- **Amplitude envelope:** Per partial or shared

#### 2. Subtractive Synthesis

- **Oscillator:** Saw, square, triangle, noise
- **Filter:** Digital low-pass, high-pass, band-pass, multimode (see Filtering)
- **Envelope:** For amp, filter cutoff, pitch, etc.

#### 3. FM Synthesis

- **Operators:** Each voice has M operators (sine oscillators)
- **Modulation matrix:** Defines how operators modulate each other (algorithms)
- **Feedback and envelopes:** Flexible, as in DX7

#### 4. Sample Playback

- **PCM buffer:** Stores samples (16-bit, mono/stereo)
- **Playback engine:** Handles position, pitch, looping, envelopes
- **Streaming:** For large samples

#### 5. Filtering (IIR, Biquad, State-Variable, etc.)

- **IIR:** Simple one-pole/one-zero filters
- **Biquad:** 2nd-order, for precise control
- **State-variable:** Multimode, resonant
- **Parameter modulation:** Real-time control from envelopes, LFOs

#### 6. FFT Processing and Spectral Effects

- **FFT analysis:** Real-time spectrum, for visualization or effects (vocoding, spectral morph)
- **IFFT:** For resynthesis or phase vocoder effects
- **Windowing and overlap-add:** For real-time processing

### C. Modulation Matrix & Routing

- **Sources:** LFOs, envelopes, velocity, aftertouch, macros, MIDI CC
- **Destinations:** Any parameter (pitch, cutoff, pan, etc.)
- **Matrix structure:** Table or linked list, evaluated each audio block

### D. Effects Processing

- **Per-voice:** Distortion, bitcrush, chorus
- **Master:** Reverb, delay, EQ, compressor

### E. Audio Output & Real-Time Constraints

- **Audio buffer:** Double-buffered for glitch-free playback
- **ISR (bare-metal):** Interrupt-driven buffer handling
- **ALSA (Linux):** Use low-level PCM interface

---

## File and Project Structure

```
src/
  main.c                 // Entry point
  gui/                   // Monochrome GUI code (LVGL, etc.)
  audio/
    synth.c,h            // Core audio engine
    additive.c,h         // Additive synthesis engine
    subtractive.c,h      // Subtractive synthesis
    fm.c,h               // FM synthesis
    sample.c,h           // Sample playback
    filter.c,h           // Filters (IIR, biquad, SVF)
    fft.c,h              // FFT/IFFT processing
    envelope.c,h         // ADSR/LFOs
    modulation.c,h       // Modulation matrix
    effects.c,h          // FX: delay, reverb, etc.
    audio_output.c,h     // Output (PWM, I2S, ALSA)
  midi/
    midi.c,h             // MIDI parser, sequencer
  storage/
    filesys.c,h          // Patch/sample management
  utils/
    math.c,h             // Math helpers
    tables.c,h           // Lookup tables (sine, exp, etc.)
  include/
    config.h             // Global config
  Makefile
  README.md
```

---

## Real-Time MIDI and Sequencing

- **MIDI In/Out:** For external keyboards, controllers
- **Sequencer:** For step sequencing, pattern playback, real-time recording
- **Clock sync:** Internal and external (MIDI clock, tap tempo)

---

## Persistence: Patch Management and Storage

- **Patch structure:** All synth params, stored as binary or JSON
- **Sample storage:** On SD card, loaded into RAM as needed
- **File I/O:** Implemented using FatFs (bare-metal) or POSIX (Linux)

---

## Optimization Tips

- **Fixed-point math:** For older Pis or performance-critical code
- **Lookup tables:** For sine, exp, log, etc.
- **Block processing:** Process several samples per loop for cache efficiency
- **Zero-delay feedback filters:** For high-quality resonance

---

## Testing and Debugging

- **Unit tests:** For DSP algorithms (run on PC with same code)
- **Debug logging:** UART or on-screen overlay
- **Profiling:** Time-critical sections, CPU load meters
- **Audio analysis:** Output to file for inspection in DAW

---

## Appendix: Detailed Code and DSP Implementations

### A. Example Data Structures

```c name=synth_types.h
typedef enum { SYNTH_ADD, SYNTH_SUB, SYNTH_FM, SYNTH_SAMPLE } SynthType;

typedef struct {
    float attack, decay, sustain, release;
    float env_level, env_pos;
    int   env_phase;
} Envelope;

typedef struct {
    SynthType type;
    float base_freq;
    float velocity;
    Envelope amp_env, filter_env, pitch_env;
    // Additive
    int num_partials;
    float partial_freqs[32], partial_amps[32];
    // Subtractive
    int osc_type;
    float filter_cutoff, filter_resonance, osc_phase, filter_state[2];
    // FM
    int num_ops;
    float op_freq[6], op_ratio[6], op_level[6], op_phase[6];
    int fm_algo;
    // Sample
    const int16_t *sample_data;
    uint32_t sample_len;
    float sample_pos, sample_rate;
    // Common
    int active;
} Voice;

#define MAX_VOICES 32

typedef struct {
    Voice voices[MAX_VOICES];
    int num_voices;
    float sample_rate;
} Synth;
```

### B. Additive Synthesis Code Snippets

```c name=additive.c
float additive_render(Voice *v, float t) {
    float out = 0.0f;
    for (int i = 0; i < v->num_partials; ++i) {
        out += v->partial_amps[i] * sinf(2.0f * M_PI * v->partial_freqs[i] * t);
    }
    return out;
}
```

### C. Subtractive Synthesis Code Snippets

```c name=subtractive.c
static float osc_wave(int type, float phase) {
    switch (type) {
        case 0: return 2.0f * (phase - floorf(phase + 0.5f)); // Saw
        case 1: return phase - floorf(phase) < 0.5f ? 1.0f : -1.0f; // Square
        case 2: return 2.0f * fabsf(2.0f * (phase - floorf(phase + 0.5f))) - 1.0f; // Triangle
        default: return 0;
    }
}

static float one_pole_lp(float in, float *state, float cutoff, float sr) {
    float rc = 1.0f / (2.0f * M_PI * cutoff);
    float alpha = 1.0f / (1.0f + rc * sr);
    state[0] += alpha * (in - state[0]);
    return state[0];
}

float subtractive_render(Voice *v, float t) {
    v->osc_phase += v->base_freq / v->sample_rate;
    if (v->osc_phase >= 1.0f) v->osc_phase -= 1.0f;
    float raw = osc_wave(v->osc_type, v->osc_phase);
    float filtered = one_pole_lp(raw, v->filter_state, v->filter_cutoff, v->sample_rate);
    return filtered;
}
```

### D. FM Synthesis Implementation

```c name=fm.c
float fm_render(Voice *v, float t) {
    // Simple 2-op FM for demonstration
    float mod = v->op_level[1] * sinf(2.0f * M_PI * v->op_freq[1] * t + v->op_phase[1]);
    float car = v->op_level[0] * sinf(2.0f * M_PI * v->op_freq[0] * t + v->op_phase[0] + mod);
    return car;
}
```
- For DX7-style FM, implement operator graph (matrix/algorithm) and per-operator envelopes.

### E. Sample Playback and Interpolation

```c name=sample.c
static float interp(const int16_t *buf, int len, float pos) {
    int i = (int)pos;
    float frac = pos - i;
    if (i < 0 || i+1 >= len) return 0.0f;
    return (1.0f - frac) * buf[i] + frac * buf[i+1];
}

float sample_render(Voice *v) {
    if (v->sample_pos >= v->sample_len) { v->active = 0; return 0.0f; }
    float out = interp(v->sample_data, v->sample_len, v->sample_pos);
    v->sample_pos += v->base_freq / v->sample_rate;
    return out / 32768.0f;
}
```

### F. Filtering Algorithms

```c name=filter.c
// Biquad filter
typedef struct {
    float a0, a1, a2, b1, b2;
    float z1, z2;
} Biquad;

float biquad_process(Biquad *f, float in) {
    float out = f->a0*in + f->a1*f->z1 + f->a2*f->z2 - f->b1*f->z1 - f->b2*f->z2;
    f->z2 = f->z1; f->z1 = out;
    return out;
}

// State-variable filter
typedef struct { float ic1eq, ic2eq, g, k; } SVF;
void svf_set(SVF *svf, float cutoff, float res, float sr) {
    svf->g = tanf(M_PI * cutoff / sr);
    svf->k = 2.0f - 2.0f * res;
}
float svf_lp(SVF *svf, float in) {
    float v0 = in - svf->k*svf->ic2eq;
    float v1 = (svf->ic1eq + svf->g*v0) / (1 + svf->g*(svf->g+svf->k));
    float v2 = svf->ic2eq + svf->g*v1;
    svf->ic1eq = 2*v1 - svf->ic1eq;
    svf->ic2eq = 2*v2 - svf->ic2eq;
    return v2;
}
```

### G. FFT and Spectral Processing

```c name=fft.c
// Use KissFFT or a minimal FFT implementation for embedded
#include "kiss_fft.h"

void do_fft(float *in, float *mag, int n) {
    kiss_fft_cfg cfg = kiss_fft_alloc(n, 0, NULL, NULL);
    kiss_fft_cpx in_cpx[n], out_cpx[n];
    for (int i = 0; i < n; ++i) { in_cpx[i].r = in[i]; in_cpx[i].i = 0; }
    kiss_fft(cfg, in_cpx, out_cpx);
    for (int i = 0; i < n; ++i) mag[i] = sqrtf(out_cpx[i].r*out_cpx[i].r + out_cpx[i].i*out_cpx[i].i);
    free(cfg);
}
```
- Use FFT for spectral visualization or spectral effects (e.g., freeze, morph).

### H. Envelope Generators

```c name=envelope.c
#define ENV_ATTACK 0
#define ENV_DECAY  1
#define ENV_SUSTAIN 2
#define ENV_RELEASE 3
#define ENV_OFF     4

float envelope_process(Envelope *env, float dt, int note_on) {
    switch (env->env_phase) {
        case ENV_ATTACK:
            env->env_level += dt / env->attack;
            if (env->env_level >= 1.0f) { env->env_level = 1.0f; env->env_phase = ENV_DECAY; }
            break;
        case ENV_DECAY:
            env->env_level -= dt * (1.0f - env->sustain) / env->decay;
            if (env->env_level <= env->sustain) { env->env_level = env->sustain; env->env_phase = ENV_SUSTAIN; }
            break;
        case ENV_SUSTAIN: break;
        case ENV_RELEASE:
            env->env_level -= dt * env->sustain / env->release;
            if (env->env_level <= 0.0f) { env->env_level = 0.0f; env->env_phase = ENV_OFF; }
            break;
        default: break;
    }
    return env->env_level;
}
```

### I. Audio Output (PWM/I2S)

```c name=audio_output.h
void audio_output_start(float sample_rate, void (*callback)(float *out, int nframes));
```
- **Bare-metal:** Write ISR for PWM/I2S buffer update.
- **Linux:** Use ALSA PCM interface.

### J. Modulation Matrix Example

```c name=mod_matrix.c
#define MAX_MOD_SLOTS 16
typedef struct {
    int src, dst;
    float amount;
} ModSlot;

typedef struct {
    ModSlot slots[MAX_MOD_SLOTS];
    int num_slots;
} ModMatrix;

// Evaluate all modulations for a voice
void mod_matrix_apply(ModMatrix *m, Voice *v, float *src_values, float *dst_values) {
    for (int i = 0; i < m->num_slots; ++i) {
        dst_values[m->slots[i].dst] += src_values[m->slots[i].src] * m->slots[i].amount;
    }
}
```
- `src_values`: LFOs, envs, etc.
- `dst_values`: Pitch, cutoff, etc.

### K. GUI Skeleton in LVGL

```c name=gui.c
#include "lvgl/lvgl.h"
void gui_init() {
    lv_init();
    // Set up display and input drivers
    // Create screens for synth engines, patch management, etc.
    lv_obj_t *scr = lv_scr_act();
    lv_obj_t *btn = lv_btn_create(scr, NULL);
    lv_obj_set_pos(btn, 10, 10);
    lv_obj_t *label = lv_label_create(btn, NULL);
    lv_label_set_text(label, "Additive");
    // More GUI objects...
}
```

### L. Project Makefile Example

```makefile name=Makefile
CC=arm-none-eabi-gcc
CFLAGS=-Os -Wall -Iinclude
SRCS=$(wildcard src/*.c src/audio/*.c src/gui/*.c)
OBJS=$(SRCS:.c=.o)
TARGET=synth.elf

all: $(TARGET)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(OBJS) $(TARGET)
```

---

## Further Resources & Recommended Reading

- [Music-DSP Archive](https://musicdsp.org/): DSP algorithms and code
- [The Scientist and Engineer's Guide to Digital Signal Processing](https://www.dspguide.com/)
- [Bare-metal Pi Audio (Circle)](https://github.com/rsta2/circle/tree/master/addons/sound)
- [LVGL GUI Library](https://lvgl.io/)
- [KissFFT (lightweight FFT)](https://github.com/mborgerding/kissfft)
- [TinySoundFont (simple SF2 synth)](https://github.com/schellingb/TinySoundFont)
- [uGFX (embedded GUI)](https://ugfx.io/)
- [FatFs (embedded filesystem)](http://elm-chan.org/fsw/ff/00index_e.html)
- [PortAudio (reference for audio I/O)](http://www.portaudio.com/)
- [FreeRTOS](https://freertos.org/) if you want an RTOS

---

## Conclusion & Advice

Building a full-featured synth workstation from scratch is ambitious but deeply rewarding. By structuring your project modularly and starting with minimal, working code for each component, you can gradually assemble a system rivaling classic workstations—except it’s your own, and you’ll understand every DSP and UI detail.

**Key tips:**
- Start simple (1 voice, 1 engine), get sound out, then expand.
- Use existing libraries where possible, but keep core DSP transparent.
- Profile and optimize only after everything works.
- Document your code and architecture as you go.

**Happy hacking—and may your synth sing!**

---

*This document is designed for ongoing reference as you build your workstation. Revisit often and expand with your own notes and discoveries.*