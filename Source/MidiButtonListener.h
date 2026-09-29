/*
  ==============================================================================

    MidiButtonListener
    Created: 25 Sep 2026 10:51:24am
    Author:  mirco

  ==============================================================================
*/

#pragma once

class MidiButtonListener
{
public:
    virtual ~MidiButtonListener() = default;

    virtual void midiButtonPressed(int note) = 0;

    virtual void midiButtonReleased(int note) = 0;
};
