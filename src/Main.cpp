#include "MainComponent.h"

class App : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override { return "Pedalboard Pro Desktop"; }
    const juce::String getApplicationVersion() override { return "0.1.0"; }
    void initialise(const juce::String&) override { window = std::make_unique<Window>(); }
    void shutdown() override { window = nullptr; }
private:
    struct Window : juce::DocumentWindow
    {
        Window() : DocumentWindow("Pedalboard Pro Desktop", juce::Colours::black, allButtons)
        {
            setUsingNativeTitleBar(true);
            setContentOwned(new MainComponent(), true);
            setResizable(true, false);
            setResizeLimits(900, 640, 2560, 1440);
            centreWithSize(getWidth(), getHeight());
            setVisible(true);
        }
        void closeButtonPressed() override { JUCEApplication::getInstance()->systemRequestedQuit(); }
    };
    std::unique_ptr<Window> window;
};

START_JUCE_APPLICATION(App)
