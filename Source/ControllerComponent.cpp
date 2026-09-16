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

  // addAndMakeVisible(button);
  // button.setButtonText("MIDI note");
  // button.onClick = [this] { sendMidiMessage(); };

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
  // button.setBounds(getWidth()/2 - BUTTON_WIDTH/2, 
  //                  getHeight()/2 - BUTTON_HEIGHT/2, 
  //                  BUTTON_WIDTH, BUTTON_HEIGHT);

  scene.setBounds(getLocalBounds());
}

void ControllerComponent::sendMidiMessage()
{
  auto messageOn = juce::MidiMessage::noteOn(1, 50, (juce::uint8) 100);
  messageOn.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001);
  virtualOutput->sendMessageNow(messageOn);

  DBG("MIDI message sent");

  auto messageOff = juce::MidiMessage::noteOff(1, 50);
  messageOff.setTimeStamp(messageOn.getTimeStamp() + 0.1);
  virtualOutput->sendMessageNow(messageOff);
}
