#include "PluginEditor.h"

BassDriveEditor::BassDriveEditor (BassDriveProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    addKnob (drive,   "drive",   "DRIVE",    " %");
    addKnob (tone,    "tone",    "TONE",     " %");
    addKnob (lowKeep, "lowkeep", "LOW KEEP", " %");
    addKnob (punch,   "punch",   "PUNCH",    " %");
    addKnob (mix,     "mix",     "MIX",      " %");
    addKnob (output,  "output",  "OUTPUT",   " dB");

    modeLabel.setText ("MODE", juce::dontSendNotification);
    modeLabel.setJustificationType (juce::Justification::centredRight);
    modeLabel.setColour (juce::Label::textColourId, juce::Colours::white.withAlpha (0.8f));
    modeLabel.setFont (juce::Font (juce::FontOptions (15.0f, juce::Font::bold)));
    addAndMakeVisible (modeLabel);

    modeBox.addItemList ({ "Bass", "Drums" }, 1);
    addAndMakeVisible (modeBox);
    modeAttach = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
        proc.getState(), "mode", modeBox);

    setSize (480, 400);
}

BassDriveEditor::~BassDriveEditor() = default;

void BassDriveEditor::addKnob (Knob& k, const juce::String& paramId, const juce::String& name, const juce::String& suffix)
{
    auto& s = k.slider;
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 22);
    s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff4aa3ff));
    s.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff3a4250));
    s.setColour (juce::Slider::thumbColourId, juce::Colours::white);
    s.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (s);

    k.attach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.getState(), paramId, s);

    s.textFromValueFunction = [suffix] (double v) { return juce::String (v, 1) + suffix; };
    s.valueFromTextFunction = [] (const juce::String& t) { return t.getDoubleValue(); };
    s.updateText();

    k.label.setText (name, juce::dontSendNotification);
    k.label.setJustificationType (juce::Justification::centred);
    k.label.setColour (juce::Label::textColourId, juce::Colours::white.withAlpha (0.8f));
    k.label.setFont (juce::Font (juce::FontOptions (15.0f, juce::Font::bold)));
    addAndMakeVisible (k.label);
}

void BassDriveEditor::paint (juce::Graphics& g)
{
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2b303a), 0.0f, 0.0f,
                                             juce::Colour (0xff14171c), 0.0f, (float) getHeight(), false));
    g.fillAll();

    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (juce::FontOptions (22.0f, juce::Font::bold)));
    g.drawText ("TST BASS & DRUM DRIVER", 20, 12, 300, 30, juce::Justification::centredLeft);
}

void BassDriveEditor::resized()
{
    auto area = getLocalBounds();
    auto header = area.removeFromTop (55);
    header.removeFromRight (20);
    modeBox.setBounds (header.removeFromRight (110).withSizeKeepingCentre (110, 28));
    modeLabel.setBounds (header.removeFromRight (60).withSizeKeepingCentre (60, 28));

    area.reduce (15, 5);
    const int cellW = area.getWidth() / 3;
    const int cellH = area.getHeight() / 2;

    Knob* knobs[6] { &drive, &tone, &lowKeep, &punch, &mix, &output };
    for (int i = 0; i < 6; ++i)
    {
        juce::Rectangle<int> cell (area.getX() + (i % 3) * cellW,
                                   area.getY() + (i / 3) * cellH,
                                   cellW, cellH);
        knobs[i]->label.setBounds (cell.removeFromTop (22));
        knobs[i]->slider.setBounds (cell.reduced (8, 0));
    }
}
