/*
  ==============================================================================

    ControllerComponent.h
    Created: 4 Sep 2026 2:39:24pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "SceneComponent.h"

const int BUTTON_WIDTH = 80;
const int BUTTON_HEIGHT = 40;

//==============================================================================
/**
 * @class ControllerComponent
 * The main component, handling message transmission and
 * containing all the other components involved
 */
class ControllerComponent  : public juce::Component,
                             private MidiListener
{
public:
    ControllerComponent();
    ~ControllerComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void sendMidiMessage();
    void midiButtonPressed(int note) override;
    void midiButtonReleased(int note) override;


    std::unique_ptr<juce::MidiOutput> virtualOutput;
    juce::TextButton button;
    SceneComponent scene;


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ControllerComponent)
};
