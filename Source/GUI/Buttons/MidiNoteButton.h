/*
  ==============================================================================

    MidiNoteButton.h
    Created: 2 Oct 2026 11:09:05am
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include "MidiButton.h"

/**
 * @brief Implements the generic key press of a MIDI controller.
 * 
 * A note on is typically generated on press, and a note off
 * on release
 */
class MidiNoteButton : public MidiButton
{
public:
  MidiNoteButton(int note) : MidiButton(note)
  {
    buttonType = MidiButton::ButtonType::Note;
    setComponentID("note");
    messageType = MidiEditable::MessageType::Note;
  }
  ~MidiNoteButton() = default;

private:

  void mouseDown(const juce::MouseEvent& e) override;

  void mouseUp(const juce::MouseEvent& e) override;

};
