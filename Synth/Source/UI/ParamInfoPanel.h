/*
  ==============================================================================

    ParamInfoPanel.h
    Author: Aitor

    Panel didactico de un componente del synth.
    - Cabecera: titulo + descripcion general del componente.
    - Lista de parametros con cabeceras tipo "> Nombre" (negrita).
    - Al abrir uno, los demas se cierran (solo uno expandido a la vez).
    - Contenido expandido: sangrado a la derecha, con secciones de colores
      (Descripcion, Al subir, Al bajar, Consejos) y sub-items si existen.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../Data/ParamInfoDatabase.h"

class ParamInfoPanel : public juce::Component
{
public:
    ParamInfoPanel();
    ~ParamInfoPanel() override;

    // Carga la info del componente. expandSectionIndex < 0 = todas cerradas.
    void setInfo(const ParamInfoDatabase::ComponentInfo& info, int expandSectionIndex);

    void paint(juce::Graphics&) override;
    void resized() override;
    void mouseDown(const juce::MouseEvent& e) override;

    std::function<void()> onClose;

    int getDesiredHeight() const;

private:
    void rebuildSections();
    void relayout();
    void setExpanded(int sectionIndex);

    // Label clicable, para usarlo como header con fuente bold.
    class ClickableLabel : public juce::Label
    {
    public:
        std::function<void()> onClick;
        void mouseDown(const juce::MouseEvent&) override { if (onClick) onClick(); }
    };

    struct SubItemUI
    {
        juce::String title;
        juce::String body;
        bool expanded = false;
        std::unique_ptr<ClickableLabel> headerBtn;
        std::unique_ptr<juce::Label>     bodyLabel;
    };

    struct SectionUI
    {
        juce::String paramID;
        juce::String header;
        juce::String description;
        juce::String effectUp;
        juce::String effectDown;
        juce::String tips;
        bool expanded = false;

        std::unique_ptr<ClickableLabel> headerBtn;

        // Sub-cabeceras de colores
        std::unique_ptr<juce::Label> descHeaderLabel;
        std::unique_ptr<juce::Label> descBodyLabel;
        std::unique_ptr<juce::Label> upHeaderLabel;
        std::unique_ptr<juce::Label> upBodyLabel;
        std::unique_ptr<juce::Label> downHeaderLabel;
        std::unique_ptr<juce::Label> downBodyLabel;
        std::unique_ptr<juce::Label> tipsHeaderLabel;
        std::unique_ptr<juce::Label> tipsBodyLabel;

        std::vector<SubItemUI> subs;
    };

    juce::Label      titleLabel;
    juce::Label      descLabel;
    juce::TextButton closeBtn { "X" };

    juce::Viewport   viewport;
    juce::Component  contentHolder;
    std::vector<SectionUI> sections;
    int contentHeight = 0;

    // Geometria
    const int paddingX     = 16;
    const int paddingY     = 14;
    const int headerH      = 24;
    const int subHeaderH   = 22;
    const int indentLeft   = 22;   // sangrado del contenido expandido
    const int subIndent    = 18;   // sangrado adicional para sub-items
    const int sectionGap   = 6;
    const int subSectionGap = 8;
    const int colorHeaderH = 16;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ParamInfoPanel)
};
