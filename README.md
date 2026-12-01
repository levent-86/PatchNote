# PatchNote

**An open-source, lightweight note-taking plugin for DAW tracks.**

PatchNote gives every plugin instance its own resizable text editor inside your DAW. Keep lyrics, chord progressions, song structures, production notes, and reminders right beside the track you're working on.

![PatchNote Screenshot](./media/Screenshot.png)

### Features

- **Two plugin variants:** PatchNote Instrument and PatchNote FX.
- **Resizable editor:** Adjust the editor to fit your workspace.
- **Monospaced text:** Keep lyrics, chords, syllables, and annotations neatly aligned.
- **Two Catppuccin themes:** Macchiato (dark) and Latte (light).
- **Project persistence:** Your notes are stored in the plugin state and saved with your DAW project.
- **Two plugin formats:** CLAP and VST3.
- **Open source:** Licensed under the MIT License.

### Plugin variants

**PatchNote Instrument**

Add PatchNote to an instrument track when you want a dedicated place for notes. It intentionally produces silence and does not generate audio.

**PatchNote FX**

Add PatchNote FX directly to an audio track, such as a vocal or drum track. It works as a pass-through audio effect: the incoming audio remains unchanged while you can write notes specific to that track.

Both variants share the same editor, themes, and note-taking functionality.

### Supported platforms

Prebuilt releases are available for:

- Linux x86_64
- Windows x86_64

Both CLAP and VST3 formats are provided. Each package includes both PatchNote Instrument and PatchNote FX.

### Download

Get the latest version from the [PatchNote Releases page](https://github.com/levent-86/PatchNote/releases).

Download the ZIP package matching your operating system and preferred plugin format:

- `CLAP` — for DAWs that support the CLAP plugin format.
- `VST3` — for DAWs that support the VST3 plugin format.

Each package contains both plugin variants and the required license and third-party notice files.

### Installation

**Linux**

Copy the CLAP plugins into `~/.clap/` or the VST3 bundles into `~/.vst3/`.

For example, when installing from a local build:

```bash
mkdir -p "$HOME/.clap" "$HOME/.vst3"

cp build/PatchNote.clap "$HOME/.clap/"
cp build/PatchNoteFX.clap "$HOME/.clap/"

cp -a build/vst3/PatchNoteVST3.vst3 "$HOME/.vst3/"
cp -a build/vst3/PatchNoteFXVST3.vst3 "$HOME/.vst3/"
```

**Windows**

Extract the downloaded ZIP package and copy the plugin files or bundles into the corresponding CLAP or VST3 plugin directory scanned by your DAW. Keep the `.vst3` bundle folders intact.

After installation, restart your DAW or run a plugin rescan.

### Using PatchNote

1. Add **PatchNote** to an instrument track, or **PatchNote FX** to an audio track.
2. Open the plugin editor and write your notes.
3. Resize the editor to suit your workflow.
4. Save your DAW project to keep your notes.

Each plugin instance has its own text, so you can keep separate notes for different tracks.

> **Important:** PatchNote Instrument is registered as an instrument so it can be added to an instrument track and display its editor. It intentionally produces silence and does not generate audio. PatchNote FX is registered as an audio effect and passes incoming audio through unchanged.

---

## For developers

### Requirements

- CMake 3.21 or newer.
- A C++17 compiler (GCC on Linux or Visual Studio C++ Build Tools on Windows).
- Git.
- The Sonore SDK source checkout.
- X11 development files for the native Linux editor.

### Install dependencies on Debian 13

```bash
sudo apt update

sudo apt install --no-install-recommends -y \
    build-essential \
    cmake \
    git \
    gdb \
    libx11-dev
```

`gdb` is useful for debugging crashes but is not required for an ordinary Release build. `build-essential` provides the compiler and build tools.

### Visual Studio Code (optional)

You can use any editor. For the setup used during development, install Visual Studio Code and these extensions:

- **C/C++** by Microsoft (`ms-vscode.cpptools`)
- **CMake Tools** by Microsoft (`ms-vscode.cmake-tools`)

### Get the source code

Choose a workspace directory and clone the Sonore SDK:

```bash
mkdir -p "$HOME/Work/Projects/vst"
cd "$HOME/Work/Projects/vst"

git clone --depth 1 \
    https://github.com/SonorieAI/sonore-sdk.git
```

Clone PatchNote as a separate repository next to the SDK:

```bash
git clone https://github.com/levent-86/PatchNote.git
```

The resulting layout should look like this:

```text
~/Work/Projects/vst/
├── sonore-sdk/
│   └── sdk/
└── PatchNote/
    ├── CMakeLists.txt
    ├── LICENSE
    ├── README.md
    ├── media/
    │   └── Screenshot.png
    └── src/
        ├── shared/
        │   ├── note_document.h
        │   └── patchnote_plugin_impl.h
        ├── instrument/
        │   └── plugin.cpp
        └── fx/
            └── plugin.cpp
```

The Sonore SDK is kept outside the PatchNote repository. It is used as a build dependency and is not copied into this project.

The shared directory contains the common note document, editor, theme, and state-handling implementation. The instrument and FX entry points select the appropriate plugin type and audio-processing behavior.

### Configure and build on Linux

Run these commands from the PatchNote project root:

```bash
cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DSONORE_GUI=OFF \
    -DSONORE_SDK_SOURCE="$HOME/Work/Projects/vst/sonore-sdk/sdk" \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build build \
    --target PatchNote PatchNoteVST3 PatchNoteFX PatchNoteFXVST3 \
    --parallel
```

`SONORE_SDK_SOURCE` must point to the `sdk/` directory inside your Sonore SDK checkout. Change the path if you cloned the SDK somewhere else.

`SONORE_GUI=OFF` disables the SDK's WebView GUI path. PatchNote uses its own native editor.

For a Debug build, replace:

```bash
-DCMAKE_BUILD_TYPE=Release
```

with:

```bash
-DCMAKE_BUILD_TYPE=Debug
```

### Configure and build on Windows

Run these commands from the PatchNote project root in PowerShell:

```powershell
cmake -S . -B build `
    -DSONORE_GUI=OFF `
    "-DSONORE_SDK_SOURCE=$env:USERPROFILE\Work\Projects\vst\sonore-sdk\sdk" `
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build build `
    --config Release `
    --target PatchNote PatchNoteVST3 PatchNoteFX PatchNoteFXVST3 `
    --parallel
```

Adjust the SDK path if your checkout is in a different location.

### Install locally built plugins on Linux

After a successful build, the CLAP plugins and VST3 bundles are produced at:

```text
build/PatchNote.clap
build/PatchNoteFX.clap
build/vst3/PatchNoteVST3.vst3/
build/vst3/PatchNoteFXVST3.vst3/
```

Install them into the per-user plugin directories:

```bash
mkdir -p "$HOME/.clap" "$HOME/.vst3"

cp build/PatchNote.clap "$HOME/.clap/"
cp build/PatchNoteFX.clap "$HOME/.clap/"

cp -a build/vst3/PatchNoteVST3.vst3 "$HOME/.vst3/"
cp -a build/vst3/PatchNoteFXVST3.vst3 "$HOME/.vst3/"
```

No `sudo` is required for a per-user installation.

If the output paths differ with your CMake generator, locate the built plugins with:

```bash
find build -maxdepth 4 \( -name '*.clap' -o -name '*.vst3' \) -print
```

### Project structure

```text
PatchNote/
├── CMakeLists.txt                  # Build configuration
├── LICENSE                         # MIT License for PatchNote's own code
├── README.md                       # Project documentation
├── media/
│   └── Screenshot.png              # Plugin screenshot
└── src/
    ├── shared/
    │   ├── note_document.h         # Small text-document model
    │   └── patchnote_plugin_impl.h # Shared editor, themes, and state handling
    ├── instrument/
    │   └── plugin.cpp              # Instrument plugin entry point
    └── fx/
        └── plugin.cpp              # Audio effect plugin entry point
```

### License

PatchNote is open-source software. Its original source code is licensed under the **MIT License**. See [LICENSE](LICENSE) for the full text.

PatchNote uses the Sonore SDK as a separate build dependency. The Sonore SDK is licensed under **Apache License 2.0**; its license and applicable third-party notices remain separate from PatchNote's MIT license. See the [Sonore SDK repository](https://github.com/SonorieAI/sonore-sdk) for its license and notices.

Pull requests are currently not accepted. You are welcome to fork the project and adapt it to your needs.
