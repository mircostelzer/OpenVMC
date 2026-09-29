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

  #if JUCE_LINUX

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

  populateDefault();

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

void ControllerComponent::midiButtonPressed(int note)
{
  auto messageOn = juce::MidiMessage::noteOn(1, note, (juce::uint8) 100);
  messageOn.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001);
  virtualOutput->sendMessageNow(messageOn);

  juce::String str = juce::MidiMessage::getMidiNoteName(note, true, true, 4) + " note on message sent";

  DBG(str);
}

void ControllerComponent::midiButtonReleased(int note)
{
  auto messageOff = juce::MidiMessage::noteOff(1, note);
  messageOff.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001);
  virtualOutput->sendMessageNow(messageOff);

  juce::String str = juce::MidiMessage::getMidiNoteName(note, true, true, 4) + " note off message sent";

  DBG(str);
}

void ControllerComponent::sliderValueChanged(int ccType, int ccVal)
{
  auto controlMessage = juce::MidiMessage::controllerEvent(1, ccType, ccVal);
  controlMessage.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001);
  virtualOutput->sendMessageNow(controlMessage);
}

void ControllerComponent::populateDefault()
{
  int rowNum = 4;
  int colNum = 5;

  int note = 24;

  for (int i=0; i<rowNum; i++)
  {
    std::unique_ptr<ButtonGroup> buttonGroup = std::make_unique<ButtonGroup>();

    for (int j = 0; j < colNum; j++)
    {
      buttonGroup->addButton(new MidiButton(note++));
    }

    buttonGroup->addListener(this);
    scene.addGroup(buttonGroup.release());
  }

  std::unique_ptr<SliderGroup> sliderGroup = std::make_unique<SliderGroup>();

    for (int j = 0; j < colNum; j++)
    {
      sliderGroup->addSlider(new MidiSlider(1));
    }

    sliderGroup->addListener(this);
    scene.addGroup(sliderGroup.release());

}