/*
  ==============================================================================

    MidiSliderListener
    Created: 25 Sep 2026 10:51:39am
    Author:  mirco

  ==============================================================================
*/

#pragma once

class MidiSliderListener
{
public:
    virtual ~MidiSliderListener() = default;

    virtual void sliderValueChanged(int ccType, int ccVal) = 0;
};
