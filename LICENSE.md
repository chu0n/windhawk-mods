# Licensing

This repository contains separate works; there is no blanket license for third-party artwork or Windows resources.

| Files | License |
|---|---|
| `mods/themebridge/` (source and guide) | [GPL-3.0-only](licenses/GPL-3.0-only.txt) |
| `mods/rnote-no-black-border/` (source and guide), root documentation, and shared files | [MIT](licenses/MIT.txt) |

## Theme Bridge provenance

- **XAML attachment:** m417z's [UWPSpy](https://github.com/m417z/UWPSpy) (GPL-3.0) and [File Explorer Styler](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/windows-11-file-explorer-styler.wh.cpp) are implementation references. Bridge's source specifically credits UWPSpy for the TAP loader-reference workaround.
- **DirectUI and captions:** chip33's [Control Panel Color Fix](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/control-panel-color-fix.wh.cpp), which credits earlier UXTheme work by rounk-ctrl, informed the choice of DirectUI hook target. Caption design references include m417z, [adzm](https://github.com/adzm/win32-darkmode), and [Lone](https://github.com/Louis047).

These credits identify what informed the implementation. They do not establish that upstream code was copied or that every block was independently written. GPL-3.0-only remains the selected license for Theme Bridge. Before relicensing, trace any potentially adapted code to the upstream revisions used and verify the applicable terms. Preserve all required upstream notices.

GTK's small independent implementation uses MIT to permit straightforward reuse with attribution. Linking to installed GTK does not relicense GTK itself. Preserve upstream notices if adding third-party code.

No niivu theme-pack DLLs, Microsoft resource binaries, installers, or downloaded GTK themes are distributed here. Obtain those independently under their owners' terms.
