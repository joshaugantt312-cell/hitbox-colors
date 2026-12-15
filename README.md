# Hitbox Colors (Geode mod, GD 2.209x)

Recolors the **player's hitbox** (outer box + small inner box) when hitboxes are shown,
either with Mega Hack's *Show Hitboxes* or GD's own practice-mode hitboxes.
Spikes, blocks and other objects keep their normal colors.

## Settings (Geode → Hitbox Colors → ⚙)
- Enabled
- Outer hitbox outline / fill color (RGBA)
- Inner hitbox outline / fill color (RGBA)
- Recolor Player 2 (dual mode)
- Rainbow mode + speed

## Build

### Easiest: GitHub Actions (no tools needed on your PC)
1. Make a new GitHub repo and upload this whole folder (including `.github/`).
2. Open the **Actions** tab. The "Build Geode Mod" workflow runs on its own.
3. Download the **Build Output** artifact. It has `fruitdev.hitbox_colors.geode` inside.
4. Copy that file into
   `%LOCALAPPDATA%\GeometryDash\geode\mods` (or the `geode\mods` folder next to your
   Steam `GeometryDash.exe`), then restart GD.

### Local build (Windows)
1. Install Visual Studio 2022 (C++ workload), CMake, and the Geode CLI.
2. `geode sdk install` then `geode sdk install-binaries`
3. In this folder: `geode build`
4. The `.geode` file is put into your GD mods folder automatically.

## Notes
- `mod.json` targets GD **2.2091** with Geode **6.1.0**. If your Geode or GD shows a
  different 2.209x number, change the `"gd"` / `"geode"` values to match.
- Hitbox trails from Mega Hack keep Mega Hack's colors; only the player's current hitbox is recolored.
