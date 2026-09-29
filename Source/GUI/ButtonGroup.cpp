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
