# GTK: Remove black shadow border

If a GTK window has a black border where its shadow should be, this mod removes the shadow and the space it occupies. It does not add a Windows shadow or resize the drawing canvas.

Follow the [installation guide](../../README.md#install-or-update) with [the mod source](../../mods/rnote-no-black-border.wh.cpp). Restart the target application after enabling, updating, or disabling the mod. The CSS provider stays installed until the process exits.

Rnote is the only default target. To try another GTK application, add its executable to Windhawk’s custom process inclusion list. Avoid wildcards: the mod also removes correctly rendered shadows.

Supports standard GTK 3 and GTK 4 DLLs on x64 Windows. GTK 4 has been tested visually in Rnote; verify geometry and dialogs before using another application.

See [licensing](../../LICENSE.md).
