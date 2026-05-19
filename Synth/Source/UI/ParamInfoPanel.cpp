/*
  ==============================================================================

    ParamInfoPanel.cpp

  ==============================================================================
*/

#include "ParamInfoPanel.h"

namespace
{
    int estimateTextHeight(const juce::String& text, const juce::Font& font, int widthPx)
    {
        if (text.isEmpty() || widthPx <= 0) return 0;
        juce::TextLayout layout;
        juce::AttributedString atr(text);
        atr.setFont(font);
        atr.setJustification(juce::Justification::topLeft);
        atr.setWordWrap(juce::AttributedString::WordWrap::byWord);
        layout.createLayout(atr, (float) widthPx);
        return (int) std::ceil(layout.getHeight()) + 2;
    }

}

ParamInfoPanel::ParamInfoPanel()
{
    titleLabel.setFont(juce::Font(18.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    titleLabel.setJustificationType(juce::Justification::topLeft);
    addAndMakeVisible(titleLabel);

    descLabel.setFont(juce::Font(12.5f));
    descLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    descLabel.setJustificationType(juce::Justification::topLeft);
    addAndMakeVisible(descLabel);

    closeBtn.setColour(juce::TextButton::buttonColourId,  juce::Colour(0xff2a2a3a));
    closeBtn.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    closeBtn.onClick = [this] { if (onClose) onClose(); };
    addAndMakeVisible(closeBtn);

    viewport.setScrollBarsShown(true, false);
    viewport.setViewedComponent(&contentHolder, false);
    viewport.setColour(juce::ScrollBar::thumbColourId, juce::Colour(0xff4a4a6a));
    addAndMakeVisible(viewport);
}

ParamInfoPanel::~ParamInfoPanel() {}

void ParamInfoPanel::setInfo(const ParamInfoDatabase::ComponentInfo& info, int expandSectionIndex)
{
    titleLabel.setText(info.title, juce::dontSendNotification);
    descLabel.setText(info.description, juce::dontSendNotification);

    sections.clear();
    for (int i = 0; i < (int) info.sections.size(); ++i)
    {
        const auto& src = info.sections[(size_t) i];
        SectionUI s;
        s.paramID     = src.paramID;
        s.header      = src.header;
        s.description = src.description;
        s.effectUp    = src.effectUp;
        s.effectDown  = src.effectDown;
        s.tips        = src.tips;
        s.expanded    = (i == expandSectionIndex);

        for (const auto& sub : src.subItems)
        {
            SubItemUI sb;
            sb.title    = sub.title;
            sb.body     = sub.body;
            sb.expanded = false;
            s.subs.push_back(std::move(sb));
        }
        sections.push_back(std::move(s));
    }

    rebuildSections();
    relayout();
}

void ParamInfoPanel::setExpanded(int sectionIndex)
{
    // Solo uno expandido a la vez
    for (int i = 0; i < (int) sections.size(); ++i)
    {
        if (i == sectionIndex)
            sections[(size_t) i].expanded = ! sections[(size_t) i].expanded; // toggle si era el actual
        else
            sections[(size_t) i].expanded = false;

        // Tambien colapsamos los sub-items de las secciones que se cierran
        if (! sections[(size_t) i].expanded)
        {
            for (auto& sub : sections[(size_t) i].subs)
                sub.expanded = false;
        }
    }
    relayout();
}

void ParamInfoPanel::rebuildSections()
{
    contentHolder.removeAllChildren();

    auto makeColoredHeader = [&](std::unique_ptr<juce::Label>& l, const juce::String& text, juce::Colour col)
    {
        l = std::make_unique<juce::Label>();
        l->setText(text, juce::dontSendNotification);
        l->setFont(juce::Font(11.5f, juce::Font::bold));
        l->setColour(juce::Label::textColourId, col);
        l->setJustificationType(juce::Justification::topLeft);
        contentHolder.addAndMakeVisible(*l);
    };
    auto makeBody = [&](std::unique_ptr<juce::Label>& l, juce::Colour col, float fontSize)
    {
        l = std::make_unique<juce::Label>();
        l->setFont(juce::Font(fontSize));
        l->setColour(juce::Label::textColourId, col);
        l->setJustificationType(juce::Justification::topLeft);
        contentHolder.addAndMakeVisible(*l);
    };

    for (int i = 0; i < (int) sections.size(); ++i)
    {
        auto& s = sections[(size_t) i];

        // Header de la seccion (flecha + nombre en negrita, sin fondo)
        s.headerBtn = std::make_unique<ClickableLabel>();
        s.headerBtn->setFont(juce::Font(13.5f, juce::Font::bold));
        s.headerBtn->setColour(juce::Label::textColourId, juce::Colours::white);
        s.headerBtn->setJustificationType(juce::Justification::centredLeft);
        s.headerBtn->setInterceptsMouseClicks(true, false);
        s.headerBtn->onClick = [this, i] { setExpanded(i); };
        contentHolder.addAndMakeVisible(*s.headerBtn);

        // Sub-cabeceras de colores (siempre creadas; se mostraran segun el contenido)
        makeColoredHeader(s.descHeaderLabel,  "Descripcion", juce::Colour(0xff7a9dff));
        makeBody         (s.descBodyLabel,    juce::Colours::lightgrey, 12.0f);
        makeColoredHeader(s.upHeaderLabel,    "Al subir",    juce::Colour(0xff8effc1));
        makeBody         (s.upBodyLabel,      juce::Colour(0xffd0d0d8), 12.0f);
        makeColoredHeader(s.downHeaderLabel,  "Al bajar",    juce::Colour(0xffffaa55));
        makeBody         (s.downBodyLabel,    juce::Colour(0xffd0d0d8), 12.0f);
        makeColoredHeader(s.tipsHeaderLabel,  "Consejos",    juce::Colour(0xfffff066));
        makeBody         (s.tipsBodyLabel,    juce::Colour(0xffd0d0d8), 12.0f);

        s.descBodyLabel ->setText(s.description, juce::dontSendNotification);
        s.upBodyLabel   ->setText(s.effectUp,    juce::dontSendNotification);
        s.downBodyLabel ->setText(s.effectDown,  juce::dontSendNotification);
        s.tipsBodyLabel ->setText(s.tips,        juce::dontSendNotification);

        for (auto& sub : s.subs)
        {
            sub.headerBtn = std::make_unique<ClickableLabel>();
            sub.headerBtn->setFont(juce::Font(12.5f, juce::Font::bold));
            sub.headerBtn->setColour(juce::Label::textColourId, juce::Colour(0xffd0d0d8));
            sub.headerBtn->setJustificationType(juce::Justification::centredLeft);
            sub.headerBtn->setInterceptsMouseClicks(true, false);
            sub.headerBtn->onClick = [this, &sub]
            {
                sub.expanded = ! sub.expanded;
                relayout();
            };
            contentHolder.addAndMakeVisible(*sub.headerBtn);

            sub.bodyLabel = std::make_unique<juce::Label>();
            sub.bodyLabel->setFont(juce::Font(11.5f));
            sub.bodyLabel->setColour(juce::Label::textColourId, juce::Colour(0xffcacad8));
            sub.bodyLabel->setJustificationType(juce::Justification::topLeft);
            sub.bodyLabel->setText(sub.body, juce::dontSendNotification);
            contentHolder.addAndMakeVisible(*sub.bodyLabel);
        }
    }
}

void ParamInfoPanel::relayout()
{
    const int innerWidth = viewport.getWidth() - 16;
    if (innerWidth <= 0) return;

    const juce::Font bodyFont(12.0f);
    const juce::Font subBodyFont(11.5f);
    int y = 0;

    for (auto& s : sections)
    {
        // Cabecera con flecha + nombre en negrita
        const juce::String arrow = s.expanded ? juce::String("v") : juce::String(">");
        s.headerBtn->setText(arrow + "  " + s.header, juce::dontSendNotification);
        s.headerBtn->setBounds(0, y, innerWidth, headerH);
        y += headerH;

        if (s.expanded)
        {
            const int innerLeft = indentLeft;
            const int innerRight = innerWidth - 4;
            const int innerW = innerRight - innerLeft;

            // Descripcion (siempre, si existe)
            if (s.descBodyLabel->getText().isNotEmpty())
            {
                s.descHeaderLabel->setBounds(innerLeft, y, innerW, colorHeaderH);
                s.descHeaderLabel->setVisible(true);
                y += colorHeaderH;

                const int h = estimateTextHeight(s.descBodyLabel->getText(), bodyFont, innerW);
                s.descBodyLabel->setBounds(innerLeft, y, innerW, h);
                s.descBodyLabel->setVisible(true);
                y += h + subSectionGap;
            }
            else
            {
                s.descHeaderLabel->setVisible(false);
                s.descBodyLabel  ->setVisible(false);
            }

            // Al subir (solo si hay)
            if (s.upBodyLabel->getText().isNotEmpty())
            {
                s.upHeaderLabel->setBounds(innerLeft, y, innerW, colorHeaderH);
                s.upHeaderLabel->setVisible(true);
                y += colorHeaderH;

                const int h = estimateTextHeight(s.upBodyLabel->getText(), bodyFont, innerW);
                s.upBodyLabel->setBounds(innerLeft, y, innerW, h);
                s.upBodyLabel->setVisible(true);
                y += h + subSectionGap;
            }
            else
            {
                s.upHeaderLabel->setVisible(false);
                s.upBodyLabel  ->setVisible(false);
            }

            // Al bajar (solo si hay)
            if (s.downBodyLabel->getText().isNotEmpty())
            {
                s.downHeaderLabel->setBounds(innerLeft, y, innerW, colorHeaderH);
                s.downHeaderLabel->setVisible(true);
                y += colorHeaderH;

                const int h = estimateTextHeight(s.downBodyLabel->getText(), bodyFont, innerW);
                s.downBodyLabel->setBounds(innerLeft, y, innerW, h);
                s.downBodyLabel->setVisible(true);
                y += h + subSectionGap;
            }
            else
            {
                s.downHeaderLabel->setVisible(false);
                s.downBodyLabel  ->setVisible(false);
            }

            // Consejos (solo si hay)
            if (s.tipsBodyLabel->getText().isNotEmpty())
            {
                s.tipsHeaderLabel->setBounds(innerLeft, y, innerW, colorHeaderH);
                s.tipsHeaderLabel->setVisible(true);
                y += colorHeaderH;

                const int h = estimateTextHeight(s.tipsBodyLabel->getText(), bodyFont, innerW);
                s.tipsBodyLabel->setBounds(innerLeft, y, innerW, h);
                s.tipsBodyLabel->setVisible(true);
                y += h + subSectionGap;
            }
            else
            {
                s.tipsHeaderLabel->setVisible(false);
                s.tipsBodyLabel  ->setVisible(false);
            }

            // Sub-items (Wave types, Mode types, etc.) - tambien colapsables
            for (auto& sub : s.subs)
            {
                const juce::String subArrow = sub.expanded ? juce::String("v") : juce::String(">");
                sub.headerBtn->setText(subArrow + "  " + sub.title, juce::dontSendNotification);
                sub.headerBtn->setBounds(innerLeft, y, innerW, subHeaderH);
                sub.headerBtn->setVisible(true);
                y += subHeaderH;

                if (sub.expanded)
                {
                    const int subBodyL = innerLeft + subIndent;
                    const int subBodyW = innerRight - subBodyL;
                    const int h = estimateTextHeight(sub.body, subBodyFont, subBodyW);
                    sub.bodyLabel->setBounds(subBodyL, y, subBodyW, h);
                    sub.bodyLabel->setVisible(true);
                    y += h + 4;
                }
                else
                {
                    sub.bodyLabel->setVisible(false);
                }
            }
        }
        else
        {
            // Seccion colapsada: ocultar todo el contenido interno
            s.descHeaderLabel->setVisible(false);
            s.descBodyLabel  ->setVisible(false);
            s.upHeaderLabel  ->setVisible(false);
            s.upBodyLabel    ->setVisible(false);
            s.downHeaderLabel->setVisible(false);
            s.downBodyLabel  ->setVisible(false);
            s.tipsHeaderLabel->setVisible(false);
            s.tipsBodyLabel  ->setVisible(false);

            for (auto& sub : s.subs)
            {
                if (sub.headerBtn) sub.headerBtn->setVisible(false);
                if (sub.bodyLabel) sub.bodyLabel->setVisible(false);
            }
        }

        y += sectionGap;
    }

    contentHeight = y;
    contentHolder.setBounds(0, 0, innerWidth, contentHeight);
}

void ParamInfoPanel::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);

    juce::DropShadow shadow(juce::Colours::black.withAlpha(0.6f), 14, { 0, 4 });
    juce::Path shadowPath;
    shadowPath.addRoundedRectangle(bounds, 10.0f);
    shadow.drawForPath(g, shadowPath);

    juce::ColourGradient bg(juce::Colour(0xff1f1f2e), bounds.getTopLeft(),
                            juce::Colour(0xff15151f), bounds.getBottomRight(), false);
    g.setGradientFill(bg);
    g.fillRoundedRectangle(bounds, 10.0f);

    g.setColour(juce::Colour(0xff7a9dff).withAlpha(0.6f));
    g.drawRoundedRectangle(bounds, 10.0f, 1.5f);
}

void ParamInfoPanel::resized()
{
    auto b = getLocalBounds().reduced(paddingX, paddingY);

    closeBtn.setBounds(getWidth() - 32, 6, 26, 22);

    titleLabel.setBounds(b.removeFromTop(24));
    b.removeFromTop(4);

    const int descH = estimateTextHeight(descLabel.getText(), descLabel.getFont(), b.getWidth());
    descLabel.setBounds(b.removeFromTop(descH));
    b.removeFromTop(10);

    viewport.setBounds(b);
    relayout();
}

void ParamInfoPanel::mouseDown(const juce::MouseEvent&) {}

int ParamInfoPanel::getDesiredHeight() const
{
    const auto width = getWidth() > 0 ? getWidth() - paddingX * 2 : 460;
    const int descH = estimateTextHeight(descLabel.getText(), descLabel.getFont(), width);
    return paddingY + 24 + 4 + descH + 10 + contentHeight + paddingY + 8;
}
