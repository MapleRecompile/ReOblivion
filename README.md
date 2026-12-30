# ReOblivion

A static recompilation of *The Elder Scrolls IV: Oblivion* to WebAssembly (WASM). It runs in your browser using WebGPU.

You need your own copy of the **English classic PC version 1.0.228**. The player is experimental. It skips Bink videos, and full playthroughs are unverified.

## How to Run

1. Install [Node.js](https://nodejs.org/) 24 or newer and use Chrome or Edge with WebGPU enabled.
2. Download [ReOblivion-wasm.zip](https://github.com/MapleRecompile/ReOblivion/releases/latest/download/ReOblivion-wasm.zip) and extract the entire archive.
3. Copy the original `Data/` folder and `Oblivion_default.ini` from your game installation into the extracted `oblivion/` folder.

   ```text
   start.bat
   start.sh
   oblivion/
   ├── Data/
   └── Oblivion_default.ini
   ```

4. On **Windows**, double-click `start.bat`. On **macOS or Linux**, run `sh start.sh` in the extracted folder.
5. Wait for file verification to finish. Keep the terminal open and visit the address it prints, usually [http://127.0.0.1:8937/](http://127.0.0.1:8937/).

Click the game window to enable sound and capture the mouse. Press **Esc** to release it.

Press **F5** to quicksave. Saves stay in your browser. Use **Saves** to export a backup before clearing site data or switching browsers. See the [player guide](docs/player.md) for more options.

## How to Build

The repository includes the [recompiled C++ sources](generated/release/). You can build the player without game files on Linux or macOS with Python 3.14 and Emscripten 7.0.5.

```sh
git clone https://github.com/MapleRecompile/ReOblivion.git
cd ReOblivion
source /path/to/emsdk/emsdk_env.sh
./build.sh wasm
python3 tools/package_web.py
```

The build produces `build/ReOblivion-wasm.zip`. See the [build instructions](docs/ci-release.md) and [development notes](docs/development.md) for details.

## License

ReOblivion's own code is licensed under the [GNU Affero General Public License, version 3 only](LICENSE) (`AGPL-3.0-only`). [Third-party components](licenses/) retain their respective licenses. The project license does not cover the original game code, assets or trademarks.
