/*
  ==============================================================================

    MidiPercussionButton.cpp
    Created: 2 Oct 2026 11:09:56am
    Author:  mirco

  ==============================================================================
*/

#include "MidiPercussionButton.h"

MidiPercussionButton::MidiPercussionButton(int note) : MidiButton(note) 
  {
    buttonType = ButtonType::Percussion;
    setComponentID("percussion");

    onClick = [this]
    {
      listeners.call([this](MidiButtonListener& l)
      {
        l.percussionButtonPressed(getValue());
      });
    };
  }