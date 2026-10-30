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
    messageType = MidiEditable::MessageType::Note;
  }

void MidiPercussionButton::mouseDown(const juce::MouseEvent &e)
{
  if (isEditable())
    return;
 
  //allow proper button state management
  MidiButton::mouseDown(e);
  listeners.call([this](MidiButtonListener& l)
    {
      l.percussionButtonPressed(getValue());
    });
}

void MidiPercussionButton::mouseUp(const juce::MouseEvent &e)
{
  //allow proper button state management
  MidiButton::mouseDown(e);

  if (isEditable()) //Edit mode
  {
    editModeHandler(e);
  }
}
