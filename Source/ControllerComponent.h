/*
  ==============================================================================

    ControllerComponent.h
    Created: 4 Sep 2026 2:39:24pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class ControllerComponent  : public juce::Component
{
public:
    ControllerComponent();
    ~ControllerComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    std::unique_ptr<juce::MidiOutput> virtualOutput;


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ControllerComponent)
};
