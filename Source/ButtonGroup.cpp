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
ButtonGroup::ButtonGroup()
{
  setOpaque(true);

  //test
  for (int i=0; i<5; i++)
  {
    auto* button = buttons.add(new MidiButton(i));
    addAndMakeVisible(button);

    button->addListener(this);
  }

  setSize(800, 50);
}

ButtonGroup::~ButtonGroup()
{
}

void ButtonGroup::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));   // clear the background

    g.setColour (juce::Colours::grey);
    g.drawRect (getLocalBounds(), 1);   // draw an outline around the component

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (14.0f));
    g.drawText ("ButtonGroup", getLocalBounds(),
                juce::Justification::centredTop, true);   // draw some placeholder text
}

void ButtonGroup::resized()
{
  int buttonsNum = buttons.size();

  int buttonWidth = static_cast<int> (getWidth()/buttonsNum);

  for (int i=0; i<buttonsNum; i++)
  {
    buttons[i]->setBounds(i*buttonWidth, 0, buttonWidth, getHeight());
  }
}

void ButtonGroup::midiButtonPressed(int note)
{
  listeners.call([note](MidiListener& l)
  {
    l.midiButtonPressed(note);
  });
}

void ButtonGroup::midiButtonReleased(int note)
{
  listeners.call([note](MidiListener& l)
  {
    l.midiButtonReleased(note);
  });
}
