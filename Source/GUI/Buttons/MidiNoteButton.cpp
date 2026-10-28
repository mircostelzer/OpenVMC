/*
  ==============================================================================

    MidiNoteButton.cpp
    Created: 2 Oct 2026 11:09:05am
    Author:  mirco

  ==============================================================================
*/

#include "MidiNoteButton.h"

void MidiNoteButton::mouseDown(const juce::MouseEvent& e)
{
  //allow proper button state management
  MidiButton::mouseDown(e);

  if (isEditable()) //Edit mode
    return;
  
  //Normal behaviour 
  listeners.call([this](MidiButtonListener& l)
  {
    l.midiButtonPressed(value);
  });
}

void MidiNoteButton::mouseUp(const juce::MouseEvent& e)
{
  //allow proper button state management
  MidiButton::mouseUp(e);

  if (isEditable()) //Edit mode
  {
    editModeHandler(e);
  }
  else //Normal behaviour
  {
    listeners.call([this](MidiButtonListener& l)
    { 
      l.midiButtonReleased(value);
    });
  }
}