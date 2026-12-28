# Edit New Best!

<img src="logo.png" width="150" alt="Edit New Best! logo" />

Fine-tune how Geometry Dash celebrates new records. Edit the "NEW BEST!" banner to match your overlay, keep it out of the way, or hide it entirely.

## Features
- Position the banner in one of six presets or keep the standard placement. Presets shrink oversized banners just enough to fit the screen.
- Enter exact X/Y coordinates for a completely custom layout.
- Scale the popup from discrete reminders to full-screen spotlights.
- Shorten or extend how long the banner lingers before vanishing.
- Toggle the popup off when you want distraction-free grinding.

## Quick Start
1. Install and enable the mod through the Geode loader.
2. Play a level and hit a new personal best so the banner appears once.
3. Open the Geode overlay, find **Edit New Best!**, and choose **Settings**.
4. Adjust the sliders and toggles, then play again; the next `NEW BEST!` uses your layout.

## Settings Reference
| Setting | Type | What it controls |
| --- | --- | --- |
| Popup Position | Choice | `Default`, `Top Left`, `Top Middle`, `Top Right`, `Bottom Left`, `Bottom Middle` or `Bottom Right`. |
| Hide Popup | Toggle | Skip displaying the banner entirely. |
| Popup Scale | Number | Resize the banner from 0.1× up to 2.0×. |
| Popup Duration | Number | Seconds before the popup shrinks away, from 0.1 to 10. |
| Use Custom Position | Toggle | Use the coordinates below instead of Popup Position. |
| Custom X / Custom Y Position | Number | Where the middle of the banner goes, measured from the bottom-left corner. A 16:9 screen is 569 units wide and 320 high. |

## Compatibility & Requirements
- Geometry Dash `2.2091` on Windows, Android, macOS and iOS.
- Geode `6.2.0` or newer.
- Requires the [Geode loader](https://docs.geode-sdk.org/getting-started/) or the CLI to install.

## Building from Source
```sh
# Assuming the Geode CLI is available
geode build
```
The entry point lives in `src/main.cpp`, where the mod hooks `PlayLayer::showNewBest`, finds the popup the game has just added, and moves, scales, times or hides it.

## Repository Notes
- `mod.json` describes the mod metadata and the settings.
- `about.md` mirrors the in-game description shown to users.

## Helpful Links
- [Geode SDK Documentation](https://docs.geode-sdk.org/)
- [Geode SDK Source](https://github.com/geode-sdk/geode/)
- [Geode CLI](https://github.com/geode-sdk/cli)
- [Bindings](https://github.com/geode-sdk/bindings/)
- [Dev Tools](https://github.com/geode-sdk/DevTools)

