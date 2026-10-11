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
 * 
 */
class MidiToggleButton : public MidiButton
{
public:
  MidiToggleButton(int note) : MidiButton(note) 
  {
    buttonType = ButtonType::Toggle;
    setComponentID("toggle");
    setClickingTogglesState(true);
  }
  ~MidiToggleButton() = default;

private:
  //Default not toggled
  bool toggleState = false;

  void mouseDown(const juce::MouseEvent& e) override;

};