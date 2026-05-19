/*
  ==============================================================================

    ParamInfoManager.h
    Author: Aitor

    Gestor del sistema de informacion didactica.
    - attachTo(slider/combo, paramID): click derecho abre el panel del
      componente con la seccion del parametro expandida.
    - attachComponentBackground(component, componentKey): click derecho en
      el "fondo" del componente abre el panel del componente con todas las
      secciones cerradas.

    Usa prefijos en componentID ('P:' para parametros, 'C:' para fondo) para
    distinguir entre ambos casos.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "ParamInfoPanel.h"

class ParamInfoManager : public juce::MouseListener
{
public:
    ParamInfoManager();
    ~ParamInfoManager() override;

    void setParentForPanel(juce::Component* parent);

    // Registra un control individual (slider, combo). Click derecho abrira
    // el panel del componente con la seccion correspondiente expandida.
    void attachTo(juce::Component& target, const juce::String& paramID);

    // Registra el "fondo" de un componente. Click derecho en una zona del
    // componente que no este capturada por un hijo, abrira el panel con
    // todas las secciones cerradas.
    void attachComponentBackground(juce::Component& target, const juce::String& componentKey);

    void closePanel();

private:
    void mouseDown(const juce::MouseEvent& e) override;
    void showPanelForParam(const juce::String& paramID, const juce::MouseEvent& e);
    void showPanelForComponent(const juce::String& componentKey, const juce::MouseEvent& e);
    void showPanelInternal(const juce::String& componentKey, int sectionIndex,
                           const juce::MouseEvent& sourceEvent);

    juce::Component* parentForPanel = nullptr;
    std::unique_ptr<ParamInfoPanel> currentPanel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ParamInfoManager)
};
