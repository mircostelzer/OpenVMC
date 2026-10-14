/*
  ==============================================================================

    ButtonGroup.cpp
    Created: 11 Sep 2026 3:28:54pm
    Author:  mirco

  ==============================================================================
*/

#include <JuceHeader.h>
#include "ButtonGroup.h"

//==============================================================================

void ButtonGroup::addButton(MidiButton *button)
{
  addElement(button);
  button->addListener(this);
}

void ButtonGroup::midiButtonPressed(int note)
{
  listeners.call([note](MidiButtonListener& l)
  {
    l.midiButtonPressed(note);
  });
}

void ButtonGroup::midiButtonReleased(int note)
{
  listeners.call([note](MidiButtonListener& l)
  {
    l.midiButtonReleased(note);
  });
}

void ButtonGroup::percussionButtonPressed(int note)
{
  listeners.call([note](MidiButtonListener& l)
  {
    l.percussionButtonPressed(note);
  });
}

void ButtonGroup::toggleButtonPressed(int value, bool toggleState)
{
  listeners.call([value, toggleState](MidiButtonListener& l)
  {
    l.toggleButtonPressed(value, toggleState);
  });
}
