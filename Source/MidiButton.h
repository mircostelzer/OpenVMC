/*
  ==============================================================================

    MidiButton.h
    Created: 11 Sep 2026 3:20:03pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class MidiButton  : public juce::Component
{
public:
    MidiButton();
    ~MidiButton() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiButton)
};
