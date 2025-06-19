# Building a Bare-Metal, Hybrid Analog/Digital Synthesizer Prototype  
**Detailed Step-by-Step Guide for Beginners**  
*Inspired by classic samplers/synths (Emulator III, Synclavier, PPG, etc.)*

---

## Table of Contents

1. **Project Overview & Concept**
2. **How Hybrid Synths Work: Classic Inspiration**
3. **Project Planning: Hardware, Software, Workflow**
4. **Testing & Prototyping Sound on Your PC**
5. **Designing the Digital Oscillators**
6. **Generating and Outputting Sound: DAC Options**
7. **Polyphony Management (8 stereo / 16 mono voices)**
8. **Analog Signal Path: Filters, VCAs, Output**
9. **Bare-Metal Development for the Raspberry Pi**
10. **Step-by-Step: From PC Test to Pi Bare-Metal Synth**
11. **Debugging, Testing, and Verification**
12. **How to Do the Same with a Minimal Linux**
13. **Appendix: Schematics, Example Code, Resources**

---

## 1. Project Overview & Concept

**Goal:**  
Build a prototype hybrid synthesizer where digital oscillators are implemented using the Raspberry Pi and a DAC, and all further audio processing is performed with analog electronics (VCF, VCA, etc.).  
- **8-voice stereo polyphony** (16 mono if desired)
- **Bare-metal Pi for low latency**
- **Oscillator code tested on PC first**
- **Precise, beginner-friendly instructions**

---

## 2. How Hybrid Synths Work: Classic Inspiration

### 2.1 What is a Hybrid Synth?

A hybrid synth uses digital circuitry for sound generation (oscillators, sampling) and analog circuitry for filtering, amplification, and/or mixing.  
Examples:  
- **EMU Emulator III:** Digital sampling, analog VCF/VCA
- **PPG Wave:** Digital wavetable, analog VCF/VCA

### 2.2 Your Project Emulates:

- **Oscillators:** Digital, running on Pi, output as audio samples to DAC
- **Polyphony:** Multiple oscillators/voices at once
- **Analog Path:** Real analog signal processing after DAC

---

## 3. Project Planning: Hardware, Software, Workflow

### 3.1 Hardware

- **Raspberry Pi 3/4** (Zero possible, but limited)
- **External DAC** (I2S, SPI, or parallel; PCM5102 recommended)
- **Analog synth circuits:** Filter (VCF), amplifier (VCA), mixing
- **Audio output:** Line out or headphones
- **Optional:** MIDI input, knobs, buttons

### 3.2 Software

- **Oscillator engine:** C code for digital oscillators
- **Polyphony allocator:** Assign notes/voices
- **DAC driver:** Bare-metal DAC access
- **Test harness:** PC version for audio and logic testing

### 3.3 Workflow

1. **Write/test oscillator code on PC**
2. **Write a C test program that outputs sound (WAV file or real-time)**
3. **Write/port code for Pi, test with DAC**
4. **Build analog filter/amp, connect to Pi**
5. **Integrate and play!**

---

## 4. Testing & Prototyping Sound on Your PC

**Why test on PC first?**  
- Faster iteration (no flashing, easier debugging)
- Use your PC’s sound card for output

### 4.1 Generating Sound with C on PC

#### 4.1.1 Option 1: Write to WAV File

**Simple example (sine wave):**

```c
#include <stdio.h>
#include <math.h>
#include <stdint.h>

#define SAMPLE_RATE 44100
#define DURATION 2 // seconds

int main() {
    FILE *f = fopen("test.wav", "wb");
    int samples = SAMPLE_RATE * DURATION;
    // Write WAV header (see resources for full code)
    // ... (header writing code here)
    for (int i = 0; i < samples; i++) {
        double t = (double)i / SAMPLE_RATE;
        double freq = 440.0;
        int16_t sample = 32767 * sin(2 * M_PI * freq * t);
        fwrite(&sample, sizeof(int16_t), 1, f);
    }
    fclose(f);
    return 0;
}
```
- Open `test.wav` in Audacity or any player.

#### 4.1.2 Option 2: Real-Time Audio on PC

- Use [PortAudio](http://www.portaudio.com/) or [RtAudio](https://www.music.mcgill.ca/~gary/rtaudio/) for cross-platform sound output.
- Install PortAudio: `sudo eopkg install portaudio-devel`
- Example code (see PortAudio examples).

#### 4.1.3 Option 3: Use an Existing Synth Library

- [Soundpipe](https://github.com/paulbatchelor/soundpipe) for synthesis primitives.

### 4.2 Testing Polyphony and Mixing on PC

- Write C code that generates several notes at once, mixes them, and outputs to WAV or audio.

### 4.3 Simulating Analog Processing

- You can simulate a simple filter in software (biquad, one-pole lowpass) to test concepts.

---

## 5. Designing the Digital Oscillators

### 5.1 Basic Types

- **Sine:** Table lookup or `sin()`
- **Saw, square, pulse, triangle:** Formula or wavetable
- **Wavetable/sample:** Use arrays for PPG/Emu-style

### 5.2 Example: Simple Oscillator Function

```c
double osc_sine(double phase) {
    return sin(2 * M_PI * phase);
}
double osc_saw(double phase) {
    return 2.0 * (phase - floor(phase + 0.5));
}
```
- `phase` is 0..1, advances by `freq/SAMPLE_RATE` each sample.

### 5.3 Multiple Voices/Polyphony

- Use a `struct` for each voice: phase, frequency, amplitude, etc.
- For 8 stereo voices: 16 mono oscillators (L and R per note, or pan voices as needed)

### 5.4 Example: Voice Struct

```c
typedef struct {
    double phase;
    double freq;
    double amp;
    int active;
} Voice;
```

---

## 6. Generating and Outputting Sound: DAC Options

### 6.1 On PC

- Output to WAV or use PortAudio as above

### 6.2 On Raspberry Pi

#### 6.2.1 DAC Choices

- **I2S DAC (recommended):** PCM5102, ES9023, etc. — High quality, many guides.
- **SPI DAC:** MCP4922 — Lower quality, but simple.
- **PWM output:** Lowest quality, not recommended for synth.

#### 6.2.2 I2S DAC Wiring

- Connect I2S pins from Pi to DAC (see datasheet)

#### 6.2.3 Bare-Metal I2S Output

- Use or adapt [Circle](https://github.com/rsta2/circle)'s audio examples or [Ultibo](https://ultibo.org/) framework.
- Send 16/24-bit samples at 44.1kHz/48kHz.

#### 6.2.4 Example: PCM Buffer

- Prepare a buffer of samples for each channel
- Write to DAC in interrupt or DMA

---

## 7. Polyphony Management (8 stereo / 16 mono voices)

### 7.1 Voice Allocation

- On note-on: Find a free voice, assign note/frequency, start phase at 0
- On note-off: Mark voice as inactive

### 7.2 Mixing

- Sum all active voices for left and right channels
- Divide by number of voices to avoid clipping

```c
double left = 0.0, right = 0.0;
for (int v = 0; v < NUM_VOICES; v++) {
    if (voices[v].active) {
        // Optionally pan
        left  += voices[v].amp * osc(voices[v].phase);
        right += voices[v].amp * osc(voices[v].phase);
        voices[v].phase += voices[v].freq / SAMPLE_RATE;
        if (voices[v].phase > 1.0) voices[v].phase -= 1.0;
    }
}
output_left = (int16_t)(left * 32767.0 / polyphony);
output_right = (int16_t)(right * 32767.0 / polyphony);
```

---

## 8. Analog Signal Path: Filters, VCAs, Output

### 8.1 Analog Processing Chain

1. **DAC output** (from Pi) →  
2. **Analog VCF (filter):** e.g., SSM2044/AS3320/LM13700 OTA or MS-20/Minimoog circuits →  
3. **VCA:** e.g., LM13700/BA6110 or JFET →  
4. **Mixer/output buffer** →  
5. **Line out or headphone amp**

### 8.2 Example Circuits

- [Mutable Instruments Shruthi VCF schematics](https://mutable-instruments.net/archive/schematics/shruthi_1_smr4mkII_revf.pdf)
- [Soundtronics MS-20 Filter](https://soundtronics.co.uk/kb-results/?kb_category_id=15)

### 8.3 Envelope & Modulation

- Pi can send CV (control voltage) for envelope via additional DAC channels or digital potentiometers (MCP4xxx), or use analog envelope circuits.

---

## 9. Bare-Metal Development for the Raspberry Pi

### 9.1 Toolchain Preparation

- **Install cross-compiler:**  
  `sudo eopkg install arm-none-eabi-gcc binutils-arm-none-eabi`
- **Download Circle or Ultibo for easier bare-metal Pi programming**
- **Set up SD card with Pi boot files**

### 9.2 Writing a Bare-Metal Audio Program

- Use Circle’s Audio classes or write your own I2S driver
- Port your oscillator/polyphony code from PC
- Use a main loop or timer interrupt to keep audio buffer filled

### 9.3 Debugging

- Use UART for debug messages
- Blink an LED for status

### 9.4 Building and Flashing

- Compile with `arm-none-eabi-gcc`
- Copy the binary (e.g. `kernel.img`) to the SD card
- Boot Pi and connect DAC to test

---

## 10. Step-by-Step: From PC Test to Pi Bare-Metal Synth

### 10.1 Overview

1. **Write oscillator/polyphony code on PC**
2. **Test with WAV/real-time audio**
3. **Port to Pi (Circle/Ultibo or your own code)**
4. **Write/test DAC driver**
5. **Connect DAC to analog filter/VCA**
6. **Add MIDI and controls**
7. **Refine and expand**

### 10.2 Detailed Steps

#### 1. **PC Oscillator Code**

- Write a C program that can play multiple notes
- Output to WAV file or real-time audio (PortAudio)
- Verify sound (e.g., chords, fast note changes, etc.)

#### 2. **Hardware Setup**

- Assemble Pi, connect I2S DAC (e.g., PCM5102)
- Breadboard your analog filter/VCA, power with ±12V or as needed

#### 3. **Bare-Metal Pi Code**

- Set up project with Circle or plain bare-metal
- Implement I2S buffer fill: copy your tested oscillator mix routine
- Compile and flash to SD card
- Test with oscilloscope or headphones

#### 4. **Analog Path Integration**

- Connect DAC output to filter input, then VCA, then line out
- Confirm clean, filtered sound

#### 5. **Adding MIDI (optional)**

- UART or USB MIDI (Circle has examples)
- Parse MIDI note-on/note-off, trigger voices

---

## 11. Debugging, Testing, and Verification

- **PC:** Listen to audio, check for clicks, aliasing, polyphony bugs
- **Pi:** Probe DAC output with oscilloscope, listen for audio artifacts
- **Analog:** Test filter sweep, envelope response, VCA, etc.

---

## 12. How to Do the Same with a Minimal Linux

### 12.1 Setting up Buildroot (or Raspbian Lite)

- Use Buildroot to make a minimal Linux image
- Add ALSA or JACK for audio, or use `/dev/i2s` device

### 12.2 Adapting Code

- Link against ALSA or PortAudio (see PC version)
- Use existing I2S/PCM drivers
- Run your program on boot (as service or in rc.local)

### 12.3 Debugging and Testing

- Use SSH, serial, or HDMI for debugging
- Use same analog output chain

---

## 13. Appendix: Schematics, Example Code, Resources

- PCM5102, MCP4922 datasheets
- Example C code for oscillators, PortAudio, Circle audio
- Analog filter/VCA schematics (see Mutable Instruments, Soundtronics, etc.)
- [Circle bare-metal Pi framework](https://github.com/rsta2/circle)
- [Ultibo bare-metal Pi framework](https://ultibo.org/)
- [PortAudio](http://www.portaudio.com/)
- [Buildroot](https://buildroot.org/)

---

## **Summary of Steps**

1. **Write and test all oscillator/mixer code on your PC:**  
   - Output to WAV, listen, debug polyphony and envelopes.

2. **Choose and set up your DAC and analog output chain:**  
   - Breadboard and test with test signals.

3. **Port code to Pi, write I2S driver or use Circle/Ultibo:**  
   - Test with scope/headphones.

4. **Build and integrate analog filter/VCA:**  
   - Test with Pi-generated audio.

5. **Add MIDI/Knobs as needed.**

6. **(Optional) Port to minimal Linux using ALSA.**

---

## **Final Tips**

- Test each block (oscillator, DAC, analog, MIDI) in isolation first.
- Document every step and keep backups.
- Use forums ([r/synthdiy](https://www.reddit.com/r/synthdiy/), [r/embedded](https://www.reddit.com/r/embedded/)) for help.
- Learn by doing — and don’t hesitate to ask for help!

---