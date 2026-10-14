/*
  ==============================================================================

    MidiSliderListener
    Created: 25 Sep 2026 10:51:39am
    Author:  mirco

  ==============================================================================
*/

#pragma once

/**
 * @brief Custom listener for MIDI sliders actions
 */
class MidiSliderListener
{
public:
    virtual ~MidiSliderListener() = default;

    virtual void sliderValueChanged(int ccType, int ccVal) = 0;
};
