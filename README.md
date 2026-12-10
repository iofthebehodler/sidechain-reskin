# Sidechain Reskin

Simplified graphics for the [open-field Sidechain pack](https://github.com/seajaysec/open-field-packs/tree/main/sidechain) for the Teenage Engineering OP-1 Field.

![Sidechain interface](sidechain.png)

## Download

[Download the compiled Sidechain pack from GitHub Releases](https://github.com/iofthebehodler/sidechain-reskin/releases)

Copy `sidechain.pack` into the OP-1 Field's open-field pack installation folder using your usual open-field installation procedure. Use a release compatible with your installed firmware.

## Changes

- Minimal envelope visualization with independent attack, hold and release geometry.
- Encoder-colored parameter labels and SHIFT-accessible alternate parameters.
- Active track indicator and minimum fill depth at maximum attenuation.
- Experimental v22: progressive-fill playhead replacing the moving white dot.

## Status

Version 22 is experimental. Native compilation and device registration have not yet been confirmed. Source upload is pending.

## Build

With the source files present and a configured [open-field SDK](https://github.com/LaP0573/open-field), run:

```sh
python3 -I build_sidechain.py --open-field /path/to/open-field
```

On success, the pack is written to the SDK's `out/sidechain.pack`.

## Attribution

Based on the original Sidechain pack from [seajaysec/open-field-packs](https://github.com/seajaysec/open-field-packs). Retain the original license and font notices when distributing the source.
