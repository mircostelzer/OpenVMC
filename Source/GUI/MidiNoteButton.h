/*
  ==============================================================================

    MidiNoteButton.h
    Created: 2 Oct 2026 11:09:05am
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include "MidiButton.h"


class MidiNoteButton : public MidiButton
{
public:
  MidiNoteButton(int note) : MidiButton(note) {}
  ~MidiNoteButton() = default;

private:

  void mouseDown(const juce::MouseEvent& e) override;

  void mouseUp(const juce::MouseEvent& e) override;

};
