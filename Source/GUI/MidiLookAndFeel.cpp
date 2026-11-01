/*
  ==============================================================================

    MidiLookAndFeel.cpp
    Created: 6 Oct 2026 4:00:31pm
    Author:  mirco

  ==============================================================================
*/

#include "MidiLookAndFeel.h"

MidiLookAndFeel::MidiLookAndFeel()
{
    setColour(juce::TextButton::textColourOffId, MidiTheme::text);

    setColour(juce::TextButton::textColourOnId, MidiTheme::text);

    setColour(juce::Slider::textBoxTextColourId, MidiTheme::red);

    setColour(juce::Slider::textBoxBackgroundColourId, MidiTheme::panel);

    setColour(juce::Slider::textBoxOutlineColourId, MidiTheme::panel);
}

void MidiLookAndFeel::drawButtonBackground(
    juce::Graphics& g,
    juce::Button& button,
    const juce::Colour& backgroundColour,
    bool shouldDrawButtonAsHighlighted,
    bool shouldDrawButtonAsDown)
{
    //Dynamically check the type of button
    auto* typedButton = dynamic_cast<MidiButton*>(&button);

    jassert(typedButton != nullptr);

    if (typedButton == nullptr)
        return;

    switch (typedButton->getButtonType())
    {
        case MidiButton::ButtonType::Note:
        drawNoteButton(g, button, shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
        break;
        case MidiButton::ButtonType::Percussion:
        drawPercussionButton(g, button, shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
        break;
        case MidiButton::ButtonType::Toggle:
        drawToggleButton(g, button, shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
        break;
        case MidiButton::ButtonType::NoType:
        return;
        default:
        {
        DBG("No button type specified");
        }
    }
}


void MidiLookAndFeel::drawPercussionButton(
    juce::Graphics& g,
    juce::Button& button,
    bool highlighted,
    bool pressed)
{
    //Get access to the state of the button and check type
    auto* percussionButton = dynamic_cast<MidiPercussionButton*>(&button);

    jassert(percussionButton != nullptr);

    if (percussionButton == nullptr)
        return;

    g.fillAll(MidiTheme::background);

    auto bounds = button.getLocalBounds().toFloat().reduced(5.0f);

    const auto accent = MidiTheme::cyan;

    // -----------------------------
    // Outer glow
    // -----------------------------

    if (!percussionButton->isEditable() && (highlighted || pressed))
    {
        for (int i = 4; i >= 1; --i)
        {
            g.setColour(accent.withAlpha(pressed ? 0.08f : 0.04f));
            g.drawRoundedRectangle(bounds.expanded((float) i * 2.0f), 8.0f, 2.0f);
        }
    }

    // -----------------------------
    // Outer frame
    // -----------------------------

    g.setColour(juce::Colours::black);
    g.fillRoundedRectangle(bounds, 8.0f);

    auto frame = bounds.reduced(2.0f);

    g.setColour((!percussionButton->isEditable() && (highlighted || pressed)) 
        ? accent 
        : juce::Colour(0xff45515f));

    g.drawRoundedRectangle(frame, 7.0f, (pressed && !percussionButton->isEditable()) ? 3.0f : 2.0f);

    // -----------------------------
    // Inner button
    // -----------------------------

    auto inner = frame.reduced(4.0f);

    auto gradientColour = (pressed && !percussionButton->isEditable())
            ? juce::Colour(0xff303a45)
            : juce::Colour(0xff252d36);

    juce::ColourGradient gradient(
        gradientColour,
        inner.getX(),
        inner.getY(),
        juce::Colour(0xff14191f),
        inner.getRight(),
        inner.getBottom(),
        false);

    g.setGradientFill(gradient);

    g.fillRoundedRectangle(inner, 5.0f);

    // Small highlight
    g.setColour(accent.withAlpha((pressed && !percussionButton->isEditable()) ? 0.8f : 0.15f));

    g.drawRoundedRectangle(inner.reduced(1.0f), 4.0f, 1.0f);
}

void MidiLookAndFeel::drawNoteButton(
    juce::Graphics& g,
    juce::Button& button,
    bool highlighted,
    bool pressed)
{
    //Get access to the state of the button and check type
    auto* noteButton = dynamic_cast<MidiNoteButton*>(&button);

    jassert(noteButton != nullptr);

    if (noteButton == nullptr)
        return;

    g.fillAll(MidiTheme::background);

    auto bounds = button.getLocalBounds().toFloat().reduced(4.0f);

    auto bodyColour =
        noteButton->isEditable()
        ? MidiTheme::buttonDark
        : pressed
            ? MidiTheme::buttonPressed
            : highlighted
                ? MidiTheme::buttonDarkHover
                : MidiTheme::buttonDark;

    // Shadow
    g.setColour(juce::Colours::black.withAlpha(0.6f));

    g.fillRoundedRectangle(bounds.translated(0.0f, 2.0f), 6.0f);

    // Main body
    juce::ColourGradient gradient(
        bodyColour.brighter(0.15f),
        bounds.getX(),
        bounds.getY(),
        bodyColour.darker(0.25f),
        bounds.getX(),
        bounds.getBottom(),
        false);

    g.setGradientFill(gradient);

    g.fillRoundedRectangle(bounds, 6.0f);

    // Border
    g.setColour((pressed && !noteButton->isEditable()) ? MidiTheme::red : juce::Colour(0xff4d5966));

    g.drawRoundedRectangle(bounds, 6.0f, (pressed && !noteButton->isEditable()) ? 2.0f : 1.0f);
}

void MidiLookAndFeel::drawRotarySlider(
    juce::Graphics& g,
    int x,
    int y,
    int width,
    int height,
    float sliderPosProportional,
    float rotaryStartAngle,
    float rotaryEndAngle,
    juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float>(
        (float) x,
        (float) y,
        (float) width,
        (float) height);

    const float size = juce::jmin(bounds.getWidth(), bounds.getHeight());

    const float radius = size * 0.35f;

    const auto centre = bounds.getCentre();

    // -----------------------------
    // Outer ring
    // -----------------------------

    g.setColour(MidiTheme::knobOuter);

    g.fillEllipse(
        centre.x - radius - 4.0f,
        centre.y - radius - 4.0f,
        (radius + 4.0f) * 2.0f,
        (radius + 4.0f) * 2.0f);

    // -----------------------------
    // Knob body
    // -----------------------------

    juce::ColourGradient gradient(
        MidiTheme::knobHighlight,
        centre.x,
        centre.y - radius,
        MidiTheme::knobBody,
        centre.x,
        centre.y + radius,
        false);

    g.setGradientFill(gradient);

    g.fillEllipse(
        centre.x - radius,
        centre.y - radius,
        radius * 2.0f,
        radius * 2.0f);

    // -----------------------------
    // Value arc
    // -----------------------------

    const float angle =
        rotaryStartAngle
        + sliderPosProportional
        * (rotaryEndAngle - rotaryStartAngle);

    juce::Path valueArc;

    valueArc.addCentredArc(
        centre.x,
        centre.y,
        radius + 6.0f,
        radius + 6.0f,
        0.0f,
        rotaryStartAngle,
        angle,
        true);

    g.setColour(MidiTheme::blue);

    g.strokePath(
        valueArc,
        juce::PathStrokeType(3.0f,
                             juce::PathStrokeType::curved,
                             juce::PathStrokeType::rounded));

    // -----------------------------
    // Tick marks
    // -----------------------------

    g.setColour(MidiTheme::secondaryText.withAlpha(0.5f));

    constexpr int numberOfTicks = 11;

    for (int i = 0; i < numberOfTicks; ++i)
    {
        const float p = static_cast<float>(i) / (numberOfTicks - 1);

        const float tickAngle =
            rotaryStartAngle - 1.57f
            + p * (rotaryEndAngle - rotaryStartAngle);

        const float innerRadius = radius + 9.0f;
        const float outerRadius = radius + 13.0f;

        const float x1 = centre.x + std::cos(tickAngle) * innerRadius;
        const float y1 = centre.y + std::sin(tickAngle) * innerRadius;
        const float x2 = centre.x + std::cos(tickAngle) * outerRadius;
        const float y2 = centre.y + std::sin(tickAngle) * outerRadius;

        g.drawLine( x1, y1, x2, y2, 1.0f);
    }

    // -----------------------------
    // Pointer
    // -----------------------------

    const float pointerLength = radius * 0.65f;

    const float pointerX = centre.x + std::cos(angle - 1.57f) * pointerLength;

    const float pointerY = centre.y + std::sin(angle - 1.57f) * pointerLength;

    g.setColour(juce::Colours::white);

    g.drawLine(
        centre.x,
        centre.y,
        pointerX,
        pointerY,
        2.0f);

    // Centre cap
    g.setColour(MidiTheme::knobOuter);

    g.fillEllipse(
        centre.x - 4.0f,
        centre.y - 4.0f,
        8.0f,
        8.0f);
}

void MidiLookAndFeel::drawToggleButton(
    juce::Graphics& g,
    juce::Button& button,
    bool highlighted,
    bool pressed)
{
    g.fillAll(MidiTheme::background);

    auto bounds =
        button.getLocalBounds()
              .toFloat()
              .reduced(4.0f);

    const bool on = button.getToggleState();

    auto accent =
        on ? MidiTheme::green
           : MidiTheme::secondaryText;

    auto background =
        on ? juce::Colour(0xff183525)
           : MidiTheme::buttonDark;

    // Body
    g.setColour(background);

    g.fillRoundedRectangle(
        bounds,
        7.0f);

    // Border
    g.setColour(
        on
            ? accent
            : juce::Colour(0xff46515d));

    g.drawRoundedRectangle(
        bounds,
        7.0f,
        on ? 2.0f : 1.0f);

    // Indicator circle
    const float diameter = 10.0f;

    auto indicator =
        juce::Rectangle<float>(
            bounds.getX() + 12.0f,
            bounds.getCentreY() - diameter / 2.0f,
            diameter,
            diameter);

    g.setColour(accent);

    if (on)
        g.fillEllipse(indicator);
    else
        g.drawEllipse(
            indicator,
            2.0f);

    // Text
    g.setColour(
        on ? MidiTheme::green
           : MidiTheme::text);

    g.setFont(
        juce::Font(juce::FontOptions(14.f, juce::Font::bold)));

    g.drawText(
        on ? "ON" : "OFF",
        bounds.toNearestInt(),
        juce::Justification::centred);
}


