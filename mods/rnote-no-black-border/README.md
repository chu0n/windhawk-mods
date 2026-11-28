# GTK: Remove black shadow border

Some GTK apps on Windows render their window shadow as a solid black border. This mod removes the shadow and the space it takes up. It doesn't add a Windows-style shadow or resize the drawing area.

To install, follow the [installation guide](../../README.md#install-or-update) with [the mod source](rnote-no-black-border.wh.cpp), then restart the target app after enabling, updating, or disabling the mod. The CSS provider stays loaded until the process exits.

Rnote is the only default target. To try another GTK app, add its executable to Windhawk's custom process inclusion list — and avoid wildcards, since the mod will also strip correctly rendered shadows.

Works with standard GTK 3 and GTK 4 DLLs on x64 Windows. GTK 4 has been visually checked in Rnote; verify geometry and dialogs yourself before using it with another app.

See [licensing](../../LICENSE.md).
