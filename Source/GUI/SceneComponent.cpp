/*
  ==============================================================================

    SceneComponent.cpp
    Created: 11 Sep 2026 3:18:15pm
    Author:  mirco

  ==============================================================================
*/

#include <JuceHeader.h>
#include "SceneComponent.h"

//==============================================================================
SceneComponent::SceneComponent()
{
  setSize(800, 500);
}

SceneComponent::~SceneComponent()
{
}

void SceneComponent::paint (juce::Graphics& g)
{
  g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));   // clear the background
}

void SceneComponent::resized()
{
  int groupsNum = groups.size();

  if (groupsNum > 0)
  {
    int groupHeight = static_cast<int> (getHeight()/groupsNum);

    auto bounds = getLocalBounds();
  
    for (int i=0; i<groupsNum; i++)
    {
      groups[i]->setBounds(bounds.removeFromTop(groupHeight));
    }
  }
}

void SceneComponent::addGroup(MidiGroupBase* buttonGroup)
{
  groups.add(buttonGroup);
  addAndMakeVisible(buttonGroup);
}