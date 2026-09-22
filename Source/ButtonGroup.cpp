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

  setSize(600, 50);
}

ButtonGroup::~ButtonGroup()
{
  listeners.clear();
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

void ButtonGroup::addButton(MidiButton* button)
{
  buttons.add(button);
  addAndMakeVisible(button);
  button->addListener(this);
}

void ButtonGroup::resized()
{
  int buttonsNum = buttons.size();

  if (buttonsNum > 0)
  {
    int buttonWidth = static_cast<int> (getWidth()/buttonsNum);
  
    for (int i=0; i<buttonsNum; i++)
    {
      buttons[i]->setBounds(i*buttonWidth, 0, buttonWidth, getHeight());
    }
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

void ButtonGroup::sliderValueChanged(int ccType, int ccVal)
{
  listeners.call([ccType, ccVal](MidiListener& l)
  {
    l.sliderValueChanged(ccType, ccVal);
  });
}
