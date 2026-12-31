# Driveable Trains 1.0.1

By **Aciseus**

Drive the AI trains of GTA VI: freight trains, passenger trains and the metro. Story mode only.

Taking the driver's seat, driving and getting out have worked in the real game with VISE on game build 1.0.2.1. Everything else
was tested against a stand-in for the game. See [What to look out for](#what-to-look-out-for).

## Install

You need a mod loader: a recent [ViceHook](https://github.com/0x000NULL/vicehook/releases), or VISE. Neither is included.

1. Close the game.
2. Copy `DriveableTrains.asi` and `DriveableTrains.ini` into the folder your mod loader reads:

   | You use | Folder |
   |---|---|
   | VODKA with VISE | `%LOCALAPPDATA%\VODKA\plugins` |
   | VODKA with ViceHook | `%LOCALAPPDATA%\VODKA\mods` |
   | larp or another port with ViceHook | The mods folder that has `ViceHook.dll` in it |

To remove the mod, close the game and delete both files. It changes nothing in your save or the game's files.

## Drive

Walk up to a train until the game says `Press T to drive this train`, then press T. You are put into the driver's seat, and
the AI driver moves to another seat.

| Keyboard | Controller | |
|---|---|---|
| T | LB + D-pad down | Drive the train. Again, when it stands: get out |
| W | RT | Faster |
| S | LT | Slower. When it stands, press again to go backwards |
| Space | RB | Emergency brake |
| H | Left stick | Horn |

The train keeps its speed when you let go. It does not stop at stations by itself while you drive. When you get out, the
AI driver takes over again.

Small driverless trains have no driver's seat. You ride in them, or stand inside, and control the speed the same way.

## Settings

Keys, top speed, acceleration and braking are in `DriveableTrains.ini`. Restart the game after a change.

With `GameControls=1` the mod only puts you into the driver's seat, and you drive with the controls the game itself has
for trains.

## What to look out for

- Save first, and leave trains alone that belong to a mission.
- Nothing brakes for you: there can be another train on the track.
- With VISE, trains are only found on game build 1.0.2.1. With ViceHook other builds can work too, but there the game's
  own top speed for the train applies.
- If something does not work, look for `Driveable Trains:` in the log: `vise.log` in the VODKA folder, or `ViceHook.log`
  beside `ViceHook.dll`.

## Changes

- **1.0.1**: Trains are found with VISE too; in 1.0.0 nothing happened there. Keys also work if the mod loader does not
  pass them on. T works a little further from the train, and when it finds none, the log (and near a train the screen)
  says why. The source is all the mod's own now: `src/game.h` takes the place of the ViceHook SDK.
- **1.0.0**: First version.

## Build

`powershell -ExecutionPolicy Bypass -File src\build.ps1` (Visual Studio 2022 or 2026 with the C++ workload).

Not affiliated with Rockstar Games or Take-Two Interactive. License: [LICENSE.md](LICENSE.md)
