/*
  ==============================================================================

    MidiGroup.h
    Created: 25 Sep 2026 10:49:13am
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "MidiGroupBase.h"
#include "../MidiTheme.h"

//==============================================================================
/**
 * @brief Template class for a generic MIDI button container
 */
template <class MidiElement>
class MidiGroup  : public MidiGroupBase
{
public:
    MidiGroup()
    {
      setOpaque(true);

      setSize(600, 50);
    }
    ~MidiGroup() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

    void addElement(MidiElement* element)
    {
      elements.add(element);
      addAndMakeVisible(element);
    }

    void setEditable(bool newEditable) override;

private:
    juce::OwnedArray<MidiElement> elements;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiGroup)
};
