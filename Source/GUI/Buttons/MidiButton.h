/*
  ==============================================================================

    MidiButton.h
    Created: 11 Sep 2026 3:20:03pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../../MidiButtonListener.h"

//==============================================================================
/** 
 * @brief Abstract representation of a generic MIDI button
 */
class MidiButton  : public juce::Button
{
public:
    MidiButton(int value);
    ~MidiButton() override;

    void paintButton (juce::Graphics&, bool, bool) override;

    int getValue();

    void addListener(MidiButtonListener* listener) { listeners.add(listener); }

  //Expose the button type to draw customized look and feel
  enum class ButtonType 
  {
    Note,
    Percussion,
    Toggle,
    NoType
  };

  ButtonType getButtonType() { return buttonType; }

protected:
  //can be a note or a CC number
  int value;
  juce::ListenerList<MidiButtonListener> listeners;
  ButtonType buttonType;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiButton)
};
