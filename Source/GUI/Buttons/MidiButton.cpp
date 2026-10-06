/*
  ==============================================================================

    MidiButton.cpp
    Generic button component that produces MIDI messages
    Created: 11 Sep 2026 3:20:03pm
    Author:  mirco

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MidiButton.h"

//==============================================================================
MidiButton::MidiButton(int note)
: juce::Button(""), note(note), buttonType(ButtonType::NoType)
{
  setOpaque(true);

  setSize(50, 50);
}

MidiButton::~MidiButton()
{
  listeners.clear();
}

void MidiButton::paintButton (juce::Graphics& g, bool 	shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    auto& lookAndFeel = getLookAndFeel();

    lookAndFeel.drawButtonBackground(g, *this, findColour(juce::TextButton::buttonColourId),
        shouldDrawButtonAsHighlighted,
        shouldDrawButtonAsDown);
}


int MidiButton::getNote()
{
  return note;
}