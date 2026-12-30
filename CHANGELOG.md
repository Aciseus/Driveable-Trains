# Changelog

## 1.0.2 (2026-12-26)

### Fixed
- With VISE the profile could still go up and down, and its popups still came, such as `Warning` and `Final warning`. VISE
  does not put a plugin's functions in place of the game's, which everything but the per-frame reset needs. The mod now
  does that itself when the mod loader does not.

### Changed
- The profile is locked at Professional: the game's scripts can no longer set another level or stage for Jason and Lucia
  either.
- The log says `locked at Professional`, and how many changes by scripts were refused.
- The README says which folder and which log belong to VISE and which to ViceHook.
- The ViceHook SDK (`src/sdk`) is gone from the source. The mod has its own small file for it, `src/game.h`. Nothing changes in the game.
- Aciseus is named as the author, also in the log.

### Kept
- With ViceHook everything is put in place by ViceHook, as before.

## 1.0.1 (2026-12-24)

### Added
- Popups about the Criminal Profile are not shown: the warnings, the levels, what an act did to it, and the tips about it.
  Other popups still come.
- The Criminal Profile row is gone from the Jason & Lucia page, for both characters. The page and its other stats stay.
- The profile faces are gone from the display you hold to switch character.
- `HideProfileUI=0` in `DisableCriminalProfile.ini` leaves everything the game shows as it is.
- The log says whether the popups are off, whether the page and the switch display were changed, and how many popups were
  not shown.

### Kept
- The profile is switched off and kept at 0 in the same way as in 1.0.0.

## 1.0.0 (2026-12-23)

This release still calls itself 1.1 in `ViceHook.log`. 1.0.1 is the newer one.

### Changed
- The profile is switched off where the game counts it, instead of only being put back to clean afterwards. This covers
  every level, Psycho and Irredeemable included.
- The license is the PolyForm Noncommercial License 1.0.0.
- The log says whether the profile is switched off or only put back, and how many acts were not counted.

### Fixed
- The game could still show its short notice when an act counted against you. Those notices are blocked too.

### Kept
- The profile is still checked every frame. That cleans a save that is already bad, and is the backup if the profile
  cannot be switched off.

## Before 1.0.0 (2026-12-23)

### Added
- Keeps Jason's and Lucia's Criminal Profile at 0 by putting it back every frame, the permanent last stage included.
- Witnesses do not report your crimes. `NoWitnessReports=0` in `DisableCriminalProfile.ini` leaves them as in the normal
  game.
- Does nothing on another game build than 1.0.2.1, and says so in `ViceHook.log`.
