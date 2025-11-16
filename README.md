# NeoTF 1.1 rev 6

A server-side mod for Team Fortress Classic (Half-Life).

## What is NeoTF?

NeoTF enhances Team Fortress Classic with new features including:
- **Glyphs**: Iconic communication system
- **Scout radar**: Detect nearby enemies and objects
- **Chat spying**: Spies can overhear enemy team chat
- **Flash grenades**: Sniper flashbang grenades
- **Sentry gun cameras**: View through friendly sentry guns
- **And much more**: Laser rockets, airstrikes, multiguns, and more

See `ntf_help.txt` for complete feature documentation.

## Building the DLL

This repository contains the source code for the NeoTF DLL.

### Quick Start

**Want to start building right away?** See **[QUICKSTART.md](QUICKSTART.md)**

### Full Documentation

**Need detailed instructions?** See **[BUILD.md](BUILD.md)**

### Summary

- **Windows**: Use MinGW-w64 or Borland C++ 5.5
- **Linux**: Use GCC with 32-bit support
- **IDE**: Visual Studio Code Community Insider Edition (configured)

Build with VS Code:
1. Open project in VS Code Insiders
2. Press `Ctrl+Shift+B`
3. Select your platform's build task
4. Find output in `dlls/` directory

## Repository Structure

```
neotf_11_rev6_src/
├── BUILD.md              # Detailed build instructions
├── QUICKSTART.md         # Quick start guide
├── ntf_help.txt          # NeoTF features and usage
├── dlls/                 # Source code and makefiles
│   ├── *.cpp, *.h       # C++ source files
│   ├── Makefile.mingw   # MinGW makefile (Windows)
│   ├── makefile         # Borland makefile (Windows)
│   └── makefile_linux   # GCC makefile (Linux)
├── engine/               # Half-Life engine headers
├── common/               # Common headers
├── pm_shared/            # Player movement headers
└── .vscode/              # VS Code configuration
    ├── tasks.json       # Build tasks
    ├── c_cpp_properties.json  # IntelliSense
    └── launch.json      # Debug configuration
```

## Output Files

- **Windows**: `dlls/ntf.dll` → Copy to `tfc/dlls/ntf.dll`
- **Linux**: `dlls/NeoTF_i486.so` → Copy to `tfc/dlls/NeoTF_i486.so`

## Documentation

- **[BUILD.md](BUILD.md)** - Comprehensive build guide
  - Prerequisites and installation
  - Windows and Linux build instructions
  - VS Code setup and usage
  - Troubleshooting

- **[QUICKSTART.md](QUICKSTART.md)** - 5-minute quick start
  - Minimal setup steps
  - Common tasks
  - Quick troubleshooting

- **[ntf_help.txt](ntf_help.txt)** - NeoTF features and configuration
  - Feature descriptions
  - Server installation
  - Configuration options

## Requirements

### Windows
- MinGW-w64 (recommended) or Borland C++ 5.5
- Visual Studio Code Community Insider Edition
- C/C++ extension for VS Code

### Linux
- GCC with 32-bit support (gcc-multilib)
- Visual Studio Code Community Insider Edition
- C/C++ extension for VS Code

## Credits

Created by BillDoor. Custom models by Seppukko.

Parts of the code are taken from botman's HPB Bot source.

## License

This code contains portions from Valve's Half-Life SDK. See source file headers for license details.

## Contact

- Email: neotfmod@hotmail.com
- Website: http://www.geocities.com/neotfmod (historical)

---

**Ready to build?** → [QUICKSTART.md](QUICKSTART.md)

**Need help?** → [BUILD.md](BUILD.md) (see Troubleshooting section)
