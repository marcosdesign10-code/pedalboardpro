#include "MainComponent.h"

MainComponent::MainComponent()
{
    setLookAndFeel(&look);
    for (auto& e : chain.effects)
        addAndMakeVisible(pedals.add(new PedalComponent(*e)));

    instrument.addItem("Guitarra", 1);
    instrument.addItem("Contrabaixo", 2);
    instrument.setSelectedId(1, juce::dontSendNotification);
    instrument.onChange = [this] { chain.bass = instrument.getSelectedId() == 2; };

    mode.addItem(tr("Estúdio"), 1);
    mode.addItem("Palco", 2);
    mode.setSelectedId(1, juce::dontSendNotification);
    mode.onChange = [this]
    {
        const bool stage = mode.getSelectedId() == 2;
        for (auto* p : pedals) p->setStage(stage);
        settings.setEnabled(! stage);
    };

    output.onClick = [this]
    {
        audible = ! audible.load();
        output.setButtonText(audible ? "SILENCIAR" : "ATIVAR SOM");
    };
    settings.setButtonText(tr("Áudio / MIDI"));
    settings.onClick = [this] { showSettings(); };

    for (juce::Component* c : { (juce::Component*) &instrument, (juce::Component*) &mode,
                                (juce::Component*) &output, (juce::Component*) &settings })
        addAndMakeVisible(c);

    setSize(1000, 680);
    setAudioChannels(2, 2);
    for (const auto& d : juce::MidiInput::getAvailableDevices())
        deviceManager.setMidiInputDeviceEnabled(d.identifier, true);
    deviceManager.addMidiInputDeviceCallback({}, this);
    startTimerHz(20);
}

MainComponent::~MainComponent()
{
    stopTimer();
    dialog.deleteAndZero();
    deviceManager.removeMidiInputDeviceCallback({}, this);
    shutdownAudio();
    setLookAndFeel(nullptr);
}

void MainComponent::prepareToPlay(int blockSize, double sampleRate)
{
    chain.prepare(sampleRate, blockSize);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& info)
{
    juce::ScopedNoDenormals noDenormals;
    auto& buffer = *info.buffer;
    if (! audible || buffer.getNumChannels() == 0)
    {
        info.clearActiveBufferRegion();
        return;
    }
    // Processa a primeira entrada ativa em mono e copia para as saídas.
    float* mono = buffer.getWritePointer(0, info.startSample);
    chain.process(mono, info.numSamples);
    juce::FloatVectorOperations::clip(mono, mono, -0.95f, 0.95f, info.numSamples);
    for (int ch = 1; ch < buffer.getNumChannels(); ++ch)
        buffer.copyFrom(ch, info.startSample, buffer, 0, info.startSample, info.numSamples);
}

// CC 80, 81 e 82 (valor >= 64) alternam os pedais 1, 2 e 3.
void MainComponent::handleIncomingMidiMessage(juce::MidiInput*, const juce::MidiMessage& m)
{
    if (! m.isController() || m.getControllerValue() < 64) return;
    const int i = m.getControllerNumber() - 80;
    if (i >= 0 && i < (int) chain.effects.size())
    {
        auto& on = chain.effects[(size_t) i]->enabled;
        on = ! on.load();
    }
}

void MainComponent::timerCallback() { for (auto* p : pedals) p->refresh(); }

void MainComponent::showSettings()
{
    if (dialog != nullptr) { dialog->toFront(true); return; }
    auto* selector = new juce::AudioDeviceSelectorComponent(deviceManager, 0, 2, 0, 2,
                                                            true, false, false, false);
    selector->setSize(520, 500);
    juce::DialogWindow::LaunchOptions o;
    o.content.setOwned(selector);
    o.dialogTitle = tr("Áudio / MIDI");
    o.useNativeTitleBar = true;
    dialog = o.launchAsync();
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff151519));
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(24.0f, juce::Font::bold)));
    g.drawText("PEDALBOARD PRO", 20, 14, 300, 36, juce::Justification::centredLeft);
}

void MainComponent::resized()
{
    auto b = getLocalBounds().reduced(14);
    auto top = b.removeFromTop(40);
    for (juce::Component* c : { (juce::Component*) &settings, (juce::Component*) &output,
                                (juce::Component*) &mode, (juce::Component*) &instrument })
        c->setBounds(top.removeFromRight(150).reduced(5, 2));
    b.removeFromTop(12);
    const int width = b.getWidth() / juce::jmax(1, pedals.size());
    for (auto* p : pedals) p->setBounds(b.removeFromLeft(width));
}
