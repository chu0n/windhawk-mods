# Windhawk mods by chu0n

A small collection of [Windhawk](https://windhawk.net/) mods I maintain. This repo holds mod sources only — no installers, no compiled DLLs — so what you read here is exactly what gets compiled.

| Mod | What it does | Source |
| --- | --- | --- |
| [Windows Theme Bridge](mods/themebridge/README.md) | Fixes the colors and branding that custom Windows themes break in Explorer, classic dialogs, and Control Panel. | [View source](mods/themebridge/themebridge.wh.cpp) |
| [GTK: Remove black shadow border](mods/rnote-no-black-border/README.md) | Removes the broken black GTK window shadow and the padding it eats. Targets Rnote by default. | [View source](mods/rnote-no-black-border/rnote-no-black-border.wh.cpp) |

## How the repo is organized

Every mod gets its own folder under `mods/`, and everything about that mod lives there:

```
mods/<mod-id>/
├── <mod-id>.wh.cpp   # the mod itself — the filename must match the @id inside the file (a Windhawk rule)
├── README.md         # the guide shown in Windhawk, kept in sync with the ==WindhawkModReadme== block
└── MAINTAINING.md    # notes for maintaining this specific mod
```

Anything that applies to the whole repo — this README, `MAINTAINING.md`, `LICENSE.md`, the license texts, the validation `scripts/`, and CI — sits at the root.

## Install or update

1. Open the mod's source link above, hit **Raw**, and copy the whole file.
2. In Windhawk, choose **Create a new mod** and paste over the template.
3. Compile and enable the mod. Check the mod's own guide for whether you need to reopen or restart the target app.

To update a mod you already have, back up your settings and paste the new source over the old one. These mods aren't in the official Windhawk catalog, so Windhawk won't pick up GitHub changes on its own.

Also see [MAINTAINING.md](MAINTAINING.md) for how I work on these, [LICENSE.md](LICENSE.md) for licensing, and [issues](https://github.com/chu0n/windhawk-mods/issues) to report a problem.
