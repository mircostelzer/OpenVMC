/*
  ==============================================================================

    MidiButton.h
    Created: 11 Sep 2026 3:20:03pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "MidiListener.h"

//==============================================================================
/*
*/
class MidiButton  : public juce::TextButton
{
public:
    MidiButton(int note);
    ~MidiButton() override;

    void paintButton (juce::Graphics&, bool, bool) override;
    void resized() override;

    int getNote();

    void addListener(MidiListener* listener) { listeners.add(listener); }

private:
  int note;
  juce::ListenerList<MidiListener> listeners;

  void mouseDown(const juce::MouseEvent& e) override;

  void mouseUp(const juce::MouseEvent& e) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiButton)
};
