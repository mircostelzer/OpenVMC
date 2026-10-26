/*
  ==============================================================================

    MidiGroupBase.h
    Created: 25 Sep 2026 4:02:43pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

/**
 * Base class for the container groups.
 * Allows to specialize the containers with templates while
 * hiding away the implementation details from the scene 
 */
class MidiGroupBase : public juce::Component
{
public:
  ~MidiGroupBase() = default;

  virtual void setEditable(bool newEditable) = 0;
};