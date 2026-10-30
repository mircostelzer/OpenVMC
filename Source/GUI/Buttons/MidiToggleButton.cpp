/*
  ==============================================================================

    MidiToggleButton.cpp
    Created: 2 Oct 2026 3:01:16pm
    Author:  mirco

  ==============================================================================
*/

#include "MidiToggleButton.h"

/**
 * Initialize the toggle button by either passing a note
 * or a CC number
 */
MidiToggleButton::MidiToggleButton(int value) : MidiButton(value) 
{
  buttonType = ButtonType::Toggle;
  setComponentID("toggle");
  messageType = MidiEditable::MessageType::Note;

  //flip the toggle state and call the clicked() function automatically on mouse down
  setClickingTogglesState(true);
}

void MidiToggleButton::mouseDown(const juce::MouseEvent &e)
{ 
  if (isEditable())
    return;
    
  //allow proper button state management
  MidiButton::mouseDown(e);
  listeners.call([this](MidiButtonListener& l)
    {
      l.toggleButtonPressed(getValue(), getToggleState());
    });
}

void MidiToggleButton::mouseUp(const juce::MouseEvent &e)
{
  if (isEditable()) //Edit mode
  {
    editModeHandler(e);
  }
}