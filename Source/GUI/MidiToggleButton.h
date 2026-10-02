/*
  ==============================================================================

    MidiToggleButton.h
    Created: 2 Oct 2026 3:01:16pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include "MidiButton.h"

class MidiToggleButton : public MidiButton
{
public:
  MidiToggleButton(int note) : MidiButton(note) {}
  ~MidiToggleButton() = default;

private:
  //Not toggled
  bool toggleState = false;

  void mouseDown(const juce::MouseEvent& e) override;

};