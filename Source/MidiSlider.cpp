/*
  ==============================================================================

    MidiSlider.cpp
    Created: 21 Sep 2026 2:54:03pm
    Author:  mirco

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MidiSlider.h"

//==============================================================================
MidiSlider::MidiSlider(int ccType)
: ccType(ccType)
{
  ccVal = 0;
  setRange(0, 127, 1);
  setValue(ccVal);
}

MidiSlider::~MidiSlider()
{
  listeners.clear();
}

void MidiSlider::paint (juce::Graphics& g)
{
  g.fillAll (juce::Colours::mediumblue);   // clear the background

  g.setColour (juce::Colours::grey);
  g.drawRect (getLocalBounds(), 1);   // draw an outline around the component

  g.setColour (juce::Colours::white);
  g.setFont (juce::FontOptions (14.0f));
  g.drawText ("MidiSlider", getLocalBounds(),
              juce::Justification::centred, true);   // draw some placeholder text
}

void MidiSlider::resized()
{
}

void MidiSlider::valueChanged()
{
  ccVal = static_cast<int> (getValue());
  listeners.call([this](MidiListener& l)
  {
    l.sliderValueChanged(ccType, ccVal);
  });
}
