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

/**
 * Initialize the generic button with an initial value
 * @param value integer from 0 to 127, can represent a note
 * or a CC number
 */
MidiButton::MidiButton(int value)
: juce::Button(""), value(value), buttonType(ButtonType::NoType)
{
  setOpaque(true);

  setSize(50, 50);

  setTriggeredOnMouseDown(true);
}

MidiButton::~MidiButton()
{
  listeners.clear();
}

/**
 * The function needs to be overriden from the generic Juce button.
 * We hence take the custom LookAndFeel class and use it to draw
 * the button based on their type
 */
void MidiButton::paintButton (juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    auto& lookAndFeel = getLookAndFeel();

    lookAndFeel.drawButtonBackground(g, *this, findColour(juce::TextButton::buttonColourId),
        shouldDrawButtonAsHighlighted,
        shouldDrawButtonAsDown);
}


int MidiButton::getValue()
{
  return value;
}