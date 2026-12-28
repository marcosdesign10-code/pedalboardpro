#pragma once
#include "../dsp/Effects.h"

inline juce::String tr(const char* s) { return juce::String::fromUTF8(s); }

struct PedalLook : juce::LookAndFeel_V4
{
    void drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h, float pos,
                          float start, float end, juce::Slider&) override
    {
        auto area = juce::Rectangle<int>(x, y, w, h).toFloat();
        const float r = juce::jmin(area.getWidth(), area.getHeight()) * 0.5f - 3.0f;
        const auto c = area.getCentre();
        const float angle = start + pos * (end - start);
        g.setColour(juce::Colour(0xff0d0d10));
        g.fillEllipse(c.x - r, c.y - r, r * 2, r * 2);
        g.setColour(juce::Colours::silver);
        g.drawEllipse(c.x - r, c.y - r, r * 2, r * 2, 2.0f);
        juce::Path pointer;
        pointer.addRoundedRectangle(-2.0f, -r + 3.0f, 4.0f, r * 0.55f, 2.0f);
        g.setColour(juce::Colours::white);
        g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(c.x, c.y));
    }
};

class PedalComponent : public juce::Component
{
public:
    explicit PedalComponent(Effect& e) : effect(e)
    {
        for (size_t i = 0; i < e.params.size(); ++i)
        {
            const auto& p = e.params[i];
            auto* s = knobs.add(new juce::Slider(juce::Slider::RotaryHorizontalVerticalDrag,
                                                 juce::Slider::TextBoxBelow));
            s->setRange(p.min, p.max, 0.01);
            s->setValue(e.get(i), juce::dontSendNotification);
            s->setDoubleClickReturnValue(true, p.def);
            s->setNumDecimalPlacesToDisplay(1);
            s->onValueChange = [this, s, i] { effect.values[i] = (float) s->getValue(); };
            addAndMakeVisible(s);
            auto* l = labels.add(new juce::Label({}, tr(p.name)));
            l->setJustificationType(juce::Justification::centred);
            addAndMakeVisible(l);
        }
        foot.onClick = [this] { effect.enabled = ! effect.enabled.load(); refresh(); };
        addAndMakeVisible(foot);
        refresh();
    }
    void refresh()
    {
        foot.setButtonText(effect.enabled ? "LIGADO" : "BYPASS");
        repaint();
    }
    void setStage(bool stage)
    {
        stageMode = stage;
        for (auto* k : knobs) k->setVisible(! stage);
        for (auto* l : labels) l->setVisible(! stage);
        resized();
        repaint();
    }
    void paint(juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat().reduced(6);
        g.setColour(juce::Colour(effect.colour).darker(effect.enabled ? 0.5f : 1.6f));
        g.fillRoundedRectangle(b, 16);
        g.setColour(juce::Colour(effect.colour));
        g.drawRoundedRectangle(b, 16, 2);
        g.setColour(juce::Colours::white);
        g.setFont(juce::Font(juce::FontOptions(stageMode ? 30.0f : 22.0f, juce::Font::bold)));
        g.drawText(effect.name, getLocalBounds().withTrimmedTop(36).withHeight(40),
                   juce::Justification::centred);
        g.setColour(effect.enabled ? juce::Colours::red : juce::Colour(0xff330b0b));
        g.fillEllipse(b.getCentreX() - 8, b.getY() + 12, 16, 16);
    }
    void resized() override
    {
        auto b = getLocalBounds().reduced(16);
        b.removeFromTop(70);
        foot.setBounds(b.removeFromBottom(stageMode ? 180 : 70).reduced(8));
        const int rows = (knobs.size() + 1) / 2;
        for (int i = 0; i < knobs.size(); ++i)
        {
            juce::Rectangle<int> cell(b.getX() + (i % 2) * b.getWidth() / 2,
                                      b.getY() + (i / 2) * b.getHeight() / rows,
                                      b.getWidth() / 2, b.getHeight() / rows);
            labels[i]->setBounds(cell.removeFromTop(18));
            knobs[i]->setBounds(cell);
        }
    }
private:
    Effect& effect;
    juce::OwnedArray<juce::Slider> knobs;
    juce::OwnedArray<juce::Label> labels;
    juce::TextButton foot;
    bool stageMode = false;
};
