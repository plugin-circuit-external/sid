/*
    What the editor (ui.wasm) and the engine (module.wasm) exchange beside parameters and whole states. Both sides hold a complete
    processor. The editor's never plays: it is what the editor edits and reads.

        scope     module -> UI   samples of the output for the oscilloscope, one float each
        file      both           a file of the user's folder (presets and settings), see wclap_juce/file_sync.h
        filesDone module -> UI   all of the user's files were sent
*/

#pragma once

#include "PluginProcessor.h"

#include <wclap_juce/file_sync.h>
#include <wclap_juce/protocol.h>

namespace gin_sync
{
enum Frame : uint8_t
{
    kScope = juce::webclap::protocol::firstPluginType,
    kFile,
    kFilesDone
};

/** Of one frame. The rest waits for the next one. */
constexpr int maxScopeSamples = 16384;
} // namespace gin_sync
