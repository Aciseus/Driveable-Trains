# Disable Criminal Profile

By **Aciseus**

Locks the Criminal Profile of Jason and Lucia at Professional in GTA VI story mode. Whatever you do, it does not go up or
down: nothing is counted any more, bad or good. A profile that is already bad goes back to Professional, from Psycho and
the permanent last stage (Irredeemable) too.

It also takes the Criminal Profile off your screen: its popups and warnings, its one row on the Jason & Lucia page, and
the faces on the display you hold to switch character. The Jason & Lucia page itself and all other stats on it stay.

## You need

- GTA VI build 1.0.2.1. On any other build the mod does nothing and says so in the log.
- A mod loader: [ViceHook](https://github.com/0x000NULL/vicehook/releases) 0.12 or newer, or VISE. Neither is included.

## Install

1. Close the game.
2. Make a copy of your save. The clean profile becomes part of your next save, and removing the mod does not bring the
   old one back.
3. Copy `DisableCriminalProfile.asi` into the folder your mod loader reads. The other folder does nothing:

   | You use | Folder on VODKA | Log |
   |---|---|---|
   | VISE | `%LOCALAPPDATA%\VODKA\plugins` | `%LOCALAPPDATA%\VODKA\vise.log` |
   | ViceHook | `%LOCALAPPDATA%\VODKA\mods` | `ViceHook.log` in the same folder |

   With another launcher and ViceHook it is the mods folder, the one that has `ViceHook.dll` in it, and not a `scripts`
   folder. A file whose name ends in `.disabled` is not loaded.
4. Optional: copy `DisableCriminalProfile.ini` into the same folder, to change the settings below.

To remove the mod, close the game and delete both files. The profile then counts again, starting from clean.

## Settings

| `DisableCriminalProfile.ini` | |
|---|---|
| `NoWitnessReports=1` | Witnesses do not report your crimes to the police (the default). `0` leaves them as in the normal game. The profile stays locked either way. |
| `HideProfileUI=1` | The Criminal Profile is not shown anywhere listed above (the default). `0` leaves everything the game shows as it is. The profile stays locked either way. |

Restart the game after a change.

## Check that it works

1. Load your story save and open the log (see [Install](#install)). You should see
   `Disable Criminal Profile 1.0.2 by Aciseus: running, the profile is locked at Professional, its popups are off`, and
   `... was at -63.0 (stage 0), put back to 0` if your profile was not clean.
2. The log should also have `taken off the Jason & Lucia page` and `taken off the character switch display`.
3. Commit a few crimes: no popup about your profile should come. Within a minute the log adds a line with the number of
   acts that were not counted, of changes by the game's scripts that were refused, and of popups that were not shown.
4. Open the Jason & Lucia page: the Criminal Profile row should be gone, and all other rows still there. Hold the button
   to switch character: there should be no profile face on either of them.

| The log says | Meaning |
|---|---|
| Nothing about Disable Criminal Profile | The file is in the wrong folder, or the mod loader does not load |
| `made for game build 1.0.2.1 ... Doing nothing` | Your game is another build |
| `put back to Professional every frame (it could not be locked)` | The backup way is used. The profile can move for a moment, then it is Professional again |
| `its popups are on (they could not be switched off)` | The game may still show popups about the profile |
| `could not be taken off the Jason & Lucia page` | The Criminal Profile row is still there. It stays at Professional |
| `could not be taken off the character switch display` | The faces are still there. They stay at the one for Professional |
| Nothing about the character switch display | The game has not made that display yet, or makes it in another way. If you still see the faces, please report it |
| `the game did not keep ... at 0` | The game refused the change. Please report it |

## What it does not do

- It does not remove wanted stars.
- It does not touch the relationship between Jason and Lucia.
- It does not remove the Jason & Lucia page or any other stat on it, only the Criminal Profile row.
- It does not change the game's settings menu, which still has a switch for Criminal Profile notifications, or a few
  tips about Focus that mention the profile.
- It is for story mode only.

## How it works

The game calls the Criminal Profile "temperament": one number for each character (0 is clean, which the game shows as
Professional, its top level; below 0 goes towards Psycho) and a stage from 0 to 3, where 3 is permanent. The plugin works
in three layers:

1. The game's two functions that judge an act and count it are replaced by ones that do nothing, so the number does not
   change and their notices are not sent.
2. The two functions that the game's scripts set the number and the stage with can only set 0 for Jason and Lucia.
3. At every script tick it reads the number and the stage, and sets them to 0 if they are not. This cleans a save that is
   already bad, and keeps the profile clean even if the other layers are not possible.

ViceHook puts the plugin's functions in place of the game's. VISE does not do that for a plugin, so there the plugin does it
itself. Either way it only happens if a function starts with the expected bytes, and it is undone when the mod loader
unloads the mod.

What the game shows is taken away in three places (`HideProfileUI`):

- **Popups.** Every popup of the game goes through one queue. The ones with a text about the profile (124 texts) are
  refused there, the way the game refuses a popup itself. All others go through.
- **The Jason & Lucia page.** The script that fills the page adds its rows one by one. It skips the profile's row and
  gets "no level" for both characters. This changes three places in the game's memory, not in its files, and only if all
  three are as expected. They are put back when the mod loader unloads the mod.
- **The character switch display.** The game makes each face as a graphic with a name of its own. It gets an empty one
  instead.

The third layer uses the functions the game's own scripts use:

| Function | Does |
|---|---|
| `0xDBC5FD94E329B1B7`(character) | reads the number |
| `0x4FA3A918D3A62600`(character, number) | sets the number |
| `0x8E7E5529D775CC9F`(character) | reads the stage |
| `0xB99BA0E3611EFFBB`(character, stage) | sets the stage |
| `0x69669A8B7D0EE1ED`(ped, on) | stops witness reports about a ped |

`character` is `joaat("jason")` or `joaat("lucia")`.

## Build

    powershell -ExecutionPolicy Bypass -File src\build.ps1

You need Visual Studio 2022 or 2026 with "Desktop development with C++". Nothing else is needed: what the mod
uses of the mod loader and of the game is in `src\game.h`.

## More

- [CHANGELOG.md](CHANGELOG.md): what changed in each version
- [CONTRIBUTING.md](CONTRIBUTING.md): reporting a problem, changing the mod, supporting a new game build
- [LICENSE.md](LICENSE.md): PolyForm Noncommercial License 1.0.0
- [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md): material by others

## License

[PolyForm Noncommercial License 1.0.0](LICENSE.md): you may use, change and share this mod for any noncommercial purpose.
When you share it, include the license and its `Required Notice:` line. Material by others keeps its own license, see
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

Not affiliated with Rockstar Games or Take-Two Interactive.
