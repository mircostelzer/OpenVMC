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
  : startTime(juce::Time::getMillisecondCounterHiRes() * 0.001)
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

  setLookAndFeel(&midiLookAndFeel);

  populateDefault();

  addAndMakeVisible(scene);

  setSize(600, 400);

  startTimer(1);
}

ControllerComponent::~ControllerComponent()
{
  setLookAndFeel(nullptr);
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
  messageOn.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001 - startTime);
  addMessageToBuffer(messageOn);

  juce::String str = juce::MidiMessage::getMidiNoteName(note, true, true, 4) + " note on message sent";

  DBG(str);
}

void ControllerComponent::midiButtonReleased(int note)
{
  auto messageOff = juce::MidiMessage::noteOff(1, note);
  messageOff.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001 - startTime);
  addMessageToBuffer(messageOff);

  juce::String str = juce::MidiMessage::getMidiNoteName(note, true, true, 4) + " note off message sent";

  DBG(str);
}

void ControllerComponent::percussionButtonPressed(int note)
{
  auto messageOn = juce::MidiMessage::noteOn(1, note, (juce::uint8) 100);
  messageOn.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001 - startTime);
  addMessageToBuffer(messageOn);

  juce::String str = juce::MidiMessage::getMidiNoteName(note, true, true, 4) + " note on message sent";

  DBG(str);

  auto messageOff = juce::MidiMessage::noteOff(1, note);
  //schedule note off after 100 ms
  messageOff.setTimeStamp(messageOn.getTimeStamp() + 0.1);
  addMessageToBuffer(messageOff);

  str = juce::MidiMessage::getMidiNoteName(note, true, true, 4) + " note off message sent";

  DBG(str);
}

void ControllerComponent::toggleButtonPressed(int value, bool toggleState)
{
  auto message = juce::MidiMessage::controllerEvent(1, value, (toggleState ? 127 : 0) ); 
  message.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001);
  addMessageToBuffer(message);


  juce::String name (juce::MidiMessage::getControllerName (message.getControllerNumber()));

  if (name.isEmpty())
      name = "[" + juce::String (message.getControllerNumber()) + "]";

  juce::String str = juce::String("Controller " + name + ": " + juce::String (message.getControllerValue()));

  DBG(str);
}

void ControllerComponent::sliderValueChanged(int ccType, int ccVal)
{
  auto controlMessage = juce::MidiMessage::controllerEvent(1, ccType, ccVal);
  controlMessage.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001);
  addMessageToBuffer(controlMessage);

  juce::String name (juce::MidiMessage::getControllerName (controlMessage.getControllerNumber()));

  if (name.isEmpty())
      name = "[" + juce::String (controlMessage.getControllerNumber()) + "]";

  juce::String str = juce::String("Controller " + name + ": " + juce::String (controlMessage.getControllerValue()));

  DBG(str);
}

void ControllerComponent::populateDefault()
{
  int rowNum = 2;
  int colNum = 5;

  int note = 24;

  for (int i=0; i<rowNum; i++)
  {
    std::unique_ptr<ButtonGroup> buttonGroup = std::make_unique<ButtonGroup>();

    for (int j = 0; j < colNum; j++)
    {
      buttonGroup->addButton(new MidiNoteButton(note++));
    }

    buttonGroup->addListener(this);
    scene.addGroup(buttonGroup.release());
  }

  std::unique_ptr<ButtonGroup> toggleGroup = std::make_unique<ButtonGroup>();

  for (int j = 0; j < colNum; j++)
  {
    toggleGroup->addButton(new MidiToggleButton(note++));
  }

  toggleGroup->addListener(this);
  scene.addGroup(toggleGroup.release());

  std::unique_ptr<ButtonGroup> percussionGroup = std::make_unique<ButtonGroup>();

    for (int j = 0; j < colNum; j++)
    {
      percussionGroup->addButton(new MidiPercussionButton(note++));
    }

    percussionGroup->addListener(this);
    scene.addGroup(percussionGroup.release());

  std::unique_ptr<SliderGroup> sliderGroup = std::make_unique<SliderGroup>();

    for (int j = 0; j < colNum; j++)
    {
      sliderGroup->addSlider(new MidiSlider(j));
    }

    sliderGroup->addListener(this);
    scene.addGroup(sliderGroup.release());

}

// Process the MIDI messages in the buffer according to their timestamp
void ControllerComponent::timerCallback()
{
    auto currentTime = juce::Time::getMillisecondCounterHiRes() * 0.001 - startTime;
    auto currentSampleNumber = (int) (currentTime * sampleRate);
    for (const auto metadata : midiBuffer)
    {
        if (metadata.samplePosition > currentSampleNumber)
            break;
        auto message = metadata.getMessage();
        message.setTimeStamp (metadata.samplePosition / sampleRate);
        virtualOutput->sendMessageNow(message);
    }
    midiBuffer.clear (previousSampleNumber, currentSampleNumber - previousSampleNumber);
    previousSampleNumber = currentSampleNumber;
}

void ControllerComponent::addMessageToBuffer(const juce::MidiMessage& message)
{
    auto timestamp = message.getTimeStamp();
    auto sampleNumber = (int) (timestamp * sampleRate);
    midiBuffer.addEvent(message, sampleNumber);
}