# Contributing

## Reporting a problem

Say what you did, what happened and what you expected, with:

- your game build, launcher, mod loader (ViceHook or VISE) and its version;
- the lines with `Disable Criminal Profile` from `ViceHook.log` or, with VISE, `vise.log`. If you post the whole log, look through it first: it can
  hold your Windows user name.

## Changing the mod

You need Windows and Visual Studio 2022 or 2026 with "Desktop development with C++". Everything is in
`src/DisableCriminalProfile.cpp`. Build it with

    powershell -ExecutionPolicy Bypass -File src\build.ps1

which writes `DisableCriminalProfile.asi` in the main folder.

- One change at a time, and say first what you want to do if it is more than a small fix.
- Only call game functions whose arguments are known. A wrong argument list crashes the game.
- Call them on the script thread, and not before a save is loaded: the profile functions crash without one.
- Leave the relationship between Jason and Lucia alone. It uses the same rule table as the Criminal Profile, so do not
  switch the profile off by clearing that table.
- Give back what you change when the mod loader unloads the plugin.
- Replace a function of the game with `block`. It asks ViceHook first and makes a jump of its own when that is not possible,
  as with VISE. While the other threads are stopped for that jump, do not ask for memory, log or wait for anything.
- The game runs its scripts on several threads. Change a script in memory with one write that is complete in itself.
- Story mode only. Nothing that touches online play.
- The mod loader's functions and the game's are in `src/game.h`, only the ones the mod uses. A new function of the mod loader also goes into the list in `src/build.ps1`.
- Add a line to [CHANGELOG.md](CHANGELOG.md).

## Supporting a new game build

These values at the top of the `.cpp` belong to build 1.0.2.1 and have to be found again:

| Name | What it is |
|---|---|
| `kBuild` | The number ViceHook's `getGameVersion` gives for the build |
| `kCharacters` | Where the game keeps the pointer to its table of characters |
| `kJudge` | The function that decides what an act is worth |
| `kCount` | The function that changes the number |
| `kSetValue`, `kSetStage` | The functions that the game's scripts set the number and the stage with |
| `kMessageText` | The function that takes a text out of a popup a script sends |
| `kQueueMessage` | The function every popup goes through |
| `profilePopup` | Where each kind of popup keeps the label of its text |
| `kTextTable` | The function table a text of the game starts with |
| `kProfileLabels` | The labels of the texts about the profile. New ones can come with a new build |
| `kMakeGraphic` | The function that makes a graphic from its name |
| `kScripts` | Where the game keeps its list of scripts |
| `pageEdits` | The places in the script `gamemodes` that show the profile on the Jason & Lucia page, what is there, and the jumps |

A function (`Target`) has four values: where it is, how many bytes its first instructions have that work at any address (at
least 5, whole instructions only, no jumps or calls), how many first bytes are checked, and those bytes.

Never remove the check of the build or of the first bytes. They keep the mod from changing the wrong place.

## Testing

There are no automatic tests in this folder. Try a change in the real game, with a copy of your save:

1. Load a save. The log should say `the profile is locked at Professional`. Try it with ViceHook and with VISE.
2. Commit crimes as Jason and as Lucia. No popup about the profile should come, and other popups still should.
3. Open the Jason & Lucia page: no Criminal Profile row, and all other rows still there. Hold the button to switch character: no faces.
4. Set `HideProfileUI=0` and restart: the row and the faces are back, at Professional.
5. Load a save with a bad profile. It should go back to Professional.
6. Save, load again, and play a mission to see that nothing else changed.

Say in your change what you tried, and on which launcher, mod loader and version.

## License

Your contribution goes under the project's
[PolyForm Noncommercial License 1.0.0](LICENSE.md). Only add material you may share, list anything by
others in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md), and never add files or code taken from the game.
