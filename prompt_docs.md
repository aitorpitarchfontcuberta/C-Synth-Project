Generate two separate, highly detailed text files in the root directory of the project: `Manual_Usuario.txt` and `Documentacion_Tecnica.txt`. Both must be written in Spanish. Follow the strict requirements below for each document.

---

### DOCUMENT 1: `Manual_Usuario.txt`
**Target Audience:** Music producers and sound designers.
**Tone:** Instructive, clear, and focused on practical usage.
**Instructions:** Exclude source code details. Focus exclusively on user parameters, sonic results, and workflow.

Structure the file as follows:
1. **Introducción:** Short overview of the didactic subtractive synthesizer.
2. **Arquitectura del Flujo de Señal:** High-level walkthrough of how sound travels from oscillators to the master output.
3. **Guía de Paneles de Control (Sección por Sección):**
   - Detailed breakdown of OSC 1 and OSC 2 (waveforms, combinations, dynamic visualizer feedback).
   - Mixer section (including the crossfading functionality of the Osc Mix knob).
   - LFO 1 & 2 (routing, rate, shape controls).
   - MOD ENV & AMP ENV (Attack, Decay, Sustain, Release curves and target destinations).
   - Filter section (Cutoff, Resonance, and how to read the frequency response curve).
   - Effects Chain (Chorus, Delay, Reverb settings).
   - Master Section.
4. **Sistema de Información de Parámetros (Click Derecho):** Explain how the user can right-click any parameter to get an overlay detailing its purpose and synthesis theory.
5. **Gestión de Presets:** How to load factory presets, use the quick navigation arrows, and save/manage user presets via the Preset Bar.

---

### DOCUMENT 2: `Documentacion_Tecnica.txt`
**Target Audience:** Academic engineers and university-level DSP evaluators.
**Tone:** Rigorous, formal, and mathematically precise.
**Instructions:** All mathematical formulas, filters, and DSP operations must be written in explicit LaTeX format (e.g., uses of \\frac, \\omega, \\sin, etc.). Propose clear visual block diagrams using explicit placeholders where a structural graphic would maximize comprehension.

Structure the file as follows:
1. **Introducción y Arquitectura General:** Technical design goals of the JUCE application.
2. **Procesamiento de Voz y Generación de Señal (`SynthVoice` & `OscData`):**
   - Mathematical modeling of the oscillators.
   - Polyphony management (8 voices) and unison modeling up to 7 instances + sub-oscillator.
   - Mathematical definitions for oscillator combination operations: Mix, Ring Modulation, Hard Sync, and Frequency Modulation (FM). Include equations in LaTeX.
   - *[Placeholder Recommendation]:* Suggest where to insert a signal flow block diagram for a single voice.
3. **Modulación por Baja Frecuencia y Envolventes:**
   - DSP equations governing the LFO phase accumulation.
   - ADSR envelope generation curve math, highlighting why a skew factor of 0.5 is applied to achieve a logarithmic natural feel on the `NormalisableRange`.
4. **Procesamiento de Filtrado (`FilterComponent` / DSP):**
   - Transfer functions or digital filter equations used for the Cutoff and Resonance behavior.
   - Calculation of the frequency response curve array plotted on the UI GUI.
   - *[Placeholder Recommendation]:* Suggest where to insert a frequency response graph.
5. **Cadena de Efectos Espaciales y Temporales (`EffectsChain`):**
   - Engineering breakdowns of the serial processing: `juce::dsp` Chorus -> Delay -> Reverb. Include delay line math or feedback matrix logic if applicable.
   - *[Placeholder Recommendation]:* Suggest where to insert a flowchart showing the serial routing of the multi-FX chain.
6. **Sincronización Inter-Thread y Visualización Eficiente:**
   - Deep dive into the lock-free Single-Producer Single-Consumer ring buffer (`ScopeBuffer`) architecture used to pipe audio thread data into the GUI thread safely without blocking.

Execute the generation of both complete files immediately. Ensure maximum depth and analytical detail for all sections.
