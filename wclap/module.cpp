// SID as module.wasm: the original's processor without its editor (GIN_HEADLESS), wrapped by circuit-forge's plugin.cpp.
// SynthPage is the module's end of sync.h.

#include <wclap_juce/plugin.h>

#include <clap/plugin-features.h>

#include "sync.h"

namespace
{
struct SynthPage final : wclap_juce::PageExtension
{
    void opened() override
    {
        justOpened = true;
        files.forget();
        sendingFiles = true;
    }

    void receive (juce::AudioProcessor&, uint8_t type, const void* payload, size_t size) override
    {
        if (type == gin_sync::kFile)
            files.receive (payload, size);
    }

    void update (juce::AudioProcessor& processor, const Sender& send) override
    {
        if (sendingFiles && files.sendChanges ([&] (const std::vector<uint8_t>& payload) { send (gin_sync::kFile, payload.data(), payload.size()); }, 1 << 20))
        {
            sendingFiles = false;
            send (gin_sync::kFilesDone, nullptr, 0);
        }

        auto& fifo = static_cast<SIDAudioProcessor&> (processor).fifo;
        if (std::exchange (justOpened, false))
            fifo.pop (fifo.getNumReady()); // from before the page was there

        if (const auto numSamples = std::min (fifo.getNumReady(), gin_sync::maxScopeSamples); numSamples > 0)
        {
            scope.resize ((size_t) numSamples);
            fifo.readMono (scope.data(), numSamples);
            send (gin_sync::kScope, scope.data(), scope.size() * sizeof (float));
        }
    }

private:
    bool justOpened = false, sendingFiles = false;
    std::vector<float> scope;
    wclap_juce::FileSync files { juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory).getChildFile ("SocaLabs/SID") };
};
} // namespace

std::unique_ptr<wclap_juce::PageExtension> wclap_juce::createPageExtension() { return std::make_unique<SynthPage>(); }

const wclap_juce::PluginInfo& wclap_juce::getPluginInfo()
{
    // Id and features as in the original's own CLAP
    static const char* const features[] = { CLAP_PLUGIN_FEATURE_INSTRUMENT, CLAP_PLUGIN_FEATURE_SYNTHESIZER, "chiptune", nullptr };

    static const PluginInfo info {
        "com.socalabs.SID",
        "SID",
        "SocaLabs",
        "https://socalabs.com/",
        JucePlugin_VersionString,
        "Emulation of the SID sound chip",
        features,
        "/ui/index.html",
        960,
        258
    };

    return info;
}
