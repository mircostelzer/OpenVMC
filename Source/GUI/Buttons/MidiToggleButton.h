/*
  ==============================================================================

    MidiToggleButton.h
    Created: 2 Oct 2026 3:01:16pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include "MidiButton.h"

/**
 * @brief Midi button that implements a toggling behaviour
 * 
 * This button can either turn on/off an effect or
 * a sustained sound
 */
class MidiToggleButton : public MidiButton
{
public:
  MidiToggleButton(int value);
  ~MidiToggleButton() = default;

private:

  void mouseDown(const juce::MouseEvent& e) override;

  void mouseUp(const juce::MouseEvent& e) override;

};