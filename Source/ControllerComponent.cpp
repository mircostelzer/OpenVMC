/*
  ==============================================================================

    ControllerComponent.cpp
    Created: 4 Sep 2026 2:39:24pm
    Author:  mirco

  ==============================================================================
*/

#include <JuceHeader.h>
#include "ControllerComponent.h"

//==============================================================================
ControllerComponent::ControllerComponent()
{
  setOpaque(true);

  virtualOutput = juce::MidiOutput::createNewDevice("My virtual MIDI port");
  
  if(virtualOutput != nullptr)
    DBG("Virtual MIDI output created");

  setSize(600, 400);
}

ControllerComponent::~ControllerComponent()
{
}

void ControllerComponent::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));   // clear the background
}

void ControllerComponent::resized()
{
  auto message = juce::MidiMessage::noteOn(1, 50, 0.5f);
  message.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001);
  virtualOutput->sendMessageNow(message);
}
