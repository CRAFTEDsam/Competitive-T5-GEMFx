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
3. Make sure ct5.dll is in your Plutonium plugins folder.
4. Start Black Ops 1 Zombies through Plutonium, press F9 and open Graphics.

What it changes
---------------
- Copies d3d9.dll, GEMFX_Readme.txt and the GEMFX folder into your game folder.
- If you already had a d3d9.dll or GEMFX folder, they are renamed to d3d9.dll.old
  and GEMFX_old first. Nothing is deleted.
- No game files are edited.
- GemFX's own toggle key is set to F24 (a key no keyboard has) so it does not
  clash with F9. Turn effects on and off with the checkbox in the Graphics tab.

Remove
------
Run Uninstall-GemFX.bat. It also puts the .old files back.
You can also turn GemFX off without removing it: untick "GemFX installed" at the
bottom of the Graphics tab and restart the game.

For the people making the download
----------------------------------
This folder in the repository holds only the scripts. For the download page, put
the GemFX files in a folder called GemFX next to the scripts:

  GemFX\d3d9.dll
  GemFX\GEMFX_Readme.txt
  GemFX\GEMFX\...

then zip the folder as ct5-GemFX-Installer.zip.
