/*
  ==============================================================================

    SceneComponent.h
    Created: 11 Sep 2026 3:18:15pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "MidiTheme.h"
#include "Groups/MidiGroupBase.h"
#include "Groups/MidiGroup.h"
#include "Groups/ButtonGroup.h"
#include "Groups/SliderGroup.h"

//==============================================================================
/**
 * Main graphical component, containing all the child components
 * displayed in the scene
*/
class SceneComponent  : public juce::Component
{
public:
    SceneComponent();
    ~SceneComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    int getNumGroups() const noexcept
    {
      return groups.size();
    }

    MidiGroupBase* getGroup(int index) const noexcept
    { 
      return groups[index]; 
    }

    void addGroup(MidiGroupBase* group);

private:
  juce::OwnedArray<MidiGroupBase> groups;
  juce::Component header;
  juce::TextButton editButton;
  juce::Label modeLabel;

  bool editable = false;

  void switchMode();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SceneComponent)
};
