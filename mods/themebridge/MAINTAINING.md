# Maintaining Theme Bridge

Notes specific to `themebridge.wh.cpp`. Everything that applies to all mods is in [MAINTAINING.md](../../MAINTAINING.md).

## Checking changes

- Keep one window open through enable, settings changes, reapply, and disable, and watch classic controls, file dialogs, NSIS installer duplicates, Control Panel, captions, and Explorer. Also spot-check a light theme and high contrast for anything unintended, and reopen Winver to test its banner.

## Lifecycle constraints

- Repaint native surfaces asynchronously in the process that owns them, and never broadcast a fake theme change — repaint can't rebuild a cache the app owns.
- Explorer XAML properties must be applied and restored on the owning UI thread. Only restore values Bridge still owns, yield to recognized competing XAML consumers, and keep code and resources around if a callback can't be drained safely.
- Finish pending hook operations before Windhawk's hook APIs expire, and never reuse a reclaimed trampoline on a retry. The theme guard stays event-driven and separate from UI refresh.
- DirectUI categories, XAML diagnostic endpoints, and Winver resource IDs vary by Windows build. When detection fails, keep stock behavior. Never swap a live Winver bitmap without establishing ownership and lifetime first.
