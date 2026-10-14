/*
  ==============================================================================

    MidiGroup.cpp
    Created: 25 Sep 2026 10:49:13am
    Author:  mirco

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MidiGroup.h"
#include "../Buttons/MidiButton.h"
#include "../MidiSlider.h"


template <class MidiElement> void MidiGroup<MidiElement>::paint (juce::Graphics& g)
{
    g.fillAll (MidiTheme::background);   // clear the background

    g.setColour (juce::Colours::grey);
    g.drawRect (getLocalBounds(), 1);   // draw an outline around the component
}

/**
 * Resize all the components inside the group so that they fit
 * in one row, with equal size for each one
 */
template <class MidiElement> void MidiGroup<MidiElement>::resized()
{
  int elementsNum = elements.size();

  if (elementsNum > 0)
  {
    auto bounds = getLocalBounds();
    int elementWidth = static_cast<int> (getWidth()/elementsNum);
  
    for (int i=0; i<elementsNum; i++)
    {
      elements[i]->setBounds(bounds.removeFromLeft(elementWidth));
    }
  }

}

template class MidiGroup<MidiButton>;
template class MidiGroup<MidiSlider>;
