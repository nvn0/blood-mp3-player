
Written in

<img align="leftr" alt="blood" width="150" src="https://raw.githubusercontent.com/anomalyco/blood/refs/heads/dev/docs/assets/blood.svg">

(some)

# Blood MP3 Player - interface prototype

A small native GUI prototype for a local MP3 player, using Blood's `ui` package.

## Status

This is an **interface prototype**, not a working audio player yet.

- The three tracks are placeholder rows to demonstrate the layout.
- Play/Pause changes the UI state only; it does not play audio.
- Previous/Next and track selection work on the placeholder rows.
- Add Folder currently displays a placeholder message. A native folder picker and directory scan still need to be connected.
- Progress and volume are visual placeholders.

The UI code follows the `ui.View`, `ui.run`, `draw` and `on` API shown in the Blood desktop UI tutorial. The public GitHub releases page currently shows 0.0.27 as the latest published release; I could not verify a published 0.0.28 release. Check your local compiler/package APIs before treating this as 0.0.28-compatible.

## Build

From this directory:

```sh
blood pkg add ui --allow-ffi --allow-callback blood_ui_live_relayout_cb
blood pkg lock
blood check
blood run
```

If the dependency is already declared in `package.blood`, you can start with:

```sh
blood pkg lock
blood check
blood run
```

On Linux, the Blood UI host needs its native development dependencies, Vulkan support and `wgpu-native`. See the official Blood UI setup documentation.

## Next implementation steps

1. Replace the sample rows with a list populated from the selected music directory.
2. Connect `Add Folder` to a native directory picker.
3. Filter directory entries by `.mp3`.
4. Connect Play/Pause, Previous/Next and seek to an audio backend (for example miniaudio through FFI).


---


## Linux GUI Build (Blood UI)

The Blood `ui` package requires native development dependencies and the `wgpu-native` v29 renderer to create desktop windows on Linux.

### System dependencies

Install the required development packages:

```bash
sudo apt update

sudo apt install \
    clang-19 \
    lld-19 \
    libwayland-dev \
    libxcb1-dev \
    libxcb-randr0-dev \
    libxkbcommon-dev \
    libfreetype-dev \
    libharfbuzz-dev \
    libfontconfig1-dev \
    libvulkan-dev
```

A working Vulkan driver is also required.

### wgpu-native v29

Download the Linux x86_64 release of [wgpu-native v29](https://github.com/gfx-rs/wgpu-native/releases).

Extract the archive and install the headers and shared library:

```bash
sudo mkdir -p /usr/local/include/webgpu
sudo mkdir -p /usr/local/lib

sudo cp include/webgpu/* /usr/local/include/webgpu/
sudo cp lib/libwgpu_native.so /usr/local/lib/

sudo ldconfig
```

The resulting installation should contain:

```text
/usr/local/
├── include/
│   └── webgpu/
│       ├── webgpu.h
│       └── wgpu.h
└── lib/
    └── libwgpu_native.so
```

`ldconfig` updates the system's shared library cache so the dynamic linker can locate `libwgpu_native.so`.

### Clang wrapper

Blood clears `CPATH` and `C_INCLUDE_PATH` when compiling native dependencies. On Linux, a custom Clang wrapper is required when using a non-standard `wgpu-native` installation prefix.

Create a file named `wgpu-clang`:

```bash
#!/bin/sh

exec clang-19 \
    -DUI_LINUX_HAS_WGPU=1 \
    "$@"
```

Make it executable:

```bash
chmod +x wgpu-clang
```

The `UI_LINUX_HAS_WGPU=1` definition enables the wgpu-native renderer and makes missing WebGPU headers a build error.

If using `/usr/local`, the standard compiler search paths locate the headers and library without additional `-I` or `-L` flags.

### Build

Set `BLOOD_CC` to the wrapper when compiling:

```bash
BLOOD_CC="$PWD/wgpu-clang" blood build mp3_player.main -o mp3-player
```

Run the application:

```bash
./mp3-player
```

Alternatively, export the variable to reuse it across builds:

```bash
export BLOOD_CC="$HOME/Desktop/blood/wgpu-clang"
```

### Renderer verification

To verify the renderer independently, clone the Blood repository and run the official UI smoke test:

```bash
BLOOD_CC="$PWD/wgpu-clang" blood build ui.smoke.main -o smoke

./smoke --headless-render out.png --frames 2
```

A successful test should produce `out.png` and report GPU submission statistics.




# Add miniaudio

```
mkdir -p vendor/miniaudio
```

```
curl -L   https://raw.githubusercontent.com/mackron/miniaudio/0.11.21/miniaudio.h   -o vendor/miniaudio/miniaudio.h
```



Used command for compile:
```
BLOOD_CC="$HOME/Desktop/blood/wgpu-clang" blood build mp3_player.main -o mp3-player
```



### Notes

- `wgpu-native` v29 is required by the Linux UI renderer.
- Clang 19 or newer is required.
- A working Vulkan driver is required.
- Wayland, XCB, xkbcommon, FreeType, HarfBuzz and Fontconfig development packages are required.
- Do not modify Blood's package cache (`~/.cache/blood/v1/pkgs/`). Package integrity is verified using BLAKE3 hashes.
- The `wgpu-clang` wrapper is only needed during compilation; it is not required to launch an already-built executable.



---

# Create Appimage

```
mkdir -p ~/Tools/appimage
cd ~/Tools/appimage
```

```
wget https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage
```

**Nota:** Mover MP3_Player_AppDir para fora da pasta do projeto

Depois de compilar na pasta do projeto executar:

```
cp mp3-player ~/Desktop/MP3_Player_AppDir/usr/bin/mp3-player
```

Executar fora da pasta do projeto:
```
~/Tools/appimage/linuxdeploy-x86_64.AppImage \
    --appdir MP3_Player_AppDir \
    --executable MP3_Player_AppDir/usr/bin/mp3-player \
    --library /usr/local/lib/libwgpu_native.so \
    --desktop-file MP3_Player_AppDir/mp3-player.desktop \
    --icon-file MP3_Player_AppDir/mp3-player.svg \
    --output appimage
```
