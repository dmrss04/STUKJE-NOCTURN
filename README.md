<p align="center">
  <img src="docs/images/banner.png" alt="Stukje NOCTURN" width="100%">
</p>

<p align="center">
  <img src="docs/images/logo.png" alt="NOCTURN logo" width="96"><br>
  <b>A semi-modular synthesizer for deep, distorted, cinematic techno.</b>
</p>

<p align="center">
  <a href="https://github.com/dmrss04/STUKJE-NOCTURN/releases/latest"><img alt="Download" src="https://img.shields.io/badge/download-v1.1.0-a066ff?style=for-the-badge"></a>
  <img alt="Format" src="https://img.shields.io/badge/format-VST3%20%7C%20Standalone-15151c?style=for-the-badge">
  <img alt="Platform" src="https://img.shields.io/badge/platform-Windows%20x64-15151c?style=for-the-badge">
  <img alt="Built with JUCE" src="https://img.shields.io/badge/built%20with-JUCE%208-38e6ff?style=for-the-badge&labelColor=15151c">
</p>

---

**NOCTURN** is a dual-oscillator, semi-modular synthesizer built around a pair of screaming two-pole filters and a virtual cable patch bay. It was designed for the darker end of electronic music: the menacing, overdriven basses and leads of industrial techno, and the vast, glowing pads and arpeggios of cinematic melodic techno.

It ships with **40 factory presets**, a built-in **arpeggiator**, and an original interface styled like worn, machined metal hardware, with a single violet accent (red and a light finish are one click away).

<p align="center">
  <img src="docs/images/screenshot.png" alt="NOCTURN interface" width="100%">
</p>

## Highlights

- **Two oscillators with character.** Saw, variable pulse, triangle and noise on VCO I. Saw, square, narrow pulse, triangle and a **ring modulator** on VCO II, with **hard sync**, semitone and fine tuning, plus a sub-oscillator and analog-style drift.
- **Aggressive HP → LP filters.** Two zero-delay-feedback, "35"-style two-pole filters in series, with saturation inside the feedback loop. Push the peak and they scream, then self-oscillate.
- **Patch bay with real cables.** Drag a cable from any of 10 outputs to any of 14 inputs, with up to 8 cables at once. Each cable has its own depth, and a pulse travels along it while it's modulating.
- **External Signal Processor (ESG).** Feed any track in through the sidechain to use it as an envelope follower, run it through the filters, or let it trigger notes.
- **Mono, legato or 8-voice poly**, with up to **4× unison** (detune and stereo spread) and pitch bend.
- **Glide with two modes.** *Always* glides every note. *Legato* only slides between overlapping notes, for classic acid slides.
- **Built-in arpeggiator.** Up, down, up/down, random and as-played, across 1 to 4 octaves. Rate is synced to the host (1/4 to 1/32, triplets and dotted), with gate, swing and latch. A gate of 100% ties notes, so they slide in legato mode.
- **Built-in effects:** drive (Warm, Hard, Fold, Crush), stereo chorus, tempo-synced ping-pong delay, and a large 8-line FDN reverb.
- **2× oversampled** voice and drive path, a soft output ceiling and a DC blocker, so the filters can go wild without wrecking your mix.
- **Hardware-style interface:** brushed and worn metal plates, screws, machined knobs with LED rings and hex-nut patch jacks. It resizes from 60% to 160%, and includes live filter-response and envelope displays, an oscilloscope and a playable keyboard.

## Themes

Click the **NOCTURN** nameplate to switch the accent colour (**violet** or **red**) and the finish (**dark** or **light** brushed aluminium). Your choice is remembered for every instance.

<p align="center">
  <img src="docs/images/theme-violet.png" alt="Violet, dark" width="32%">
  <img src="docs/images/theme-red.png" alt="Red, dark" width="32%">
  <img src="docs/images/theme-light.png" alt="Violet, light" width="32%">
</p>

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

## Perform: glide and arpeggiator

<p align="center">
  <img src="docs/images/perform.png" alt="Perform panel" width="85%">
</p>

| Control | What it does |
|---|---|
| **Glide** + **Always / Legato** | Portamento time, and whether every note glides or only overlapping (legato) notes slide. |
| **ARP** / **LATCH** | Switches the arpeggiator on. Latch keeps the pattern running after you let go of the keys, and a new chord replaces it. |
| **Mode** | Up, Down, Up/Down, Random, Order (as played). |
| **Octaves** | Spreads the pattern across 1 to 4 octaves. |
| **Rate** | Step length, synced to the host tempo. The first note sounds the moment you press a key, and the pattern then locks to the grid. |
| **Gate** / **Swing** | Note length (100% = tied, so notes slide in legato mode) and shuffle on every second step. |

Try **Acid Liturgy**, **Funeral 303** or **Leather Arp**, hold a chord, and you're there.

## Factory presets

| Bass | Acid | Arp | Lead | Pad | Sequence | FX |
|---|---|---|---|---|---|---|
| Obsidian Bass | Acid Liturgy ⟳ | Leather Arp ⟳ | Chrome Saw | Midnight Choir | Lunar Arp | Sample & Dread |
| Black Leather | Funeral 303 ⟳ | Chrome Sequencer ⟳ | Sirens of Ash | Cold Monolith | Black Glass Pluck | Turbine Rise |
| Sub Pressure | Rave Inquisition ⟳ | Black Mass Arp ⟳ | Industrial Hook | Ether Cathedral | Pulse Engine | ESG Ghost Filter |
| Acid Cathedral | Hydraulic Acid | Steel Pulse Arp ⟳ | Anymatic Lead | Ashfall | Gesture Stab | Static Wind |
| Rubber Gate | | Gothic Stab Arp ⟳ | Mono Razor | Velour Dark | Hollow Ticks | Drone Ritual |
| Iron Pulse | | | Velvet Knife | Abyss Strings | Neon Sequence | |
| Nocturn Reese | | | | | | |
| Thump Engine | | | | | | |

⟳ = the arpeggiator is on: hold a chord.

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
  SynthEngine.*       voices, modulation, arpeggiator, oversampling, effects chain
  dsp/Core.h          oscillators, 35-style HP/LP filters, envelopes
  dsp/Effects.h       drive, ping-pong delay, FDN reverb
  FactoryPresets.cpp  the 40 factory sounds
  ui/                 look and feel, metal rendering, widgets, patch bay
tools/                offline render test, VST3 host test, UI snapshot, banner script
installer/            Inno Setup script
```

## Credits

Designed and produced by **Stukje**. Built with [JUCE](https://juce.com). The interface uses the [Inter](https://rsms.me/inter/) typeface (SIL Open Font License).

NOCTURN is an original instrument. Its architecture draws on classic semi-modular monosynth design, but it is not affiliated with, endorsed by, or a recreation of any hardware product. All trademarks belong to their respective owners.

© 2026 Stukje. All rights reserved.
