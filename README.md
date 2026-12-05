# RMX Virtual — prototype 0.1

This is the initial JUCE source project for a macOS AU/VST3 audio-effect plugin inspired by classic DJ performance-effects hardware. It does not use Pioneer branding or proprietary firmware, samples, or artwork.

## What is in this prototype

- AU and VST3 targets for macOS.
- A custom dark performance-hardware-style interface.
- Working parameter controls for master, noise, echo, spiral, reverb, low/mid/high, rhythm, release and drum level.
- Hold, mute, overdub and quantize parameter switches.
- Initial MIDI drum trigger map:
  - MIDI note 36 (C1): Kick
  - MIDI note 38 (D1): Snare
  - MIDI note 39 (Eb1): Clap
  - MIDI note 42 (F#1): Closed hi-hat
- Plugin state is saved with the DAW project.

## Important prototype limitations

This is a development starter, not a finished RMX-1000 recreation. The current DSP blocks are deliberately simple first-pass implementations. The full hardware-accurate effect algorithms, exact rhythm engine, sample-bank editing, MIDI learn, tempo/host-sync timing, oversampling, latency reporting, preset browser, and detailed panel artwork still need implementation and testing. The UI controls shown are connected to parameters, but not every control represents a separate original hardware function yet.

The kick/snare/clap/hat sounds are synthesized placeholders, not samples copied from Pioneer hardware.

## Build on macOS

1. Install Xcode from the Mac App Store and open it once to finish setup.
2. Install CMake (for example with Homebrew: `brew install cmake`) and Git.
3. Open Terminal and change directory into this project.
4. Run:

   ```bash
   cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
   cmake --build build --config Release
   ```

5. The AU and VST3 bundles will be produced under the build tree. Copy the resulting bundles to:
   - `~/Library/Audio/Plug-Ins/Components` (AU)
   - `~/Library/Audio/Plug-Ins/VST3` (VST3)

6. Restart Ableton Live and rescan plug-ins in Settings > Plug-Ins.

CMake downloads JUCE 8.0.6 during configuration, so the first build requires an internet connection.

## MIDI

Track input MIDI to the plugin's MIDI input. The exact routing depends on the Ableton Live version and track configuration. The four note numbers above are the prototype's drum triggers. Full MIDI learn and CC mapping are planned for a later milestone.
