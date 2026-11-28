# Licensing

Copyright (c) 2026 chu0n.

Each mod is its own work with its own license, matching the `@license` tag in its source:

| Path | License |
| --- | --- |
| `mods/themebridge/` | [GPL-3.0-only](licenses/GPL-3.0-only.txt) |
| `mods/rnote-no-black-border/` and all other files (docs, scripts) | [MIT](licenses/MIT.txt) |

## Credits

One part of Theme Bridge follows an upstream work: balancing the extra loader reference that `InitializeXamlDiagnosticsEx` creates, done "as in UWPSpy" — credit to m417z's [UWPSpy](https://github.com/m417z/UWPSpy) (GPL-3.0-only). The other names in the source header (chip33, rounk-ctrl, adzm, niivu, and friends) are research references only — no code or assets from them are included. See the header comment in `mods/themebridge/themebridge.wh.cpp`.

No theme packs, Microsoft resource binaries, installers, or downloaded GTK themes are distributed in this repo; get those from their owners under their own terms. Linking to an installed GTK does not relicense GTK itself.
