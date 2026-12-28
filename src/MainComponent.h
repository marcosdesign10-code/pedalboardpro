#pragma once
#include "ui/PedalComponent.h"

class MainComponent : public juce::AudioAppComponent,
                      private juce::MidiInputCallback,
                      private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;
    void prepareToPlay(int blockSize, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo&) override;
    void releaseResources() override {}
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    void handleIncomingMidiMessage(juce::MidiInput*, const juce::MidiMessage&) override;
    void timerCallback() override;
    void showSettings();

    PedalLook look;
    EffectChain chain;
    juce::OwnedArray<PedalComponent> pedals;
    juce::ComboBox instrument, mode;
    juce::TextButton output { "ATIVAR SOM" }, settings;
    juce::Component::SafePointer<juce::DialogWindow> dialog;
    std::atomic<bool> audible { false }; // começa mudo para evitar microfonia
};
