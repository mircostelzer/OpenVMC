/*
  ==============================================================================

    ButtonGroup.h
    Created: 11 Sep 2026 3:28:54pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "MidiButton.h"

//==============================================================================
/*
*/
class ButtonGroup  : public juce::Component
{
public:
    ButtonGroup();
    ~ButtonGroup() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
  juce::OwnedArray<MidiButton> buttons;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ButtonGroup)
};
