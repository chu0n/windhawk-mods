# Maintaining GTK: Remove black shadow border

Notes specific to `rnote-no-black-border.wh.cpp`. Everything that applies to all mods is in [MAINTAINING.md](../../MAINTAINING.md).

## Checking changes

- Restart the app between states, then check resize, maximize, dialogs, and canvas bounds. When touching loader or CSS-provider code, exercise both GTK DLL families.

## Lifecycle constraints

- GTK can load after the mod is already active, so registration and activation must be safe to retry. The CSS provider belongs to the target process until it exits.
