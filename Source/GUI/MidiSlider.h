/*
  ==============================================================================

    MidiSlider.h
    Created: 21 Sep 2026 2:54:03pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../MidiSliderListener.h"
#include "MidiEditable.h"

/**
 * @brief Slider responsible for generating MIDI message.
 * 
 * This class typically sends control messages (CCs), but it can be
 * used to set certain values that such as a note velocity, or other
 * paramaters that are triggered by a separate button
 */
class MidiSlider  : public juce::Slider,
                    protected MidiEditable
{
public:
    MidiSlider(int ccType);
    ~MidiSlider() override;

    void addListener(MidiSliderListener* listener) { listeners.add(listener); }

  /*
    =================================================
    Getters and setters
    =================================================
  */

  int getCCValue() { return ccVal; }

  void setCCValue(int newValue) { ccVal = newValue; }

  int getCCType() { return ccType; }

  void setCCType(int newType) { ccType = newType; }

  bool isEditable() { return editable; }

  void setEditable(bool newEditable) { editable = newEditable; }

private:

    void valueChanged() override;

    void mouseUp(const juce::MouseEvent &e) override;

    juce::ListenerList<MidiSliderListener> listeners;
    int ccType;
    int ccVal;

    //flag used when switching to edit mode
    bool editable = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiSlider);
};
