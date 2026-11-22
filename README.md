<p align="center">
  <img src="docs/images/banner.png" alt="Stukje NOCTURN" width="100%">
</p>

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/images/logo-dark.png">
    <img src="docs/images/logo-light.png" alt="NOCTURN logo" width="88">
  </picture><br>
  <b>A semi-modular dark matter synthesizer for deep, distorted, cinematic techno.</b>
</p>

<p align="center">
  <a href="https://github.com/dmrss04/STUKJE-NOCTURN/releases/latest"><img alt="Download" src="https://img.shields.io/badge/download-v1.0.0-ff2a3c?style=for-the-badge"></a>
  <img alt="Format" src="https://img.shields.io/badge/format-VST3%20%7C%20Standalone-15151c?style=for-the-badge">
  <img alt="Platform" src="https://img.shields.io/badge/platform-Windows%20x64-15151c?style=for-the-badge">
  <img alt="Built with JUCE" src="https://img.shields.io/badge/built%20with-JUCE%208-38e6ff?style=for-the-badge&labelColor=15151c">
</p>

---

**NOCTURN** is a dual-oscillator, semi-modular synthesizer built around a pair of screaming two-pole filters and a virtual cable patch bay. It was designed for the darker end of electronic music: the menacing, overdriven basses and leads of industrial techno, and the vast, glowing pads and arpeggios of cinematic melodic techno.

It ships with **31 factory presets** and an original interface where red marks the audio path and cyan marks control and modulation.

<p align="center">
  <img src="docs/images/screenshot.png" alt="NOCTURN interface" width="100%">
</p>

## Highlights

- **Two oscillators with character.** Saw, variable pulse, triangle and noise on VCO I. Saw, square, narrow pulse, triangle and a **ring modulator** on VCO II, with **hard sync**, semitone and fine tuning, plus a sub-oscillator and analog-style drift.
- **Aggressive HP → LP filters.** Two zero-delay-feedback, "35"-style two-pole filters in series, with saturation inside the feedback loop. Push the peak and they scream, then self-oscillate.
- **Patch bay with real cables.** Drag a cable from any of 10 outputs to any of 14 inputs, with up to 8 cables at once. Each cable has its own depth, and a pulse travels along it while it's modulating.
- **External Signal Processor (ESG).** Feed any track in through the sidechain to use it as an envelope follower, run it through the filters, or let it trigger notes.
- **Mono, legato or 8-voice poly**, with up to **4× unison** (detune and stereo spread), glide and pitch bend.
- **Built-in effects:** drive (Warm, Hard, Fold, Crush), stereo chorus, tempo-synced ping-pong delay, and a large 8-line FDN reverb.
- **2× oversampled** voice and drive path, a soft output ceiling and a DC blocker, so the filters can go wild without wrecking your mix.
- **Resizable interface** (60% to 160%) with live filter-response and envelope displays, an oscilloscope and a playable keyboard.

## The patch bay

<p align="center">
  <img src="docs/images/patchbay.png" alt="Patch bay" width="85%">
</p>

| Outputs (sources) | Inputs (destinations) |
|---|---|
| LFO 1, LFO 2, Mod EG, Amp EG, Velocity, Mod Wheel, Pressure, Key, Random (per note), ESG | Pitch, VCO 1 pitch, VCO 2 pitch, Pulse width, VCO 1 level, VCO 2 level, Noise, HP cutoff, HP peak, LP cutoff, LP peak, Drive, Amp, Pan |

Drag from an output to an input to patch it, and set the depth on the strip below (double-click resets it to zero). Right-click a cable to unplug it.

## Filters and modulation

<p align="center">
  <img src="docs/images/filters.png" alt="Filters" width="85%">
</p>
<p align="center">
  <img src="docs/images/modulation.png" alt="Envelopes, LFOs, voice and ESG" width="100%">
</p>

| Section | Controls |
|---|---|
| **Mod envelope** | Delay, attack, decay, sustain, release. Routed to filter cutoff (EG AMT) and to the patch bay. |
| **Amp envelope** | Attack, decay, sustain, release, velocity sensitivity. |
| **LFO I / II** | Triangle, saw, ramp, square, sample & hold and smooth random. Free rate or synced to the host tempo (4 bars to 1/32, including triplets and dotted). LFO I has dedicated pitch and cutoff depths. |
| **Voice** | Mono, legato or poly, unison ×1 to ×4, detune, spread, glide, bend range. |
| **ESG** | Input level, sensitivity, gate threshold, gate trigger. |

## Factory presets

| Bass | Lead | Pad | Sequence | FX |
|---|---|---|---|---|
| Obsidian Bass | Chrome Saw | Midnight Choir | Lunar Arp | Sample & Dread |
| Black Leather | Sirens of Ash | Cold Monolith | Black Glass Pluck | Turbine Rise |
| Sub Pressure | Industrial Hook | Ether Cathedral | Pulse Engine | ESG Ghost Filter |
| Acid Cathedral | Anymatic Lead | Ashfall | Gesture Stab | Static Wind |
| Rubber Gate | Mono Razor | Velour Dark | Hollow Ticks | Drone Ritual |
| Iron Pulse | Velvet Knife | Abyss Strings | Neon Sequence | |
| Nocturn Reese | | | | |
| Thump Engine | | | | |

Click **SAVE** to store your own sounds. They are saved as `.nocturn` files in `Documents\Stukje\NOCTURN\Presets` and appear under **USER** in the preset menu.

## Installation

1. Download `Stukje-NOCTURN-<version>-Windows-Setup.exe` from the [latest release](https://github.com/dmrss04/STUKJE-NOCTURN/releases/latest).
2. Run it. You can choose the **VST3 folder** (default `C:\Program Files\Common Files\VST3`) and the folder for the **standalone app**. The installer is available in English and Portuguese.
3. Rescan plugins in your DAW and load **Stukje NOCTURN** as an instrument.

**Requirements:** Windows 10 or 11 (64-bit) and a VST3 host, such as Ableton Live, FL Studio, Cubase, Bitwig, Reaper or Studio One.

### Using the ESG (sidechain) in Ableton Live

1. Load NOCTURN on a MIDI track and pick the **ESG Ghost Filter** preset.
2. Open the device's sidechain section and select an audio track (drums, vocals, anything).
3. Hold a note, and the filter now breathes with the external audio. Raise **INPUT** to hear the audio itself through the filters, or enable **GATE** to let it trigger notes.

## Building from source

Requirements: Visual Studio 2022 (Desktop C++), CMake 3.22 or newer, and Inno Setup 6 (only needed for the installer).

```powershell
git clone --recursive https://github.com/dmrss04/STUKJE-NOCTURN.git
cd STUKJE-NOCTURN
.\build.ps1 -Installer
```

`build.ps1` builds the VST3 and the standalone app, then runs two checks:

- `MsRenderTest` renders every factory preset offline and flags silence, clipping or NaNs.
- `MsHostTest` loads the built VST3 the way a DAW does, at 44.1, 48 and 96 kHz, and tests state save and restore and the editor.

Finally, it writes the installer to `dist\`.

```
Source/
  SynthEngine.*       voices, modulation, oversampling, effects chain
  dsp/Core.h          oscillators, 35-style HP/LP filters, envelopes
  dsp/Effects.h       drive, ping-pong delay, FDN reverb
  FactoryPresets.cpp  the 31 factory sounds
  ui/                 look and feel, widgets, patch bay
tools/                offline render test, VST3 host test, UI snapshot
installer/            Inno Setup script
```

## Credits

Designed and produced by **Stukje**. Built with [JUCE](https://juce.com). The interface uses the [Inter](https://rsms.me/inter/) typeface (SIL Open Font License).

NOCTURN is an original instrument. Its architecture draws on classic semi-modular monosynth design, but it is not affiliated with, endorsed by, or a recreation of any hardware product. All trademarks belong to their respective owners.

© 2026 Stukje. All rights reserved.
