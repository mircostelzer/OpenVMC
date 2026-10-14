/*
  ==============================================================================

    MidiPercussionButton.cpp
    Created: 2 Oct 2026 11:09:56am
    Author:  mirco

  ==============================================================================
*/

#include "MidiPercussionButton.h"

void MidiPercussionButton::mouseDown(const juce::MouseEvent& e)
{
  listeners.call([this](MidiButtonListener& l)
  {
    l.percussionButtonPressed(value);
  });
}