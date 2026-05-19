/*
  ==============================================================================

    ParamInfoDatabase.h
    Author: Aitor

    Base de datos de informacion didactica organizada por COMPONENTE.
    Cada componente tiene su descripcion general y una lista de secciones,
    una por parametro. Cada seccion contiene description, effectUp, effectDown
    y tips. Algunas secciones tienen sub-items colapsables (ej: tipos de onda).

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace ParamInfoDatabase {

struct SubItem
{
    juce::String title;
    juce::String body;
};

struct Section
{
    juce::String paramID;        // ID del APVTS asociado (opcional)
    juce::String header;         // titulo de la seccion (ej: "Octave")
    juce::String description;    // descripcion general
    juce::String effectUp;       // efecto al subir (solo knobs continuos)
    juce::String effectDown;     // efecto al bajar (solo knobs continuos)
    juce::String tips;           // consejos / casos de uso
    std::vector<SubItem> subItems; // opcional: sub-secciones colapsables
};

struct ComponentInfo
{
    juce::String key;            // "OSC", "MIXER", "LFO", "MENV"
    juce::String title;          // "Oscillator", "Mixer", "LFO"
    juce::String description;    // descripcion general del componente
    std::vector<Section> sections;
};

// Obtiene la info de un componente por su clave. nullptr si no existe.
const ComponentInfo* getComponentInfo(const juce::String& componentKey);

// Resultado de buscar a que componente y seccion pertenece un paramID.
struct ParamLocation
{
    juce::String componentKey;
    int          sectionIndex = -1;
    bool isValid() const { return componentKey.isNotEmpty(); }
};

ParamLocation findParam(const juce::String& paramID);

} // namespace ParamInfoDatabase
