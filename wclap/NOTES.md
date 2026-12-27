# SID

A WCLAP port of [SID](https://github.com/FigBug/SID) by Roland Rabien (GPL-3.0, release v1.1.10), a synthesizer on Dag Lem's reSID 0.16. It
is not an official build.

Build: `scripts/build-port.sh ../sid` in `circuit-forge`. Only the submodule `modules/gin` is needed.

## What works

`check-port.sh` passes. Tried by script in the kit's test page, in Chromium, WebKit and Firefox: all knobs, the oscilloscope, choosing, saving,
overwriting and deleting presets, reopening the editor, loading a state while a list or dialog is open, everything also while the host has
paused the audio.

Natively, 264 of 264 fixed settings sound identical to the bit with the original: every parameter, 80 random settings with four kinds of
notes, 44.1 to 192 kHz, blocks of 1 to 1000 and of changing size. With parameters that change while it plays it is identical too, except
where Voices changes (see below).

Eight voices at once are eight chips: about 25 % of one core of an M-series Mac, one voice 3 %.

## What was changed

- After a reset, or when the host activated it again, the plugin stayed silent until the parameters moved.
- Notes hung after a reset, and when Voices was changed while keys were held. "All sound off" (CC 120) works.
- Held keys and the chip's registers are kept in fixed memory, not allocated while playing. Voices used later know the pitch bend.
- A preset or state sets each parameter once, not first to its default. Values that are no numbers are refused.
- Gin, the author's library, is built from a short list of its files. `wclap/gin` has changed copies of some: no MIDI learn, no checks for updates
  and news, no folder watcher. Choices in the preset list are no longer ignored for two seconds after a state was loaded.
- Preset names are compared without regard to case, "Default" can't be replaced, and names may begin with `~`.
- The icons are drawn anew, as the origin of the original's isn't stated. Dialogs dim the picture behind them and no longer make the
  window narrower.

The user's presets are kept by the module as long as its host keeps the plugin's files. Factory presets that were deleted return when the
editor is opened again.

## As in the original

- The output is mono. When all voices are busy, new notes are dropped.
- Notes above about 3995 Hz have a wrong pitch, as the chip's registers end there.
- Pitch bend without a held key moves a note that is fading to a very low pitch.
- The first block after activation has a click, as the chip's volume goes up.

Not tested: the page in a native host, long sessions, touch.
