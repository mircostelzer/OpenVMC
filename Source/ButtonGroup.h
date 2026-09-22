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
#include "MidiListener.h"

//==============================================================================
/*
*/
class ButtonGroup  : public juce::Component,
                     private MidiListener
{
public:
    ButtonGroup();
    ~ButtonGroup() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    //The button groups forwards the events captured by its buttons to the component that will handle them
    void addListener(MidiListener* listener) { listeners.add(listener); }
    void addButton(MidiButton* button);

private:
  juce::OwnedArray<MidiButton> buttons;
  juce::ListenerList<MidiListener> listeners;

  void midiButtonPressed(int note) override;
  void midiButtonReleased(int note) override;
  void sliderValueChanged(int ccType, int ccVal) override;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ButtonGroup);
};
