# Maintaining these mods

Each mod lives in its own folder under `mods/<id>/`: the source `<id>.wh.cpp`, the public `README.md` (which gets embedded into the mod's `==WindhawkModReadme==` block), and any mod-specific notes in `mods/<id>/MAINTAINING.md`. Shared tooling is in `scripts/`. CI (`.github/workflows/validate.yml`) checks on every push and PR that each embedded README matches its guide.

A few things stay stable on purpose: the filename, the `@id`, the settings keys, and which processes a mod targets. Don't change them unless a compatibility break is intentional — saved user settings and Windhawk's process targeting both depend on them.

Keep the embedded README in the source in step with the public guide: run `pwsh scripts/sync-readmes.ps1` to embed, or add `-Check` to just verify. The embedded copy must use absolute GitHub links (the script rewrites relative ones for you), and Windhawk only allows images from `raw.githubusercontent.com` and `i.imgur.com`.

## Adding a new mod

1. Create `mods/<mod-id>/` and put the mod in `mods/<mod-id>/<mod-id>.wh.cpp`. The [official authoring guide](https://github.com/ramensoftware/windhawk/wiki/Creating-a-new-mod) has the details: `@id` may only contain `0-9`, `a-z`, and `-`, and it must match the filename.
2. Write the guide as `mods/<mod-id>/README.md`, then run the sync script to embed it in the source.
3. Put anything mod-specific — test checklist, lifecycle quirks — in `mods/<mod-id>/MAINTAINING.md`.
4. Before publishing, run `pwsh scripts/check.ps1` locally to strict-validate every mod's metadata and settings with a locally installed Windhawk 2.0 CLI (`windhawk-cli.exe`). CI intentionally does not do this — it only checks README sync.
5. Keep experiments and build output out of the repo; what's published is source, guide, and notes.

## Checking changes

- Compile the exact source you're testing in Windhawk for every architecture the mod declares, and confirm that build actually got loaded. A green compile alone doesn't prove anything changed visually.
- Follow the per-mod checklist in `mods/<id>/MAINTAINING.md`.
- When reporting a regression, include the OS build, the target app, steps to reproduce, and before/after captures — with private paths, dumps, registry exports, and third-party artwork redacted.

## Publishing to the official catalog

This repo is independent. To get a mod into the official catalog, follow Windhawk's [authoring guide](https://github.com/ramensoftware/windhawk/wiki/Creating-a-new-mod) and [submission rules](https://github.com/ramensoftware/windhawk-mods#submitting-a-new-mod). The catalog accepts a single file per PR (`mods/<mod-id>.wh.cpp`), so submit just the `.wh.cpp` out of `mods/<mod-id>/` — nothing else from this repo. Keep `@github` pointing at the submitting account, and bump `@version` for each official update. There's no repo-wide release process.
