/*
  ==============================================================================

    SliderGroup.h
    Created: 25 Sep 2026 10:49:43am
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../MidiSlider.h"
#include "MidiGroup.h"
#include "../../MidiSliderListener.h"

/**
 * @brief Specialized MidiGroup class containing MIDI sliders
 */
class SliderGroup  : public MidiGroup<MidiSlider>,
                     private MidiSliderListener
{
public:
    SliderGroup() = default;

    ~SliderGroup() override
    {
      listeners.clear();
    }

    //Events are captured from the sliders and forwarded to the parent component 
    void addListener(MidiSliderListener* listener) { listeners.add(listener); }

    void addSlider(MidiSlider* slider);

private:
    juce::ListenerList<MidiSliderListener> listeners;

    void sliderValueChanged(int ccType, int ccVal) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SliderGroup)
};
