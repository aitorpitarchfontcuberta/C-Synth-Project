# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project overview

A JUCE-based VST3 synthesizer plugin built with Visual Studio 2026 on Windows. The plugin is a didactic subtractive synthesizer designed to teach synthesis concepts through real-time visualizers and a right-click parameter info system.

## Building

Open `Synth/Builds/VisualStudio2026/Synth.sln` in Visual Studio and build. There is no separate configure step — the JUCE `JuceLibraryCode/` amalgamation files are already generated and checked in.

There are no automated tests. Verification is done by loading the VST3 in a DAW or the JUCE AudioPluginHost.

## Architecture

### Audio thread (`PluginProcessor.cpp`)

`SynthAudioProcessor` owns a `juce::Synthesiser` (8 voices of `SynthVoice`) and an `EffectsChain`. Every `processBlock()` call:

1. Reads **all** APVTS parameters once via `getRawParameterValue()->load()`.
2. Pushes those values to every `SynthVoice` via `setXxx()` methods — voices cache parameters and apply them during rendering.
3. Calls `synth.renderNextBlock()`.
4. Passes the mixed buffer through `EffectsChain` (Chorus → Delay → Reverb using `juce::dsp` primitives).
5. Pushes samples into `ScopeBuffer` (a lock-free SPSC ring buffer) for the GUI visualizers.

### Voice rendering (`SynthVoice.cpp`)

Each `SynthVoice` holds up to 7 `OscData` instances per oscillator (for unison) plus an `OscData` sub-oscillator, two `LfoData`, a `ModEnv` (`AdsrData`), and a `FilterData`. Rendering is sample-by-sample inside `renderNextBlock()`:

- `OscData` uses phase accumulation with **PolyBLEP anti-aliasing**.
- The four oscillator combination modes (Mix, Ring, Sync, FM) are implemented directly in `SynthVoice::renderNextBlock()`.
- Modulation sources (LFO1, LFO2, ModEnv) are summed per-sample and applied to destinations (Pitch, PW, Amp, Mix, FM Amt, Cutoff, Reso) via `applyModulationsForSample()`.
- Filter key-tracking offsets the cutoff in semitones from the played MIDI note.
- Glide uses `juce::SmoothedValue<float>` on pitch in semitones.

### Parameters (APVTS)

All parameters are declared in `SynthAudioProcessor::createParams()` in `PluginProcessor.cpp`. This is the single source of truth for parameter IDs and ranges. The string IDs (e.g. `"OSC1WAVETYPE"`, `"FILTER_CUTOFF"`) are used directly throughout the codebase — there is no separate constants file.

Plugin state is serialized as XML via `getStateInformation` / `setStateInformation`.

### GUI structure (`PluginEditor.h/.cpp`)

The editor is organized as a `juce::TabbedComponent` with five pages defined as inner classes inside `SynthAudioProcessorEditor`:

| Page class | Tab label | Contents |
|---|---|---|
| `OscillatorsPage` | Oscillators | `OscComponent` × 2, `MixerComponent` |
| `ModulationPage` | Modulation | `LfoComponent` × 2, `ModEnvComponent` |
| `MasterEnvelopePage` | Master/Env | `MasterComponent`, `AdsrComponent` |
| `FilterPage` | Filter | `FilterComponent` |
| `FxPage` | FX | `FxComponent` |

Below the tabs is a second `TabbedComponent` (`outputTabs`) with `OscilloscopeComponent` and `SpectrumComponent`, both reading from the shared `ScopeBuffer`. A `PresetBarComponent` sits at the very top.

UI components live in `Source/UI/`. Each component wires its sliders and combo boxes to the APVTS via `juce::AudioProcessorValueTreeState::SliderAttachment` / `ComboBoxAttachment`.

### Didactic info system (`ParamInfoDatabase`, `ParamInfoManager`, `ParamInfoPanel`)

Right-clicking any knob or combo box opens a floating `ParamInfoPanel` with structured info (description, effect-up/down, tips, collapsible sub-items). The flow is:

1. Each UI component calls `infoManager.attachTo(control, "PARAM_ID")` and `infoManager.attachComponentBackground(*this, "COMPONENT_KEY")` during construction.
2. `ParamInfoManager` (a `juce::MouseListener`) intercepts right-clicks and resolves the param ID → component key + section index via `ParamInfoDatabase::findParam()`.
3. `ParamInfoDatabase` is a static registry of `ComponentInfo` structs keyed by component strings like `"OSC"`, `"MIXER"`, `"LFO"`, `"MENV"`, `"FILTER"`, `"FX"`.
4. A single `ParamInfoPanel` is created and destroyed per interaction; it is added to the top-level editor as an overlay.

When adding a new parameter with right-click info, update **both** `createParams()` in `PluginProcessor.cpp` and `ParamInfoDatabase.cpp`.

### Presets (`PresetManager`, `FactoryPresets`)

Factory presets are hardcoded in `FactoryPresets.cpp`. User presets are saved as XML files via the APVTS `copyState()` / `replaceState()` mechanism. `PresetManager` listens to all APVTS parameters to track the `dirty` flag. The preset bar (`PresetBarComponent`) provides prev/next/save/save-as UI.

## Key conventions

- Parameters are read once per block in `processBlock()` and pushed to voices — never read APVTS values inside `renderNextBlock()`.
- The `ScopeBuffer` is the only data path from the audio thread to the GUI; do not add other shared mutable state without careful synchronization.
- Oscillator combination logic (Mix/Ring/Sync/FM) lives in `SynthVoice`, not in `OscData`. `OscData` is purely a single-oscillator phase source.
- ADSR timing uses a skew factor of `0.5` on `NormalisableRange` so the knob feels logarithmic.
