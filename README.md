# ShelbyPapyrusAE

An SKSE64 Papyrus extender plugin for **The Elder Scrolls V: Skyrim Special Edition / Anniversary Edition**, built with [CommonLibSSE-NG](https://github.com) (by alandtse).

## Requirements
* **Skyrim Special Edition / Anniversary Edition**
* **SKSE64**
* **Address Library for SKSE Plugins**

## Building from Source
1. Clone this repository with submodules (`git clone --recursive`).
2. Configure and build using **CMake** (Visual Studio 2022 / MSVC or CLion).
3. Copy the compiled `.dll` into `Data\SKSE\Plugins\` and the Papyrus `.psc` / `.pex` files into `Data\Source\Scripts\` and `Data\Scripts\`.
4. Reference the `.psc` headers in your Papyrus compiler import path (`-i`) to build your own Papyrus scripts against this library.

## License

This project is built using **CommonLibSSE-NG** (by alandtse) and is licensed under **GPL-3.0-or-later**. See `COPYING.txt` and `NOTICE.txt` for full details.
