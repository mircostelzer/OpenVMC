/*
  ==============================================================================

    MidiNoteButton.cpp
    Created: 2 Oct 2026 11:09:05am
    Author:  mirco

  ==============================================================================
*/

#include "MidiNoteButton.h"

void MidiNoteButton::mouseDown(const juce::MouseEvent& e)
{
  //allow proper button state management
  MidiButton::mouseDown(e);

  if (isEditable()) //Edit mode
    return;
  else  //Normal behaviour 
  {
    listeners.call([this](MidiButtonListener& l)
    {
      l.midiButtonPressed(value);
    });
  }
}

void MidiNoteButton::mouseUp(const juce::MouseEvent& e)
{
  //allow proper button state management
  MidiButton::mouseUp(e);

  if (isEditable() && e.mods.isRightButtonDown()) //Edit mode
  {
    juce::PopupMenu noteSubMenu;
    juce::PopupMenu velocitySubMenu;

    for (int i=0; i<128; i++)
    {
      noteSubMenu.addItem(i+1, juce::MidiMessage::getMidiNoteName(i, true, true, 4));
      velocitySubMenu.addItem(128 + i + 1, juce::String(i));
    }


    juce::PopupMenu mainMenu;
    mainMenu.addSubMenu("Note", noteSubMenu);
    mainMenu.addSubMenu("Velocity", velocitySubMenu);
 
    mainMenu.showMenuAsync (juce::PopupMenu::Options(),
      [this] (int result)
      {
        if (result == 0)
        {
          // user dismissed the menu without picking anything
          DBG("Menu dismissed");
        }
        else if ((result - 1) < 128)
        {
          setValue(result - 1);
          DBG(getValue());
        }
        else 
        {
          setVelocity((result - 1) % 128);
          DBG(juce::String(getVelocity()));
        }
      });
  }
  else //Normal behaviour
  {
    listeners.call([this](MidiButtonListener& l)
    { 
      l.midiButtonReleased(value);
    });
  }
}