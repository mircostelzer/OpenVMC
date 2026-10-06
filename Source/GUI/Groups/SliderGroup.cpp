/*
  ==============================================================================

    SliderGroup.cpp
    Created: 25 Sep 2026 10:49:43am
    Author:  mirco

  ==============================================================================
*/

#include <JuceHeader.h>
#include "SliderGroup.h"

//==============================================================================

void SliderGroup::addSlider(MidiSlider *slider)
{
  addElement(slider);
  slider->addListener(this);
}

void SliderGroup::sliderValueChanged(int ccType, int ccVal)
{
  listeners.call([ccType, ccVal](MidiSliderListener& l)
  {
    l.sliderValueChanged(ccType, ccVal);
  });
}