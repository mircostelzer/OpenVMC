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
  setTextBoxStyle(juce::Slider::TextBoxBelow, true, 50, 10);
  setSliderStyle(juce::Slider::RotaryVerticalDrag);
}

MidiSlider::~MidiSlider()
{
  listeners.clear();
}

void MidiSlider::valueChanged()
{
  ccVal = static_cast<int> (getValue());
  listeners.call([this](MidiSliderListener& l)
  {
    l.sliderValueChanged(ccType, ccVal);
  });
}
