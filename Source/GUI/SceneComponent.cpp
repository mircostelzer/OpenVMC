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

  addAndMakeVisible(header);
  addAndMakeVisible(editButton);

  auto &buttonLookAndFeel = juce::LookAndFeel_V4::getDefaultLookAndFeel();

  editButton.setLookAndFeel(&buttonLookAndFeel);

  editButton.setButtonText("Edit");

  editButton.onClick = [this] 
    {
      switchMode();
    };
}

SceneComponent::~SceneComponent()
{
}

void SceneComponent::paint (juce::Graphics& g)
{
  g.fillAll (MidiTheme::background);
}

/**
 * Groups are resized to fit vertically with equal height
 */
void SceneComponent::resized()
{
  auto bounds = getLocalBounds();

  header.setBounds(bounds.removeFromTop((int) (getHeight()/8)));

  editButton.setBounds(5, 5, 80, 30);

  int groupsNum = groups.size();

  if (groupsNum > 0)
  {
    int groupHeight = static_cast<int> (bounds.getHeight()/groupsNum);
  
    for (int i=0; i<groupsNum; i++)
    {
      groups[i]->setBounds(bounds.removeFromTop(groupHeight));
    }
  }
}

void SceneComponent::addGroup(MidiGroupBase* group)
{
  groups.add(group);
  addAndMakeVisible(group);
}

void SceneComponent::switchMode()
{
  editable = !editable;

  for (int i=0; i<groups.size(); i++)
  {
    groups[i]->setEditable(editable);
  }
}