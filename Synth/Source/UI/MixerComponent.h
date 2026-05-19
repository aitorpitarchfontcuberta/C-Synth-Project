/*
  ==============================================================================

    MixerComponent.h

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "MixBarVisualizer.h"
#include "MixerVisualizer.h"

class ParamInfoManager;

// Custom LookAndFeel for the Osc Mix knob.
// Active arc (start → value) = Orange; remaining arc (value → end) = Blue.
// All proportions match JUCE LookAndFeel_V4 exactly so the knob looks identical to its peers.
class MixKnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float startAngle, float endAngle,
                          juce::Slider& slider) override
    {
        // Same geometry as LookAndFeel_V4::drawRotarySlider
        auto bounds   = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(10);
        const float radius    = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
        const float toAngle   = startAngle + sliderPos * (endAngle - startAngle);
        const float lineW     = juce::jmin(8.0f, radius * 0.5f);
        const float arcRadius = radius - lineW * 0.5f;
        const float cx        = bounds.getCentreX();
        const float cy        = bounds.getCentreY();

        // Active range (start → current value): Orange
        {
            juce::Path arc;
            arc.addCentredArc(cx, cy, arcRadius, arcRadius, 0.0f, startAngle, toAngle, true);
            g.setColour(juce::Colours::orange);
            g.strokePath(arc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        // Remaining range (current value → end): Blue
        {
            juce::Path arc;
            arc.addCentredArc(cx, cy, arcRadius, arcRadius, 0.0f, toAngle, endAngle, true);
            g.setColour(juce::Colour(0xff4d88ff));
            g.strokePath(arc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        // Indicator circle — same size and colour as standard V4 thumb
        const float thumbW = lineW * 2.0f;
        const juce::Point<float> thumbPt(
            cx + arcRadius * std::cos(toAngle - juce::MathConstants<float>::halfPi),
            cy + arcRadius * std::sin(toAngle - juce::MathConstants<float>::halfPi));
        g.setColour(slider.findColour(juce::Slider::thumbColourId));
        g.fillEllipse(juce::Rectangle<float>(thumbW, thumbW).withCentre(thumbPt));
    }
};

class MixerComponent : public juce::Component
{
public:
    MixerComponent(juce::AudioProcessorValueTreeState& apvts,
                   ParamInfoManager* infoManager = nullptr);
    ~MixerComponent() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void setSliderParams(juce::Slider& s, juce::Colour colour);
    void setLabelParams(juce::Label& l, const juce::String& t);

    MixKnobLookAndFeel mixKnobLnf;

    juce::Label titleLabel;
    std::unique_ptr<MixerVisualizer> mixerVis;
    std::unique_ptr<MixBarVisualizer> mixBar;

    // Mix + Mode + FM
    juce::Slider mixSlider, fmSlider, subLevelSlider;
    juce::Label  mixLabel,  fmLabel,  subLevelLabel;

    juce::Label modeLabel, subWaveLabel;
    juce::ComboBox modeBox, subWaveBox;

    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    using CA = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<SA> mixA, fmA, subLevelA;
    std::unique_ptr<CA> modeA, subWaveA;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MixerComponent)
};
