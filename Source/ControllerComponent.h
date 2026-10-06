/*
  ==============================================================================

    ControllerComponent.h
    Created: 4 Sep 2026 2:39:24pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "GUI/SceneComponent.h"
#include "GUI/Buttons/MidiNoteButton.h"
#include "GUI/Buttons/MidiPercussionButton.h"
#include "GUI/Buttons/MidiToggleButton.h"
#include "GUI/MidiLookAndFeel.h"

const int BUTTON_WIDTH = 80;
const int BUTTON_HEIGHT = 40;

//==============================================================================
/**
 * The main component, handling message transmission,
 * event handling and
 * containing all the other components involved
 */
class ControllerComponent  : public juce::Component,
                             private MidiButtonListener,
                             private MidiSliderListener
{
public:
    ControllerComponent();
    ~ControllerComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:

    /*
      ===========================================================================

      Callback handlers for events captured
      by the buttons and sliders
    
      ============================================================================
    */

    void midiButtonPressed(int note) override;
    void midiButtonReleased(int note) override;
    void percussionButtonPressed(int note) override;
    void toggleButtonPressed(int note, bool toggleState) override;
    void sliderValueChanged(int ccType, int ccVal) override;


    //Populates the scene with a default configuration of buttons and sliders
    void populateDefault();

    std::unique_ptr<juce::MidiOutput> virtualOutput;
    juce::TextButton button;
    SceneComponent scene;
    MidiLookAndFeel midiLookAndFeel;


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ControllerComponent)
};
