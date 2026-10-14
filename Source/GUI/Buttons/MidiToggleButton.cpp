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

    //flip the toggle state and call the clicked() function automatically on mouse down
    setClickingTogglesState(true);
    setTriggeredOnMouseDown(true);

    onClick = [this]
      {
        listeners.call([this](MidiButtonListener& l)
        {
          l.toggleButtonPressed(getValue(), getToggleState());
        });
      };
  }