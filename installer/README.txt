ct5 - GemFX installer
=====================

What this is
------------
GemFX adds graphics effects to Black Ops 1. The Graphics tab in the ct5 menu (F9)
edits it live, but GemFX itself has to be in your game folder first. This installer
puts it there.

Install
-------
1. Extract this whole zip somewhere (not inside the game folder).
2. Double-click Install-GemFX.bat and follow the questions.
3. Start Black Ops 1 Zombies through Plutonium, press F9 and open Graphics.

What it changes
---------------
- If ct5.dll is in this download, it is copied to %LocalAppData%\Plutonium-oldstable\plugins
  (an older ct5.dll is kept once as ct5.dll.old). Otherwise put ct5.dll there yourself.
- Copies d3d9.dll, GEMFX_Readme.txt and the GEMFX folder into your game folder.
- Updating: if GemFX is already installed, its files are replaced with the new ones, but
  your presets are NOT overwritten. Presets that already exist, including "current"
  (your active settings) and any you made, stay as they are. Only presets that are not there
  yet are added. A copy of your presets is also saved to GEMFX_Presets_saved.
- Fresh install: GemFX starts with every effect off and an empty "current" preset, so
  nothing changes in your game until you choose something in the Graphics tab. If a
  "current" preset already exists, it is left exactly as it is.
- The Bahngos preset is included in the preset list. Pick it in the Graphics tab and load it
  to get that look. GemFX's own default preset is in the list too.
- If the game folder has a d3d9.dll that is not GemFX's (and no GEMFX folder), it is renamed
  to d3d9.dll.old first. Nothing is deleted.
- No game files are edited.
- On a fresh install GemFX's own toggle key is F24 so it does not clash with F9. If your
  existing settings still use F9, the Graphics tab has a button to move it.

Remove
------
Run Uninstall-GemFX.bat. It saves your presets to GEMFX_Presets_saved, removes GemFX and
puts d3d9.dll.old back if there is one. It does not remove ct5.dll.
You can also turn GemFX off without removing it: untick "GemFX installed" at the
bottom of the Graphics tab and restart the game.

For the people making the download
----------------------------------
This folder in the repository holds only the scripts. For the download page, put
the GemFX files in a folder called GemFX next to the scripts:

  GemFX\d3d9.dll
  GemFX\GEMFX_Readme.txt
  GemFX\GEMFX\...

and put ct5.dll next to the scripts (optional), then zip the folder as ct5-GemFX-Installer.zip.
