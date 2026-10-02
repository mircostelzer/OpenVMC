/*
  ==============================================================================

    MidiPercussionButton.h
    Created: 2 Oct 2026 11:09:56am
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include "MidiButton.h"


class MidiPercussionButton : public MidiButton
{
public:
  MidiPercussionButton(int note) : MidiButton(note) {}
  ~MidiPercussionButton() = default;

private:

  void mouseDown(const juce::MouseEvent& e) override;

};