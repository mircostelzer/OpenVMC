/*
  ==============================================================================

    MidiPercussionButton.h
    Created: 2 Oct 2026 11:09:56am
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include "MidiButton.h"

/** 
 * @brief Triggers a percussion-like event, activated only
 * when the mouse is pressed
 */
class MidiPercussionButton : public MidiButton
{
public:
  MidiPercussionButton(int note) : MidiButton(note) 
  {
    buttonType = ButtonType::Percussion;
    setComponentID("percussion");
  }
  ~MidiPercussionButton() = default;

private:

  void mouseDown(const juce::MouseEvent& e) override;

};