# Windhawk mods by chu0n

Two mods you can build and run in [Windhawk](https://windhawk.net/). This repository contains source code, not installers or compiled DLLs.

| Mod | What it does | Source |
| --- | --- | --- |
| [Windows Theme Bridge](docs/themebridge/README.md) | Repairs selected Windows custom-theme color and branding mismatches. | [View source](mods/themebridge.wh.cpp) |
| [GTK: Remove black shadow border](docs/rnote-no-black-border/README.md) | Removes broken GTK window shadows and their padding. Targets Rnote by default. | [View source](mods/rnote-no-black-border.wh.cpp) |

## Install or update

1. Open the source link above and select **Raw**. Copy the entire file.
2. In Windhawk, choose **Create a new mod** and replace the template with the copied source.
3. Compile and enable the mod. Check its guide to see whether you need to reopen or restart the app.

To update, back up your settings and replace the source in your existing local mod. These mods are not in the official Windhawk catalog, so Windhawk will not pick up GitHub changes automatically.

See [maintenance notes](MAINTAINING.md), [licensing](LICENSE.md), and [issues](https://github.com/chu0n/windhawk-mods/issues).
