# NeoTF Quick Start Guide for VS Code

## Quick Setup (5 minutes)

### For Windows Users

1. **Install MinGW-w64**
   ```
   Download MSYS2 from: https://www.msys2.org/
   Install and run: pacman -S mingw-w64-i686-toolchain
   Add to PATH: C:\msys64\mingw32\bin
   ```

2. **Install VS Code Insiders**
   ```
   Download from: https://code.visualstudio.com/insiders/
   ```

3. **Open Project**
   ```
   code-insiders /path/to/neotf_11_rev6_src
   ```

4. **Install Recommended Extensions**
   - VS Code will prompt you to install recommended extensions
   - Click "Install All" or manually install "C/C++" extension

5. **Build**
   - Press `Ctrl+Shift+B`
   - Select "Build NeoTF DLL (Windows - MinGW)"
   - Find output: `dlls/ntf.dll`

### For Linux Users

1. **Install Build Tools**
   ```bash
   sudo apt-get update
   sudo apt-get install build-essential gcc-multilib g++-multilib
   ```

2. **Install VS Code Insiders**
   ```bash
   sudo snap install code-insiders --classic
   ```

3. **Open Project**
   ```bash
   cd /path/to/neotf_11_rev6_src
   code-insiders .
   ```

4. **Install Recommended Extensions**
   - VS Code will prompt you to install recommended extensions
   - Click "Install All" or manually install "C/C++" extension

5. **Build**
   - Press `Ctrl+Shift+B`
   - Select "Build NeoTF DLL (Linux)"
   - Find output: `dlls/NeoTF_i486.so`

## Common Tasks

### Build the DLL
- **Keyboard**: `Ctrl+Shift+B`
- **Menu**: Terminal → Run Build Task
- **Command Palette**: `Ctrl+Shift+P` → type "build"

### Clean Build Artifacts
- **Command Palette**: `Ctrl+Shift+P` → type "Run Task"
- Select "Clean Build" for your platform

### View Build Output
- Build output appears in the Terminal panel (bottom of VS Code)
- Any errors will be highlighted and clickable

### Navigate Code
- `Ctrl+P`: Quick file open
- `F12`: Go to definition
- `Shift+F12`: Find all references
- `Ctrl+T`: Go to symbol in workspace

## Troubleshooting Quick Fixes

### "Command not found: mingw32-make"
```bash
# On Windows, try:
make -f Makefile.mingw

# Or add to PATH and restart VS Code
```

### IntelliSense not working
```
Ctrl+Shift+P → "C/C++: Edit Configurations (JSON)"
Verify compiler path is correct
```

### Build fails on Linux with "-m486" error
```bash
# Edit dlls/makefile_linux
# Change: -m486
# To: -m32
```

## Project Files

```
neotf_11_rev6_src/
├── BUILD.md              ← Full build documentation
├── QUICKSTART.md         ← This file
├── dlls/
│   ├── Makefile.mingw   ← MinGW makefile (Windows)
│   ├── makefile         ← Borland makefile (Windows)
│   ├── makefile_linux   ← GCC makefile (Linux)
│   └── *.cpp, *.h       ← Source files
└── .vscode/
    ├── tasks.json            ← Build tasks
    ├── c_cpp_properties.json ← IntelliSense config
    ├── launch.json           ← Debug config
    └── settings.json         ← Workspace settings
```

## Next Steps

1. **Read Full Documentation**: See `BUILD.md` for detailed information
2. **Copy DLL to Half-Life**: Copy built DLL to your TFC mod directory
3. **Configure NeoTF**: See `ntf_help.txt` for server configuration

## Need Help?

- **Build issues**: Check `BUILD.md` → Troubleshooting section
- **NeoTF features**: See `ntf_help.txt`
- **VS Code help**: Press `F1` and type your question
