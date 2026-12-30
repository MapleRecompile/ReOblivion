# ReOblivion · English classic 1.0.228

An experimental WebGPU player for the original PC game. Full playthroughs are unverified. Bink video is skipped. Other patches, languages and the remaster are unsupported.

1. Install Node.js 24 or newer and a WebGPU-capable Chrome or Edge. Extract the entire ZIP.
2. Copy your original **Data/** folder and **Oblivion_default.ini** into **oblivion/** next to the launchers. Alternatively set REOBLIVION_GAME_DIR to the existing installation folder containing both. No EXE, DLL, disk image or game download is needed. Use unmodified base files. Add mods separately in Mod Manager.
3. Run **start.bat** on Windows or **sh start.sh** on macOS/Linux. The launcher verifies the files (about 4.66 GB). Keep the terminal open and visit the printed address, normally http://127.0.0.1:8937/. Press Ctrl+C to stop.
4. Click the canvas for audio and mouse capture. Press Esc to release the mouse. F5 quicksaves. Use Saves to load, import or export saves.

Saves live in this browser profile and origin. Export backups before clearing site data, changing browser or setting REOBLIVION_PORT to another port. Avoid running two tabs on the same save.

[Source, build instructions and issue tracker](https://github.com/MapleRecompile/ReOblivion)

ReOblivion's own code is licensed under [AGPL-3.0-only](LICENSE). See [third-party notices](licenses/README.md) for dependencies and game content.
