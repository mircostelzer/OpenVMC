/*
  ==============================================================================

    MidiListener.h
    Created: 17 Sep 2026 3:09:51pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

class MidiListener
{
public:
    virtual ~MidiListener() = default;

    virtual void midiButtonPressed(int note) = 0;

    virtual void midiButtonReleased(int note) = 0;

    virtual void sliderValueChanged(int ccType, int ccVal) = 0;
    
};
