/*
  ==============================================================================

    MidiSlider.cpp
    Created: 21 Sep 2026 2:54:03pm
    Author:  mirco

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MidiSlider.h"


MidiSlider::MidiSlider(int ccType)
: ccType(ccType)
{
  messageType = MidiEditable::MessageType::CC;
  ccVal = 0;
  setRange(0, 127, 1);
  juce::Slider::setValue(ccVal);
  setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
  setSliderStyle(juce::Slider::RotaryVerticalDrag);
}

MidiSlider::~MidiSlider()
{
  listeners.clear();
}

void MidiSlider::valueChanged()
{
  ccVal = static_cast<int> (juce::Slider::getValue());
  listeners.call([this](MidiSliderListener& l)
  {
    l.sliderValueChanged(ccType, ccVal);
  });
}

void MidiSlider::mouseUp(const juce::MouseEvent &e)
{
  if (isEditable()) //Edit mode
  {
    editModeHandler(e);
  }
}

void MidiSlider::mouseDrag(const juce::MouseEvent &e)
{
  if (isEditable()) //Avoid modification during edit mode
    return;

  juce::Slider::mouseDrag(e);
}
