/*
  ==============================================================================

    MidiButton.h
    Created: 11 Sep 2026 3:20:03pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../MidiButtonListener.h"

//==============================================================================
/*
*/
class MidiButton  : public juce::Button
{
public:
    MidiButton(int note);
    ~MidiButton() override;

    void paintButton (juce::Graphics&, bool, bool) override;

    int getNote();

    void addListener(MidiButtonListener* listener) { listeners.add(listener); }

protected:
  int note;
  juce::ListenerList<MidiButtonListener> listeners;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiButton)
};
