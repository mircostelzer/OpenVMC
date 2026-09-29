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
: note(note)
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
    g.fillAll (juce::Colours::mediumblue);   // clear the background

    g.setColour (juce::Colours::grey);
    g.drawRect (getLocalBounds(), 1);   // draw an outline around the component

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (14.0f));
    g.drawText ("MidiButton", getLocalBounds(),
                juce::Justification::centred, true);   // draw some placeholder text
}

void MidiButton::resized()
{

}

int MidiButton::getNote()
{
  return note;
}

void MidiButton::mouseDown(const juce::MouseEvent& e)
{
  listeners.call([this](MidiButtonListener& l)
  {
    l.midiButtonPressed(note);
  });
}

void MidiButton::mouseUp(const juce::MouseEvent& e)
{
  listeners.call([this](MidiButtonListener& l)
  { 
    l.midiButtonReleased(note);
  }); 
}