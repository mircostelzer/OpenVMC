/*
  ==============================================================================

    SceneComponent.h
    Created: 11 Sep 2026 3:18:15pm
    Author:  mirco

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "ButtonGroup.h"

//==============================================================================
/**
 * @class SceneComponent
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

private:
  juce::OwnedArray<ButtonGroup> buttonGroups;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SceneComponent)
};
