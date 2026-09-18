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

  #if LINUX

    virtualOutput = juce::MidiOutput::createNewDevice("My virtual MIDI port");

    if(virtualOutput != nullptr)
      DBG("Virtual MIDI output created");
  
  #else
    //loopMIDI configuration used for now on Windows
    auto outputs = juce::MidiOutput::getAvailableDevices();

    for (auto& output : outputs)
    {
        if (output.name == "loopMIDI Port")
            virtualOutput = juce::MidiOutput::openDevice(output.identifier);
    }

    if(virtualOutput != nullptr)
      DBG("Virtual MIDI output opened");

  #endif

  //register button listeners
  for (int i=0; i<scene.getNumGroups(); i++)
  { 
    scene.getGroup(i)->addListener(this);
  }

  addAndMakeVisible(scene);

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
  scene.setBounds(getLocalBounds());
}

void ControllerComponent::sendMidiMessage()
{
}

void ControllerComponent::midiButtonPressed(int note)
{
  auto messageOn = juce::MidiMessage::noteOn(1, note, (juce::uint8) 100);
  messageOn.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001);
  virtualOutput->sendMessageNow(messageOn);

  DBG("Note on message sent");
}

void ControllerComponent::midiButtonReleased(int note)
{
  auto messageOff = juce::MidiMessage::noteOff(1, note);
  messageOff.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001);
  virtualOutput->sendMessageNow(messageOff);

  DBG("Note off message sent");
}