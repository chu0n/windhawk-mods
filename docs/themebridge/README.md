# Windows Theme Bridge

If a custom Windows theme leaves parts of Explorer or a dialog unreadable or mismatched, Theme Bridge can fix some of those surfaces. It does not install themes.

## What it repairs

- Known Explorer surfaces such as Home and Gallery. Bridge yields XAML ownership to recognized competing mods, including Explorer Styler.
- Unreadable color pairs in classic controls, supported installer dialogs, common file dialog footers, and selected Control Panel surfaces.
- Classic window title bars, when enabled. Leave other caption-color mods off for the same windows.
- Winver branding, with optional artwork supplied separately.

## Install and use

Follow the [installation guide](../../README.md#install-or-update) with [the mod source](../../mods/themebridge.wh.cpp). Windhawk lists the component settings. Keep the default process exclusions unless you are testing a specific compatibility issue.

Bridge targets x86 and x64. ARM64 is not supported. Chromium and CEF hooks are experimental and off by default. Bridge leaves high contrast and app-owned palettes alone.

Supported windows can update in place when you enable the mod, change its settings, or disable it. If a window still shows the old colors, reopen it. Always reopen Winver after changing its artwork.

The optional theme guard under **Experiments** restores a `.theme` file you select when Windows resets the active theme. It listens for registry changes rather than polling. Disable it before intentionally switching themes.

See [maintenance notes](../../MAINTAINING.md) and [licensing and attribution](../../LICENSE.md).
