/*
  ==============================================================================

    MidiEditable.cpp
    Created: 28 Oct 2026 3:04:43pm
    Author:  mirco

  ==============================================================================
*/

#include "MidiEditable.h"

/**
 * Handler called on a Mouse Up event when in editor mode,
 * it creates a popup menu to edit the button's parameters.
 * Behaviour shared across all types of MIDI buttons.
 */
void MidiEditable::editModeHandler(const juce::MouseEvent &e)
{
  if (e.mods.isRightButtonDown())
  {
    if (getMessageType() == MessageType::Note)
    {
      juce::PopupMenu noteSubMenu;
      juce::PopupMenu velocitySubMenu;
  
      for (int i=0; i<128; i++)
      {
        noteSubMenu.addItem(i+1, juce::MidiMessage::getMidiNoteName(i, true, true, 3));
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
    else if (getMessageType() == MessageType::CC)
    {
      juce::PopupMenu mainMenu;

      for (int i=0; i<128; i++)
      {
        auto str = juce::MidiMessage::getControllerName(i);
        juce::String optionName;

        if (str == nullptr)
          optionName = juce::String("Controller " + juce::String(i));
        else
          optionName = str;

        mainMenu.addItem(i+1, optionName);
      }

    
      mainMenu.showMenuAsync (juce::PopupMenu::Options(),
        [this] (int result)
        {
          if (result == 0)
          {
            // user dismissed the menu without picking anything
            DBG("Menu dismissed");
          }
          else 
          {
            setCCType(result - 1);
            DBG(juce::String(getCCType()));
          }
        });
    }

  }
}