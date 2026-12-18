# Competitive-T5
A plugin for Plutonium T5 with the purpose of providing quality of life features and enforcement of competitive rules.

# Installing
1. Make sure you are using the [Competitive Plutonium Launcher](https://b2.wtf/tools/competitive-launcher), soon this will not work on the main version of Plutonium.
2. Download the `ct5.dll` file from the [Releases](https://github.com/EvelynYuki/Competitive-T5/releases/latest) page.
3. Navigate to the `%LocalAppData%/Plutonium-oldstable` folder, create a folder called `plugins` there.
4. Put `ct5.dll` in the newly created plugins folder.
5. To open the plugin's menu, press `F9` or type `ct5` in the in-game console and press Enter.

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

### Graphics (GemFX)
In **F9 → Graphics**, edit a GemFX install live from inside the game. This tab does not inject or render anything itself: it reads and writes GemFX's own `GEMFX\Presets\current\GEMFX_settings.cfg` and asks GemFX to reload it. GemFX must already be installed next to `BlackOps.exe` (`d3d9.dll` and the `GEMFX` folder), and the tab tells you if it can't find it.
- Toggle GemFX effects on and off.
- Choose the base look (None, Realistic, TrueColor) and anti-aliasing.
- Sections for the look, GEM shaders, SweetFX and dirt lens, each with an enable toggle and sliders. Right-click a slider to reset it to its default.
- Save and load presets. Your own hotkey lines are kept when a preset is loaded.
- Changes are applied after a short delay (adjustable) so dragging a slider doesn't rewrite the file on every frame.
- The game is paused while the menu is open, so the live preview is behind the menu window; changes still render.
- GemFX's default toggle key is F9, which is also the key for this menu. If that's your GemFX key, the tab shows a button to move it to F24 (restart the game afterwards).
- All options are saved as `pl_gem*` dvars. Use `set pl_gemFolder "C:\path\to\game"` if GemFX is not next to the game exe.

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
