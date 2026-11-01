/*
  ==============================================================================

    MidiLookAndFeel.h
    Created: 6 Oct 2026 4:00:31pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "MidiTheme.h"
#include "Buttons/MidiButton.h"
#include "Buttons/MidiPercussionButton.h"
#include "Buttons/MidiNoteButton.h"
#include "Buttons/MidiToggleButton.h"

/**
 * Custom class with modern, launchpad style visual
 * for MIDI buttons and sliders
 */
class MidiLookAndFeel : public juce::LookAndFeel_V4
{
public:
    MidiLookAndFeel();

    void drawButtonBackground(
        juce::Graphics& g,
        juce::Button& button,
        const juce::Colour& backgroundColour,
        bool shouldDrawButtonAsHighlighted,
        bool shouldDrawButtonAsDown) override;

    void drawRotarySlider(
        juce::Graphics& g,
        int x,
        int y,
        int width,
        int height,
        float sliderPosProportional,
        float rotaryStartAngle,
        float rotaryEndAngle,
        juce::Slider& slider) override;

private:
    void drawPercussionButton(
        juce::Graphics& g,
        juce::Button& button,
        bool highlighted,
        bool pressed);

    void drawNoteButton(
        juce::Graphics& g,
        juce::Button& button,
        bool highlighted,
        bool pressed);

    void drawToggleButton(
        juce::Graphics& g,
        juce::Button& button,
        bool shouldDrawButtonAsHighlighted,
        bool shouldDrawButtonAsDown);


};
