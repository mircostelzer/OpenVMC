/*
  ==============================================================================

    MidiToggleButton.cpp
    Created: 2 Oct 2026 3:01:16pm
    Author:  mirco

  ==============================================================================
*/

#include "MidiToggleButton.h"

void MidiToggleButton::mouseDown(const juce::MouseEvent& e)
{
  /*
   * We need to flip the toggle state manually with a dedicated variable,
   * since the default JUCE methods won't flip the state before the
   * mouseDown() callback, but only before the clicked() one
  */
  toggleState = !toggleState;
  listeners.call([this](MidiButtonListener& l)
  {
    l.toggleButtonPressed(note, toggleState);
  });
}