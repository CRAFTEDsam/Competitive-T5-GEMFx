# Plugin Changelog
- Initially, this was a mod for Steam. When Plutonium released their T5 refactor, it was converted to support their platform as they have a much more stable infastructure for modifying the game.
- Prior to becoming a Plutonium plugin, versioning was a bit inconsistent. Changes were also heavily undocumented, so a change or two might be missing.

## r744 - December 17th, 2026
- Removed automatic box restarting component until after a proper discussion has taken place.

## r770 - December 16th, 2026
- Enabled box restarting in Co-Op.
- Removed spawn locations from box restart component.
- Switched strategy for getting fonts.

## r766 - December 15th, 2026
- Fixed off-host timers not syncing correctly.
- Fixed plugin fonts disappearing after a pause_hard.
- Overlay will now scale with the screen size.
- Imported "box error and resets" spreadsheet information to the Cheat Sheet.
- Added SPH display at the end of the round, as well as to the Cheat Sheet.
- Added preview for trap timers so that it is easier to set up.
- Added "first box", read the README for more information.

## r745 - October 25th, 2026
- Added "Refresh Fonts" button to the Game UI tab, this serves as a possible way to fix timers/trackers from disappearing after using the `pause_hard` command. If this proves to be effective, a more proper fix will be implemented.
- Added a warning in the demos menu about disabling the `fx_enable` dvar to prevent a vanilla crash when viewing them.
- Added `pl_debugPrints` dvar for printing of played sound file paths for easier modification.
- Added toggle for the 25 day fix that exists in Plutonium, this makes the fade command obsolete when enabled.

## r736 - September 7th, 2026
- Fixed player control method on Ascension with the game timer.

## r733 - September 1st, 2026
- Fixed tracker labels toggle still using the old dvar.

## r730 - August 16th, 2026
- No longer makes an attempt to update when theres multiple instances.
- Removed the Mule Kick toggle in favor of Plutonium's in-game setting.

## r727 - July 31, 2026
- The plugin will now flash at the end of a campaign mission, this will vary from mission to mission.
- Removed plugin aim and velocity trackers in favor of Plutonium's native ones (`cg_drawVelocity` and `cg_drawViewAngles`), which are now in the plugin menu.

## r724 - July 24, 2026
- Stopped setting the Mule Kick dvar while Strat Tester is loaded.

## r722 - July 11, 2026
- Fixed a problem with the `Enable Mule Kick` toggle not saving.

## r719 - July 1, 2026
- Added the following while in a campaign mission to align with speedrunning rules:
	- Fixed Backspeed is force disabled.
	- FPS, Velocity & FOV values will be drawn to the screen.

## r715 - May 24, 2026
- Fixed edgecase with the updater checking for multiple plugin files (thanks CRAFTEDsam).
- `sv_cheats` will only be reset to 0 upon restart if you're not in the Strat Tester mod.
- Killed drawing for plugin hud for non-host players in Co-Op.
- Disclaimers now wrap in the in-game menu properly.
- Removed the PAP Timer module from the plugin, as it became a bit controversial among Co-Op players.

## r706 - May 21, 2026
- Fixed a potential issue with character viewmodels being invisible when taking a zipline.

## r704 - May 20, 2026
- Fixed trap timers not accounting for the switch animation time.
- Improved error handling.

## r700 - May 14, 2026
- The plugin will now *automatically* check for an update upon game-start. If an update is found, it will be downloaded and Plutonium will automatically be restarted to load the new plugin version.
	- You can pause plugin updates with the `-noupdate` command line flag.
- Added in-game aim tracker, along with a button to reset the value back to 0.
- Added a new optional timing method to the game timer, you can now make it start at the exact time that the player gains control.
- Added the ability to reset all settings in the current in-game menu tab.
- Added a search bar to the in-game menu for the current tab.
- Added a button that opens the GitLab page in the in-game menu.
- The plugin's watermark now only shows while paused or on the main menu. It is also now more closely styled to match Plutonium's watermark.
- Round timer has changed drastically:
   - Now activates when `start_of_round` is notified, and pauses when `end_of_round` is notified, the timing overall is the most accurate out of any timer available.
   - On Call of The Dead, the timer will start when George is first attacked. This logic will not apply on Strat Tester, as the delay was removed in the mod.
   - On Moon, NML should be handled properly now.
- Trap timer behavior has been dialed down a bit, it no longer shows the name, but is more accurate due to switching to notifies.
- Discontinued the lite version of the plugin, as there is no reason for it to exist at this point.
- Removed the individual plugin tracker offset. It now goes off of the normal Draw FPS offset.
	- This was causing issues for integrity, as the trackers would block the identifier by default unless paused.
- Moved the debug info offset options to the Trackers tab, they are now listed under the "Tracker Options" section.
- Introduced the "Cheat Sheet" tab, this contains the most common information for the game:
	- All tracked special rounds. This supports dog rounds, doc rounds & monkey rounds. 
		- George maxes will not be supported until the community can come to a conclusion on whether or not automatically tracking those should be allowed period, since it can change how you track your drop cycle. TIM's command was already disallowed because of this.
	- All of your missed insta-kill rounds.
	- All of your round times, the following rounds are tracked: 5, 10, 15, 20, 25, 30, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 110, 120, 130, 140, 150, 160, 163, 170, 180, 190, 200, 210, 220, 230, 240, 250, 255.
	- Claymores chart, contains the amount of claymores it takes to start killing zombies at on round 30-75.
	- How many scav shots it takes to kill on each round, up until 78.
	- All rounds that the instakill powerup will work on round 139 and above.
	- Nuke times for all player counts, when the round timer is past these times, you can pick up a nuke and it will end the round, assuming you have been constantly killing zombies.
	- All known insta kill rounds up to 256.

### Anticheat
- The plugin will now automatically flash the hashes upon game over, this is the most important flash time of all so that we can see if something was modified during the game.
- The automatic hashes flash has been changed from the time based solution to a round based one. Every 8th round after round 100 (so round 28, 38, etc.) will now flash hashes accordingly.
	- Round speedrun rounds have been accounted for as well. At the end of round 28, 48, 68 and 98 the hashes will be flashed.
	- The reason these are not done before round speedrun rounds, is to not ruin player screenshots, while maintaining integrity.
	- It will not flash if the next round is an insta kill round.

### Bug Fixes
- Fixed crash when loading a mod.
- Fixed an issue with timers jumping after coming out of hibernation or system lock.
- Fixed invisible hands/gun bug on "FIVE" when you had a character override selected.
- Fixed numerous issues/crashes with the overlay, it should work perfectly now.
- Fixed the mule kick toggle overwriting the vanilla dvar value.

## r595 - Apr 20, 2026 - Hotfix
- Fixed players being able to set the Max FPS value to something above 250 or below 20.

## r591 - Apr 20, 2026
- Fixed a crash with the in-game menu that was only happening to a select few players.
- Started setting `sv_cheats` to 0 on every game init, this prevents a false positive `Mod loaded: *`

## r570 - Apr 10, 2026
- Improved astronaut name loading.
- Reverted change to tracker formatting.

## r565 - Apr 09, 2026
- Added a warning for test builds, so that players who are given them do not accidentally play on them.
- Introduced new lite version of the plugin temporarily until reported in-game menu issues are worked out, as the anticheat features are very important. This version removes all features at compile time, except for the anticheat features.
- Started only allowing one version of the plugin to load to prevent conflicting plugin hashes.
- Changed how plugin trackers get formatted.
- Re-added the box hits remaining estimate from the box error tracker.
- Added the ability to rename the astronaut to anything you want via a text file.
	- Text file is located at `%LocalAppData%/Plutonium/storage/t5/astronaut-names.txt`
	- Each line is a new name that the astronaut can have, if you only want one, just set a single line.
- Added disclaimer for plugin trackers.

## r536 - Mar 26, 2026
- Added an option to always show the ammo counter to Game UI.

## r534 - Mar 13, 2026
- Started locking the plugin to the latest version of Plutonium based on when it was compiled.

## r532 - Mar 08, 2026
- Fix the stam trap not being recognized on Ascension in the trap timers.

## r530 - Mar 04, 2026
- Fix trap timers toggle not actually toggling the timers.

## r526 - Feb 26, 2026
- Fixed FOV resetting on map restart (vanilla issue).
- Improvements to the in-game menu.
- Changed trap timers "Color" option to say "Active Color" for clarity.

## r518 - Feb 25, 2026 - Hotfix
- Fixed flashing at the end of every round.

## r516 - Feb 25, 2026 - Rewrite
- Completely rewrote the entire plugin, like completely deleted the source folder. Older versions were becoming increasingly difficult to work with.
- Version numbers will now reflect how many total changes the plugin has gone through.
- Reintroduced plugin watermark.
- Scrapped any error trackers in favor of Plutonium's, as they are more accurate.
- Completely removed the external menu window, introduced an entirely new in-game menu.
- Started taking extra care when adding features, everything is off by default now, except the following anticheat features:
	- Automatically sets `cg_flashScriptHashes 1` and `cg_drawIdentifier 1` as those are required for ALL runs.
	- Automatically executes `flashScriptHashes 1` at the end of a round every 5th hour since the game started, as that is necessary to detect memory writing.
- Added Game UI section, contains the following options:
	- Toggle for the pause menu blur.
	- Toggle for most of the HUD, mainly for screenshots.
	- Adjust the HUD safe area, very similar to Xbox 360.
	- FOV
	- FOV Scale
	- View Model FOV
	- Toggle for the labels on FPS and Plutonium trackers.
	- Options to move the debug info around.
	- All player colors on the scoreboard.
	- Color of the reload warning.
	- Color of the low ammo warning.
	- Color of the no ammo warning.
- Added Pack-a-Punch timer for Call of The Dead.
- Added trap timers for each individual trap.
- Added Demos section with the following:
	- Contains an introduction to demo recording in Zombies.
	- Toggle for automatic demo recording. It is highly recommended to enable this.
	- Button to open the folder that contains the demo files.
	- Controls to start and stop recording a demo manually.
	- Toggle for pausing the current demo you're watching.
	- Options for skipping ahead in the current demo you're watching.
- Added button to fix the 25 day black screen.
- Added button to fix various sound bugs by restarting the sound system.

## 1.5 - Oct 08, 2025
- Added No Border option.

## 1.4.1 - Oct 04, 2025 - Hotfix
- Fix edgecase with config loading.

## 1.4 - Oct 04, 2025
- Fixed crash report spamming when the game closes.
- Fixed george not getting muted.
- Fixed round timer with mods.
- Moved config file to reflect the plugin rename.
- Added toggle for menu blur drawing.
- Added fov and view model fov sliders.
- Added button to fix broken sound.
- Added button to fix the 25 day black screen.

## 1.3 - Sep 30, 2025
- Fixed a crucial issue with the plugin hash being non-determinalistic.

## 1.2 - Sep 14, 2025
- Fix the milliseconds option for the Round Timer, was using the Game Timer option instead.
- Fix "Reverse Labels" option being inverted.

## 1.1 - Aug 04, 2025
- Fix settings saving.
- Added options to adjust the safe area.

## 1.0 - Aug 1, 2025
- Converted to a Plutonium plugin, all future updates will only support Plutonium.
- Removed all anticheat features, as Plutonium will handle that now.
- Removed the in-game overlay, moved to an external window.
- Removed watermark.
- Always enable the Plutonium anticheat dvars: `cg_flashScriptHashes` & `cg_drawIdentifier`. 
- Settings will reset, due to changing the plugin's config file location.

## r1255 - Jul 13, 2025
- Changed hostname string to display the version of the mod.

## r1253 - Jul 07, 2025
- Added a combined checksum to `cg_drawIdentifier` of all the fastfiles that are loaded.
- Added the ability to toggle Mule Kick upon map restart.
- Added velocity tracker.
- Added the ability to individually mute character voicelines, zombie screams & excavator alarms.
- Made the round timer pause at the end of rounds.
- Adjusted round timer start delay.

## r1221 - Jun 15, 2025
- Removed the `loadzone` command to prevent cheating.
- Add milliseconds options to the timers.

## r1219 - Jun 14, 2025
- Reworked drops grabbed and black screen trackers.

## r1215 - June 13, 2025 - Hotfix
- Adjusted how ingame trackers are labeled.

## r1211 - June 13, 2025
- Fix the text shadow option for the Round Timer, was using the Game Timer option instead.
- Adjust the `sv_cheats` indicator position.

## 1207 - Jun 11, 2025
- Fix edgecase where the round timer would not start properly.
- Added drops grabbed tracker.
- Removed the need to type a `/` to use console commands.
- Made FOV no longer reset from certain actions, such as taking a zipline.

## r1177 - Jun 04, 2025
- Fix a potential issue with toggling the in-game overlay.
- Fix an issue with the in-game overlay where the game still took control of the mouse.
- Fix scaling of the in-game trackers.
- Added more options to the timers.
- Added special round tracker.
- Added claymores tracker.
- Adjusted the color of the identifier.
- Adjusted the in-game overlay's colors.
- Improved the round timer behavior.

## r1142 - May 31, 2025
- Fix GSpawn tracker being inaccurate.
- Fix possible memory leak with drawing custom text to the screen.

## r1135 - May 25, 2025 - Hotfix
- Fix typo in the round timer options.

## r1130 - May 25, 2025
- Added in-game overlay, can be used to change the settings of each new feature within the mod.
	- Press F9 to bring this up, it will automatically pause your game if pressed.
- Added menu toggle for `aim_automelee_enabled`.
- Added "Always Dempsey" toggle, on COTD/Five your character will be Sarah/JFK.
- Adjusted when the round timer started on Round 1.

## r1123 - May 24, 2025
- Fix vanilla knife lunge dvar getting reset.

## r1111 - May 23, 2025

- Added "T5-Mod" watermark on the top left and on bottom left of the scoreboard.
- Re-enabled the ingame console.
- Fix the aspect ratio on ultrawide monitors.
- You can now change your in-game name using the `name` dvar.

- Added dvars:
	- `cg_fixedBackspeed` dvar, setting it to `1` will constantly set it to fixed and `0` will restore it to vanilla.
	- `cg_drawIdentifier` dvar, displays a unique game ID, much like how [BOIII Community](https://gitlab.com/boiii-community/BOIII-Community) does:
	  - Map load Unix timestamp
		- Random Unique ID, re-generated every map-load/restart
		- Current Unix timestamp
	- `cg_drawTimer` - draws an automatic over-all timer.
	- `cg_drawRoundTimer` - draws an automatic round timer
	- `cg_drawBoxError` - displays your used variables and box hits left.
	- `cg_drawReset` - displays the current snapshot entities and an estimated reset time.
	- `cg_drawFrameTime` - displays the current frame time for the 25 day black screen.
	- `cg_drawGSpawn` - displays the current amount of entities towards the G_Spawn error.
- Fix `sv_cheats` dvar from being always on, this will display a `*` when enabled during the game.
- Removed dvar cheat protection from `cg_fov`, `cg_fov_scale` and `aim_automelee_enabled`.