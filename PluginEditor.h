#pragma once

#include "PluginProcessor.h"

class BassDriveEditor : public juce::AudioProcessorEditor
{
public:
    explicit BassDriveEditor (BassDriveProcessor&);
    ~BassDriveEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attach;
    };

    void addKnob (Knob& k, const juce::String& paramId, const juce::String& name, const juce::String& suffix);

    BassDriveProcessor& proc;

    Knob drive, tone, lowKeep, punch, mix, output;

    juce::Label modeLabel;
    juce::ComboBox modeBox;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modeAttach;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BassDriveEditor)
};
