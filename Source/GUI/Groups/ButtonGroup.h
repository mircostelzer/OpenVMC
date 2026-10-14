/*
  ==============================================================================

    ButtonGroup.h
    Created: 11 Sep 2026 3:28:54pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "../Buttons/MidiButton.h"
#include "MidiGroup.h"
#include "../../MidiButtonListener.h"

/**
 * @brief Specialized MidiGroup class containing MIDI buttons
 */
class ButtonGroup  : public MidiGroup<MidiButton>,
                     private MidiButtonListener
{
public:
  ButtonGroup() = default;

    ~ButtonGroup() override
    {
      listeners.clear();
    }

    //The button groups forwards the events captured by its buttons to the component that will handle them
    void addListener(MidiButtonListener* listener) { listeners.add(listener); }

    void addButton(MidiButton* button);

private:
  juce::ListenerList<MidiButtonListener> listeners;

  void midiButtonPressed(int note) override;
  void midiButtonReleased(int note) override;
  void percussionButtonPressed(int note) override;
  void toggleButtonPressed(int value, bool toggleState) override;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ButtonGroup);
};
