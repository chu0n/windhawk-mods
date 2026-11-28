# Windows Theme Bridge

Custom Windows themes sometimes leave parts of Explorer or a dialog looking wrong — unreadable text, mismatched colors, stale branding. Theme Bridge patches those surfaces. It doesn't install or change themes itself.

## What it fixes

- Known Explorer surfaces like Home and Gallery. If a recognized competing styling mod (such as Explorer Styler) owns a surface, Bridge leaves it alone.
- Low-contrast color pairs in classic controls, supported installer dialogs, common file dialog footers, and some Control Panel pages.
- Classic window title bars, if you turn that on. Don't run other caption-coloring mods on the same windows at the same time.
- The Winver (About Windows) banner, if you point it at artwork.

## Install and use

Follow the [installation guide](../../README.md#install-or-update) with [the mod source](themebridge.wh.cpp). Windhawk shows all the component settings in the UI — keep the default process exclusions unless you're chasing a specific compatibility issue.

Bridge builds for x86 and x64 (no ARM64). The Chromium and CEF hooks are experimental and off by default. High-contrast themes and app-owned palettes are left alone.

Open windows usually update in place when you enable the mod, change its settings, or disable it; if one doesn't, just reopen it. Always reopen Winver after changing its artwork.

There's also an optional theme guard under **Experiments**: pick a `.theme` file and Bridge restores it if Windows resets your active theme. It watches the registry instead of polling, so leave it off if you switch themes on purpose.

See [maintenance notes](../../MAINTAINING.md) and [licensing and attribution](../../LICENSE.md).
