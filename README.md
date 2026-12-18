# Competitive-T5
A plugin for Plutonium T5 with the purpose of providing quality of life features and enforcement of competitive rules.

# Installing
1. Make sure you are using the [Competitive Plutonium Launcher](https://b2.wtf/tools/competitive-launcher), soon this will not work on the main version of Plutonium.
2. Download the `ct5.dll` file from the [Releases](https://github.com/EvelynYuki/Competitive-T5/releases/latest) page.
3. Navigate to the `%LocalAppData%/Plutonium-oldstable` folder, create a folder called `plugins` there.
4. Put `ct5.dll` in the newly created plugins folder.
5. To open the plugin's menu, press `F9` or type `ct5` in the in-game console and press Enter.
6. Optional: for the Graphics tab, also download `ct5-GemFX-Installer.zip` from the Releases page, extract it and run `Install-GemFX.bat`.

A full changelog can be found [here](CHANGELOG.md).

## Features

### Game Verification
- Automatically sets the `cg_flashScriptHashes` and `cg_drawIdentifier` dvars.
- Automatically shows the script hashes on screen at the end of certain rounds:
	- Every round speedrun: 28, 48, 68, 98.
	- Every round ending in 8 after round 100.
	- On Call of The Dead, it will display at the end of 78 and 88.
	- If the game ends due to a game over.
- The plugin will automatically make sure you're on the latest version of Plutonium at the time of release.
- While in a campaign mission:
	- Fixed Backspeed is force disabled.
	- FPS, Velocity & FOV values will be drawn to the screen.

### General
- Toggle for setting fixed backspeed.
- Toggle for knife lunge, can also be achieved by connecting a controller (vanilla feature).
- Mule Kick perk toggle, will be turned on in Co-Op by the Plutonium client.
- Toggle for native No Border option in Plutonium.
- Button to fix the 25 day black screen.
- Button to fix various sound bugs by restarting the sound system.

#### Mouse
- Toggle for raw mouse input.
- Toggle for the polling rate fix in Plutonium.

#### Controller
- Toggle for native aim assist, when disabled this will restore the dual input functionality.
- Toggle for native rumble/vibration.

#### Characters
- Ability to mute character voicelines.
- Can also select which character you want to play with.

#### FPS
- Toggle for the native FPS counter.
- Ability to adjust your Max FPS, hard capped at 20-250.

#### Sound
- Toggle for all Zombie screams.
- Toggle for Excavator alarms on Moon.

### Trackers
- Ability to toggle all of Plutonium's native trackers.
- Remaining box hits (will not be accurate on pre-patch).
- Toggle for end of round SPH display.
- Toggle for a zombie count at the start of each round. Rounds with a full horde (24) or more show hordes instead.

### Demos
- Contains an introduction to demo recording in Zombies.

#### Recording
- Toggle for automatic demo recording. It is highly recommended to enable this.
- Button to open the folder that contains the demo files.
- Controls to start and stop recording a demo manually.

#### Watching
- Toggle for pausing the current demo you're watching.
- Options for skipping ahead in the current demo you're watching.

### Game UI
- Toggle for the pause menu blur.
- Toggle for most of the HUD, mainly for screenshots.
- Adjust the HUD safe area, very similar to Xbox 360.

#### FOV
- Base FOV
- Base FOV Scale
- View Model FOV

#### Debug Info
- Toggle for the labels on FPS and Plutonium trackers.
- Options to move the debug info around.

#### Misc Colors
The following colors can be changed in the **Game UI** section:
- All player colors on the scoreboard.
- Color of the reload warning.
- Color of the low ammo warning.
- Color of the no ammo warning.

### Graphics
Live editing for a GemFX install, no separate configurator needed. GemFX itself has to be in the game folder, ct5 only edits its settings. The **ct5-GemFX-Installer** download on the releases page installs it for you (run `Install-GemFX.bat`) and `Uninstall-GemFX.bat` removes it again.
- Toggle for GemFX effects, to compare with and without.
- Base shader and anti-aliasing options.
- Separate switches to turn all GemFX shaders or all SweetFX effects off and on, independently of each other. Your individual choices are remembered when you switch back on.
- Sliders and switches for the look, GemFX shaders, SweetFX and dirt lens. Right-click a slider to reset it.
- Hover over any effect or option for what it does and a rough FPS impact: Low, Medium, High or Extreme.
- Save and load presets.
- Button to reset every GemFX setting. **Reset Tab Settings** does not touch GemFX.
- Options for how and when changes are applied.
- Toggle to hide the pause screen's dimming while the Graphics tab is open, so you can see your changes. It comes back on other tabs and when the menu closes.
- Switch to unpause the game while the Graphics tab is open, so you can watch lighting and effects move while you edit. Solo games only. The game pauses again if you leave the tab.
- Switch for GemFX's H hotkey that toggles Blur in game. Off means Blur is only controlled from the menu.
- Button to move GemFX's own toggle key from F9 to F24, so it does not open this menu. Restart the game afterwards.
- Toggle to turn GemFX off completely without uninstalling it. Restart the game afterwards.

### Timers
All timers in the plugin are highly customizable, and are inside of the game as well.

- Game Timer (Level Time or Player Control).
- Round Timer, will pause at the end of rounds.
- Pack a Punch timer (COTD only, displays how long the machine has left on the map for).
- Trap Timers that displays all traps that have been hit.

For off-host Game, Round, and Trap timers, install this version on the host and each player who wants timers. Enable the desired timers locally. The host can keep their HUD hidden. Clients update between host snapshots, so displayed times can lag by network latency. The synchronized display expires after three seconds without an update.

### Cheat Sheet
- Allows you to track your round times, special rounds, round SPH, etc.
- Contains information on reset, box error, insta rounds, etc.
- Also has map specific information, such as nuke times or the amount of shots it will take to kill using the Scavenger on COTD.

### Astronaut Name
You can change the astronaut's name on Moon to any list of names that you want:

1. Start the game with the plugin.
2. Navigate to `%LocalAppData%/Plutonium-oldstable/storage/t5` and you will see a file called `astronaut-names.txt`, open it.
3. By default, the file is blank. The plugin reads this file line by line, meaning each line is a new name that the astronaut can have, there is a cap of 30 characters per name.
	- If you wish to just have one name, put it on the first line of the file and remove the other ones.
4. Once you are done, save the file and load up Moon, you will see one of your names the next time the astronaut spawns.
5. Additionally, if you want to change it mid-game, edit your names file and save it, then open the console and type `reloadAstroNames` and press Enter. The next time that the astronaut spawns, it will use the updated list.

An example list of names:
```
Name 1
Name 2
Name 3
```

### First Box
In **F9 → First Box**, enable **Auto Fast Restart** and choose one starting location from each map's dropdown. Choose **Any** to accept every start on that map. The toggle is off by default and applies to solo games and co-op games you host.

In co-op, the host's location choices and restart limit apply to everyone. The plugin checks the opening box during the intro and queues at most one `fast_restart` per co-op start.
