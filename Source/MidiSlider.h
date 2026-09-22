/*
  ==============================================================================

    MidiSlider.h
    Created: 21 Sep 2026 2:54:03pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "MidiListener.h"

//==============================================================================
/*
*/
class MidiSlider  : public juce::Slider
{
public:
    MidiSlider(int ccType);
    ~MidiSlider() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
  juce::ListenerList<MidiListener> listeners;
  int ccType;
  int ccVal;

    void valueChanged() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiSlider)
};
