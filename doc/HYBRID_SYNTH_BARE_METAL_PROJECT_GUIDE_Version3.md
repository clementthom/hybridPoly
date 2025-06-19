# Building a Bare-Metal, Hybrid Analog/Digital Synthesizer Prototype  
**Step-by-Step Guide for Beginners, with Detailed Project Structuring and Electronics Overview**  
*Inspired by the Emulator III, Synclavier, PPG, and more*

---

## Table of Contents

1. Project Overview & Concept
2. Classic Hybrid Synths: A Quick Reference
3. Project Structuring: Folders, Workflow, and Development Flow
    - 3.1. Suggested Directory Layout
    - 3.2. Recommended Development Workflow
    - 3.3. Developing and Testing on PC
    - 3.4. Porting to Raspberry Pi (Bare Metal)
4. Core Software Design
    - 4.1. Sound Engine Architecture
    - 4.2. Polyphony Handling
    - 4.3. Real-Time Audio Loop and Buffering
    - 4.4. Voice and Oscillator Design
    - 4.5. MIDI/Event Handling (Optional)
5. Electronics: Getting Started and Progressing
    - 5.1. Overview
    - 5.2. Essential Tools and Components
    - 5.3. Starting with the DAC and Audio Out
    - 5.4. Expanding: Analog VCF, VCA, and Output Circuits
    - 5.5. Prototyping and Testing Tips
    - 5.6. Safety and Good Practices
6. Step-by-Step: From PC Sound Engine to Bare Metal Hybrid Synth
    - 6.1. PC Sound Engine Prototyping
    - 6.2. Preparing the Pi: Toolchain and Bare Metal Framework
    - 6.3. Porting and Debugging
    - 6.4. Connecting and Testing the Analog Chain
    - 6.5. Integrating Everything
7. Going Further: Expanding Features, Adding UI, MIDI, etc.
8. Appendix & References

---

## 1. Project Overview & Concept

**Goal:**  
Create a hybrid synthesizer where oscillators and voice mixing are emulated digitally (in C, on a Raspberry Pi with a DAC), but the rest of the sound path (VCF, VCA, etc.) is analog.  
- 8 stereo (or 16 mono) polyphony
- Bare-metal Pi for low latency
- Develop and debug sound engine on PC first (using PortAudio), then port to Pi
- Learn both software and electronics fundamentals required for such a project

---

## 2. Classic Hybrid Synths: A Quick Reference

- **EMU Emulator III:** Digital sample playback, analog filters/VCAs
- **PPG Wave:** Digital oscillators, analog VCF/VCA
- **Synclavier:** Digital FM/additive, analog outputs in later models

**Takeaway:**  
Hybrid synths use digital for sound generation, analog for filtering and shaping—offering both flexibility and warmth.

---

## 3. Project Structuring: Folders, Workflow, and Development Flow

### 3.1. Suggested Directory Layout

Organize your project as follows for clarity, modularity, and easy testing/porting:

```
hybrid_synth/
  src/                # Core C code for sound engine, main, audio, etc.
  include/            # .h headers for each module
  pc_test/            # PC-specific test harnesses (PortAudio, etc.)
  pi_baremetal/       # Pi-specific startup, drivers, Makefiles
  electronics/        # Schematics, notes, datasheets, PCB files
  doc/                # Markdown guides, logs, block diagrams
  assets/             # Waveforms, test samples, font bitmaps, images
  Makefile            # For PC build (and maybe Pi cross-build)
  README.md
```

**Optional:**  
- `tools/` for scripts or utilities  
- `midi/` for MIDI parsing code  
- `tests/` for unit tests

---

### 3.2. Recommended Development Workflow

1. **Design the sound engine in a modular way, so it can compile on both PC and Pi.**
2. **Test and verify all core DSP (oscillator, mixer, polyphony) on PC using PortAudio.**
3. **Write hardware abstraction layers (HAL) for audio output and input, so you can swap between PC and Pi implementations.**
4. **Once confident, port code to Pi (bare-metal), focusing on audio buffer filling and DAC output.**
5. **Develop analog circuits in parallel; test digital and analog parts independently before final integration.**

---

### 3.3. Developing and Testing on PC

- Use `pc_test/` for your PC-specific test harness.
- Use PortAudio for real-time sound output (see guide [REALTIME_SOUND_PC_C_GUIDE.md]).
- Write your code so that the sound engine is platform-agnostic; only the audio output (and input) code differ.
- Develop polyphony, waveform generation, mixing, and test using your PC’s speakers.
- When ready, abstract platform-specific code using macros or function pointers.

**Example:**
```c
// In include/audio_output.h
void audio_output_init(void (*callback)(float *buffer, int frames));
void audio_output_start();
void audio_output_stop();

// In pc_test/audio_output_portaudio.c: implement with PortAudio
// In pi_baremetal/audio_output_i2s.c: implement with bare-metal Pi I2S code
```

---

### 3.4. Porting to Raspberry Pi (Bare Metal)

- Use `pi_baremetal/` for Pi-specific drivers and startup code.
- Use Circle or Ultibo for easier bare-metal setup, or write your own minimal bootloader.
- Cross-compile with `arm-none-eabi-gcc`.
- Your main loop should fill audio buffers for the DAC much like your PC callback.
- Debug using UART, LEDs, or an oscilloscope.

---

## 4. Core Software Design

### 4.1. Sound Engine Architecture

- **Voice structure:** Holds phase, frequency, amplitude, envelope, pan, active state.
- **Oscillator functions:** Sine, saw, square, triangle, wavetable.
- **Polyphony manager:** Handles voice allocation (note-on/off).
- **Mixer:** Sums voices, applies panning, scales to avoid clipping.
- **Audio buffer output:** Platform-dependent.

### 4.2. Polyphony Handling

- For 8 stereo voices: 8 voice structs, each with L/R pan.
- For 16 mono: 16 voice structs, mono-to-stereo mapping as needed.
- Voice allocator: on note-on, find a free voice; on note-off, release.

### 4.3. Real-Time Audio Loop and Buffering

- On PC: PortAudio callback fills buffer.
- On Pi: Timer interrupt or DMA buffer fill for I2S/SPI DAC.
- Use double buffering if possible for glitch-free output.

### 4.4. Voice and Oscillator Design

**Example voice struct:**
```c
typedef struct {
    float phase;
    float freq;
    float amp;
    float pan;
    int active;
    // Optional: envelope, wavetable index, etc.
} Voice;
```
**Oscillator:**
```c
float osc_sine(float phase) { return sinf(phase); }
float osc_square(float phase) { return phase < M_PI ? 1.0f : -1.0f; }
```

### 4.5. MIDI/Event Handling (Optional)

- For PC: Simulate note events in code or read from keyboard.
- For Pi: Add UART MIDI later, or hard-code a simple sequence for testing.

---

## 5. Electronics: Getting Started and Progressing

### 5.1. Overview

- The digital side (Pi + DAC) generates audio signals.
- The analog side (VCF, VCA, mixer, output) shapes and amplifies.

### 5.2. Essential Tools and Components

- **Breadboard and jumper wires** for prototyping
- **Multimeter** for continuity and voltage checks
- **Oscilloscope** (even a USB one) for viewing waveforms
- **Soldering iron** for permanent builds
- **DAC module** (PCM5102, MCP4922, etc.)
- **Op-amps** (for filters, buffers, mixing)
- **VCF chip** (e.g., AS3320, SSM2044) or OTA (LM13700)
- **VCA chip** (BA6110, LM13700) or use a simple FET/JFET circuit
- **Power supply** (±12V or as required by analog chips)

### 5.3. Starting with the DAC and Audio Out

1. **Test your DAC with the Pi, but also on PC if possible (some USB DACs work for both).**
2. **For breadboarding, use modules with headers (PCM5102, MCP4725, etc.).**
3. **Connect DAC output to a simple op-amp buffer, then to headphones or amplified speakers.**
4. **Verify output with a test signal (e.g., 1 kHz sine).**

### 5.4. Expanding: Analog VCF, VCA, and Output Circuits

1. **Build a simple lowpass filter** (e.g., Sallen-Key, MS-20, Moog ladder, or use an IC like AS3320).
2. **Add a crude VCA** (can be as simple as a JFET or op-amp circuit for testing).
3. **Connect the DAC output to the VCF, then to the VCA, then to the output buffer.**
4. **Test each stage separately:**
   - Sweep filter cutoff manually (potentiometer)
   - Apply an LFO or envelope (from Pi or analog circuit)

### 5.5. Prototyping and Testing Tips

- **Start simple:** Test each block (DAC, filter, VCA) individually before chaining.
- **Use test points:** Add headers or wires to probe signals.
- **Keep analog and digital grounds well connected, but separate if possible to reduce noise.
- **Shield audio lines** and keep analog circuits far from the Pi’s switching power supply.

### 5.6. Safety and Good Practices

- Never hot-plug analog circuits to live Pi GPIOs or DACs.
- Double check power supply polarities before connecting new circuits.
- If using ±12V, be careful of shorts and overvoltage.

---

## 6. Step-by-Step: From PC Sound Engine to Bare Metal Hybrid Synth

### 6.1. PC Sound Engine Prototyping

- Write and debug your oscillator, polyphony, and mixer code on PC with PortAudio.
- Use the `pc_test/` directory for this.
- Generate test sounds, chords, and verify timing and polyphony.
- Simulate analog filtering in code (simple one-pole or biquad) for rapid prototyping.

### 6.2. Preparing the Pi: Toolchain and Bare Metal Framework

- Install `arm-none-eabi-gcc`, `make`, and any bare-metal SDK (Circle recommended for beginners).
- Use `pi_baremetal/` for Pi-specific code: startup, linker script, hardware drivers.
- Write or adapt I2S or SPI DAC driver code.

### 6.3. Porting and Debugging

- Move your platform-independent sound engine code (`src/`) into the Pi project.
- Replace PC audio output with Pi-specific DAC buffer fill.
- Use UART or LEDs for debug output.
- Test audio output with a scope or headphones.

### 6.4. Connecting and Testing the Analog Chain

- Once you confirm the Pi is producing audio, connect the DAC output to your breadboard analog circuits.
- Test filter response, VCA action, etc.
- Adjust component values for best sound.

### 6.5. Integrating Everything

- Combine your tested code and circuits into a single setup.
- Trigger notes via code or basic hardware (e.g., GPIO buttons, MIDI input if ready).
- Explore adding envelopes, LFOs, and other features in software, controlling analog circuits via additional DACs or digital potentiometers.

---

## 7. Going Further: Expanding Features, Adding UI, MIDI, etc.

- Add a simple hardware UI: buttons, encoders, basic display (start with text LCD or OLED).
- Implement MIDI parsing for external control.
- Design and etch a PCB for the analog section once the breadboard is stable.
- Experiment with more advanced analog designs (multi-mode filters, more complex VCAs, etc.).
- Add digital control of analog parameters (CV outs from Pi via additional DACs).

---

## 8. Appendix & References

- [PortAudio Guide and Examples](http://portaudio.com/docs/)
- [Circle Bare-Metal Pi Framework](https://github.com/rsta2/circle)
- [Mutable Instruments Shruthi Schematics](https://mutable-instruments.net/archive/schematics/)
- [Bastl Instruments Filter Blocks (DIY)](https://bastl-instruments.com/)
- [All About Circuits: Filters](https://www.allaboutcircuits.com/textbook/alternating-current/chpt-8/)
- [Synth DIY Wiki](https://sdiy.info/wiki/Main_Page)

---

## Quick Start Checklist

**Folders:**
- Create the project structure as described.
- Place platform-independent sound engine code in `src/` and `include/`.
- Place PC test code in `pc_test/` (PortAudio, etc.).
- Place Pi startup, linker, and driver code in `pi_baremetal/`.
- Place analog schematics, breadboard layouts, and notes in `electronics/`.

**Development:**
1. Start by coding and verifying your sound engine on PC (in `pc_test/`).
2. When working, abstract audio output and port to Pi (in `pi_baremetal/`).
3. Test digital and analog parts separately before connecting.
4. Document every step in `doc/`.

**Electronics:**
1. Start with the DAC module and a simple op-amp buffer.
2. Build and test a simple analog lowpass filter and VCA.
3. Chain the stages, and verify signal at each point.
4. Optimize and build a more permanent analog section when ready.

---

**Remember:**  
- Test early, test often—both in code and hardware.
- Always keep platform-agnostic code and hardware abstraction layers.
- Document your progress and learn from each block’s behavior.

Happy building!
