/*
  ==============================================================================

    MidiEditable.h
    Created: 28 Oct 2026 3:04:43pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>


/**
 * @brief Describes the behaviour of an editable GUI element.
 * 
 * All the elements producing MIDI messages share the same behaviour
 * in edit mode, implemented in this class
 */
class MidiEditable
{
public:
  enum class MessageType
  {
    Note,
    CC
  };

  virtual int getValue() { return 0; }
  virtual void setValue(int newValue) {}
  virtual int getCCType() { return 0; }
  virtual void setCCType(int newType) {}
  virtual int getVelocity() { return 0; }
  virtual void setVelocity(int newVelocity) {}
  MessageType getMessageType() { return messageType; }

  bool isEditable() const noexcept { return editable; }
  void setEditable(bool newEditable) { editable = newEditable; }

protected:
  bool editable = false;
  MessageType messageType;

  void editModeHandler(const juce::MouseEvent &e);

};