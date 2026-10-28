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
#include "../MidiEditable.h"

//==============================================================================
/** 
 * @brief Abstract representation of a generic MIDI button
 */
class MidiButton : public juce::Button,
                   protected MidiEditable
{
public:
    MidiButton(int value, int velocity = 100);
    ~MidiButton() override
    {
      listeners.clear();
    }

    void paintButton (juce::Graphics&, bool, bool) override;

    void addListener(MidiButtonListener* listener) { listeners.add(listener); }

  //Expose the button type to draw customized look and feel
  enum class ButtonType 
  {
    Note,
    Percussion,
    Toggle,
    NoType
  };

  /*
    =================================================
    Getters and setters
    =================================================
  */

  ButtonType getButtonType() { return buttonType; }

  int getValue() override { return value; }

  void setValue(int newValue) override { value = newValue; }

  int getVelocity() override { return velocity; }

  void setVelocity(int newVelocity) override { velocity = newVelocity; }

  bool isEditable() { return editable; }

  void setEditable(bool newEditable) { editable = newEditable; }

protected:

  //can be a note or a CC number
  int value;
  int velocity;
  juce::ListenerList<MidiButtonListener> listeners;
  ButtonType buttonType;

  //flag used when switching to edit mode
  bool editable = false;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiButton)
};
