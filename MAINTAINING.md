# Maintaining the mods

Each `mods/<id>.wh.cpp` is self-contained. Keep the filename, `@id`, settings keys, and process scope stable unless a compatibility change is intentional. Keep the embedded Windhawk README in step with the public guide. Use absolute GitHub links there; Windhawk permits images from `raw.githubusercontent.com` and `i.imgur.com`.

## Validate changes

- Compile the exact source under test in Windhawk for every declared architecture. Confirm the expected mod build actually loaded. A successful compile does not prove a visual change.
- For Theme Bridge, keep the same window open through enable, relevant settings changes, reapply, and disable. Check classic controls, file dialogs, NSIS duplicates, Control Panel, captions, and Explorer. Check a light theme and high contrast for unintended changes. Test Winver by reopening its dialog.
- For GTK, restart the app between states. Check resize, maximize, dialogs, and canvas bounds. Exercise both GTK DLL families when changing loader or CSS-provider code.
- Report regressions with the OS build, target app, reproduction steps, and redacted before/after captures. Do not post private paths, dumps, registry exports, or third-party artwork.

## Lifecycle constraints

- Repaint native surfaces asynchronously in the owning process. Do not broadcast a synthetic theme change. Repaint cannot rebuild an application-owned cache.
- Apply and restore Explorer XAML properties on the owning UI thread. Restore only values still owned by Bridge; yield to recognized competing XAML consumers. Retain code and resources if a callback cannot be safely drained.
- Finish pending hook operations before Windhawk's hook APIs expire. Do not reuse reclaimed trampolines on a retry. Keep the theme guard event-driven and separate from UI refresh.
- DirectUI categories, XAML diagnostics endpoints, and Winver resource IDs are build-dependent. Preserve stock behavior when detection fails. Do not replace a live Winver bitmap without establishing ownership and lifetime.
- GTK may load after mod activation. Keep registration and activation retry-safe; the CSS provider belongs to the target process until exit.

## Publishing

This is an independent repository. For the official catalog, follow Windhawk's [authoring guide](https://github.com/ramensoftware/windhawk/wiki/Creating-a-new-mod) and [submission rules](https://github.com/ramensoftware/windhawk-mods#submitting-a-new-mod). Submit one mod source file per PR. Keep `@github` pointed at the submitting account and increase `@version` for official updates. No repository-wide release is required.
