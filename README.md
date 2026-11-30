# PatchNote

**A lightweight, resizable note-taking plugin for DAW tracks.**

PatchNote gives each plugin instance a simple text editor inside the DAW. Use it for lyrics, chord notes, song structure, production reminders, or anything else you want to keep beside a track.

## Features

- Resizable editor window.
- Monospaced text area, useful for aligning syllables, spaces, and note annotations.
- Catppuccin **Macchiato** (dark) and **Latte** (light) themes.
- Text is stored in the plugin's state and saved as part of the DAW project.
- CLAP and VST3 builds on Linux.
- Built with C++17 and the [Sonore SDK](https://github.com/SonorieAI/sonore-sdk).

> **Important:** PatchNote is registered as an instrument so it can be added to an instrument track and display its own editor. It is a note-taking utility, not a synthesizer: it intentionally produces silence and does not generate audio.

## Tested environment

- Debian 13
- GCC / G++
- CMake
- CLAP and VST3 hosts on Linux

Other Linux distributions may work, but their package names and plugin installation paths can differ.

## Requirements

- CMake 3.21 or newer.
- A C++17 compiler (GCC on Linux).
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

`gdb` is useful for debugging crashes, but is not needed for an ordinary Release build. `build-essential` provides the compiler and build tools.

### Visual Studio Code (optional)

You can use any editor. For the setup used during development, install Visual Studio Code and these extensions:

- **C/C++** by Microsoft (`ms-vscode.cpptools`)
- **CMake Tools** by Microsoft (`ms-vscode.cmake-tools`)

## Get the source code

Choose a workspace directory and clone the Sonore SDK:

```bash
mkdir -p "$HOME/Work/Projects/vst"
cd "$HOME/Work/Projects/vst"

git clone --depth 1 \
    https://github.com/SonorieAI/sonore-sdk.git
```

Clone PatchNote as a separate repository next to the SDK. Replace `<GITHUB_USERNAME>` with the account or organization that hosts this repository:

```bash
git clone https://github.com/<GITHUB_USERNAME>/PatchNote.git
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
    └── src/
        ├── note_document.h
        └── plugin.cpp
```

The Sonore SDK is kept outside the PatchNote repository. It is used as a build dependency and is not copied into this project.

## Open the project

Open the PatchNote project root in Visual Studio Code:

```bash
cd "$HOME/Work/Projects/vst/PatchNote"
code .
```

Alternatively, use **File → Open Folder** in Visual Studio Code and select the `PatchNote` directory. Open the folder containing `CMakeLists.txt`, not just the `src` directory.

## Configure and build

Run these commands from the PatchNote project root:

```bash
cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DSONORE_GUI=OFF \
    -DSONORE_SDK_SOURCE="$HOME/Work/Projects/vst/sonore-sdk/sdk" \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build build --parallel
```

`SONORE_SDK_SOURCE` must point to the `sdk/` directory inside your Sonore SDK checkout. Change the path if you cloned the SDK somewhere else.

`SONORE_GUI=OFF` disables the SDK's WebView GUI path; PatchNote uses its own native editor.

For a Debug build, replace:

```bash
-DCMAKE_BUILD_TYPE=Release
```

with:

```bash
-DCMAKE_BUILD_TYPE=Debug
```

## Install the plugins

After a successful build, the CLAP plugin and VST3 bundle are produced at:

```text
build/PatchNote.clap
build/vst3/PatchNoteVST3.vst3/
```

Install them into the per-user plugin directories on Linux:

```bash
mkdir -p "$HOME/.clap" "$HOME/.vst3"

cp build/PatchNote.clap "$HOME/.clap/"
cp -a build/vst3/PatchNoteVST3.vst3 "$HOME/.vst3/"
```

No `sudo` is required for a per-user installation. Restart your DAW or run its plugin rescan so it can discover the updated plugin.

If the output paths differ with your CMake generator, locate the built bundles with:

```bash
find build -maxdepth 4 \( -name '*.clap' -o -name '*.vst3' \) -print
```

**Note**: Pull requests are currently not accepted. You are welcome to fork the project and adapt it to your needs.

## Saving notes

PatchNote stores the text in the plugin's state. When you save the DAW project, the host saves that state with the project. When you reopen the project, the text is restored for that PatchNote instance.

Remember to save the DAW project after editing your notes. Each PatchNote instance has its own text, so different tracks or instances can hold different notes.

## Project structure

```text
PatchNote/
├── CMakeLists.txt       # Build configuration for the app, CLAP, and VST3 targets
├── LICENSE              # MIT License for PatchNote's own code
├── README.md            # Project documentation
└── src/
    ├── note_document.h  # Small text-document model
    └── plugin.cpp       # Sonore plugin, editor, themes, and state handling
```

## License

PatchNote's original source code is licensed under the **MIT License**. See [LICENSE](LICENSE) for the full text.

PatchNote uses the Sonore SDK as a separate build dependency. The Sonore SDK is licensed under **Apache License 2.0**; its license and any applicable third-party notices remain separate from PatchNote's MIT license. See the [Sonore SDK repository](https://github.com/SonorieAI/sonore-sdk) for its license and notices.
