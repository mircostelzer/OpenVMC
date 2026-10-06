/*
  ==============================================================================

    MidiTheme.h
    Created: 6 Oct 2026 3:34:12pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace MidiTheme
{
    // General background
    inline const juce::Colour background      { 0xff12161b };
    inline const juce::Colour panel           { 0xff1b2027 };

    // Controls
    inline const juce::Colour buttonDark      { 0xff252c35 };
    inline const juce::Colour buttonDarkHover { 0xff303945 };
    inline const juce::Colour buttonPressed   { 0xff3c4652 };

    // Text
    inline const juce::Colour text            { 0xffe6edf3 };
    inline const juce::Colour secondaryText   { 0xff8f9baa };

    // Accent colors
    inline const juce::Colour blue            { 0xff00a8ff };
    inline const juce::Colour cyan            { 0xff00e5ff };
    inline const juce::Colour orange          { 0xffffa000 };
    inline const juce::Colour green           { 0xff20e070 };
    inline const juce::Colour purple          { 0xffa855ff };
    inline const juce::Colour red             { 0xffff4055 };

    // Knobs
    inline const juce::Colour knobOuter       { 0xff080b0f };
    inline const juce::Colour knobBody        { 0xff343c47 };
    inline const juce::Colour knobHighlight   { 0xff596473 };
}
