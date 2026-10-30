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
  if (isEditable()) //Edit mode
    return;
 
  //Normal behaviour
  //allow proper button state management
  MidiButton::mouseDown(e);
  
  listeners.call([this](MidiButtonListener& l)
  {
    l.midiButtonPressed(value);
  });
}

void MidiNoteButton::mouseUp(const juce::MouseEvent& e)
{
  if (isEditable()) //Edit mode
  {
    editModeHandler(e);
  }
  else //Normal behaviour
  {
    //allow proper button state management
    MidiButton::mouseUp(e);

    listeners.call([this](MidiButtonListener& l)
    { 
      l.midiButtonReleased(value);
    });
  }
}