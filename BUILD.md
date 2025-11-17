# Building NeoTF DLL

This guide explains how to build the NeoTF DLL for Windows and Linux using Visual Studio Code Community Insider Edition.

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [Setting Up VS Code](#setting-up-vs-code)
3. [Building for Windows](#building-for-windows)
4. [Building for Linux](#building-for-linux)
5. [VS Code Build Tasks](#vs-code-build-tasks)
6. [Troubleshooting](#troubleshooting)

## Prerequisites

### For Windows

You have two options for Windows compilation:

#### Option 1: MinGW-w64 (Recommended for VS Code)

1. **Install MinGW-w64**
   - Download from: https://www.mingw-w64.org/downloads/
   - Or use MSYS2: https://www.msys2.org/
   - Add MinGW bin directory to your PATH (e.g., `C:\msys64\mingw32\bin`)

2. **Install VS Code Community Insider Edition**
   - Download from: https://code.visualstudio.com/insiders/
   - Install the C/C++ extension (ms-vscode.cpptools)

#### Option 2: Borland C++ 5.5 (Legacy)

1. **Install Borland C++ 5.5**
   - This is the original compiler used for the project
   - Free download from Embarcadero (legacy version)
   - Add to PATH: `C:\Borland\Bcc55\bin`

### For Linux

1. **Install GCC and build tools**
   ```bash
   sudo apt-get update
   sudo apt-get install build-essential gcc-multilib g++-multilib
   ```

2. **Install VS Code Community Insider Edition**
   ```bash
   # Download from https://code.visualstudio.com/insiders/
   # Or use snap:
   sudo snap install code-insiders --classic
   ```

3. **Install C/C++ Extension**
   - Open VS Code
   - Install "C/C++" extension by Microsoft

## Setting Up VS Code

### 1. Open the Project

```bash
cd /path/to/neotf_11_rev6_src
code-insiders .
```

### 2. VS Code Configuration Files

The project includes VS Code configuration files in `.vscode/` directory:

- **c_cpp_properties.json**: C++ IntelliSense configuration
- **tasks.json**: Build tasks for Windows and Linux
- **launch.json**: Debugging configuration (optional)

### 3. Select Build Task

In VS Code:
1. Press `Ctrl+Shift+P` (or `Cmd+Shift+P` on macOS)
2. Type "Tasks: Run Build Task"
3. Select the appropriate task for your platform

## Building for Windows

### Using MinGW-w64 (Recommended)

1. **Open Terminal in VS Code** (`Ctrl+``)

2. **Navigate to dlls directory**:
   ```bash
   cd dlls
   ```

3. **Build using make**:
   ```bash
   mingw32-make -f Makefile.mingw
   ```
   
   Or use the VS Code build task: `Build NeoTF DLL (Windows - MinGW)`

4. **Output**: `ntf.dll` will be created in the `dlls/` directory

### Using Microsoft Visual C++ (Single-DLL build)

If you need a self-contained DLL with no MinGW runtime dependencies, build with
MSVC using the provided CMake project. Visual Studio 2019/2022 (or the Build
Tools package) works.

1. **Install Visual Studio Build Tools** with the "Desktop development with
   C++" workload. Ensure the 32-bit MSVC toolchain and CMake are included.
2. **Generate the project** from the repository root:

   ```powershell
   cmake -S . -B build-msvc -G "Visual Studio 17 2022" -A Win32
   ```

   The generator must be `Win32`; Half-Life only supports 32-bit DLLs.

3. **Build the Release configuration** (this uses `/MT` for a static CRT):

   ```powershell
   cmake --build build-msvc --config Release
   ```

4. **Result**: `build-msvc/dlls/Release/ntf.dll`. This DLL has no `libstdc++`
   or `api-ms-win-crt-*` dependencies and can be dropped directly into
   `tfc/dlls`.

If you prefer to open the solution in the IDE, run the first `cmake -S ...` step
and then open `build-msvc/NeoTF.sln` in Visual Studio. Always target the Win32
platform before building.

#### Building via VS Code tasks

From VS Code Community Edition, open a **Developer PowerShell for VS** terminal
(`Terminal → New Terminal → Select Default Profile`). Then run the build tasks:

1. `Tasks: Run Task → Configure NeoTF DLL (Windows - MSVC)` – generates the
   Win32 solution under `build-msvc/`.
2. `Tasks: Run Task → Build NeoTF DLL (Windows - MSVC)` – builds the Release
   target via MSVC.

The output DLL is placed in `build-msvc/dlls/Release/ntf.dll`, identical to the
manual commands above.

### Using Borland C++ 5.5 (Legacy)

1. **Open Terminal in VS Code**

2. **Navigate to dlls directory**:
   ```cmd
   cd dlls
   ```

3. **Build using make**:
   ```cmd
   make
   ```
   
   Or use the VS Code build task: `Build NeoTF DLL (Windows - Borland)`

4. **Output**: `ntf.dll` will be created in the `dlls/` directory

### Clean Build (Windows)

```bash
cd dlls
mingw32-make -f Makefile.mingw clean
# or for Borland:
make clean
```

## Building for Linux

### Using GCC

1. **Open Terminal in VS Code** (`Ctrl+``)

2. **Navigate to dlls directory**:
   ```bash
   cd dlls
   ```

3. **Build using make**:
   ```bash
   make -f makefile_linux
   ```
   
   Or use the VS Code build task: `Build NeoTF DLL (Linux)`

4. **Output**: `NeoTF_i486.so` will be created in the `dlls/` directory

### Clean Build (Linux)

```bash
cd dlls
make -f makefile_linux clean
```

## VS Code Build Tasks

The project includes predefined build tasks. Access them via:

1. **Menu**: Terminal → Run Build Task
2. **Shortcut**: `Ctrl+Shift+B`
3. **Command Palette**: `Ctrl+Shift+P` → "Tasks: Run Build Task"

Available tasks:

- **Build NeoTF DLL (Windows - MinGW)**: Build for Windows using MinGW-w64
- **Build NeoTF DLL (Windows - Borland)**: Build for Windows using Borland C++
- **Build NeoTF DLL (Linux)**: Build for Linux using GCC
- **Clean Build (Windows - MinGW)**: Clean MinGW build artifacts
- **Clean Build (Windows - Borland)**: Clean Borland build artifacts
- **Clean Build (Linux)**: Clean Linux build artifacts

## Project Structure

```
neotf_11_rev6_src/
├── dlls/                 # Source files and makefiles
│   ├── *.cpp            # C++ source files
│   ├── *.h              # Header files
│   ├── makefile         # Borland C++ makefile (Windows)
│   ├── makefile_linux   # GCC makefile (Linux)
│   ├── GNUmakefile      # Alternative GCC makefile (Linux)
│   └── ntf.def          # Windows DLL export definitions
├── engine/              # Half-Life engine headers
├── common/              # Common headers
├── pm_shared/           # Player movement shared headers
└── .vscode/             # VS Code configuration
    ├── c_cpp_properties.json
    ├── tasks.json
    └── launch.json
```

## Output Files

- **Windows**: `dlls/ntf.dll`
- **Linux**: `dlls/NeoTF_i486.so`

These files should be copied to your Half-Life TFC mod directory:
- Windows: `tfc/dlls/ntf.dll`
- Linux: `tfc/dlls/NeoTF_i486.so`

### Windows Runtime Dependencies

MinGW-w64 builds are dynamically linked against the GCC/CRT runtimes. Ship the
following DLLs alongside `ntf.dll` (place them in the same folder as the DLL on
the game server) so Metamod can load the plugin without requiring users to
install MinGW themselves:

- `libstdc++-6.dll`
- `api-ms-win-crt-convert-l1-1-0.dll`
- `api-ms-win-crt-heap-l1-1-0.dll`
- `api-ms-win-crt-math-l1-1-0.dll`
- `api-ms-win-crt-private-l1-1-0.dll`
- `api-ms-win-crt-runtime-l1-1-0.dll`
- `api-ms-win-crt-stdio-l1-1-0.dll`
- `api-ms-win-crt-string-l1-1-0.dll`

All of these ship with MinGW-w64 (look in your `bin/` directory). For example:

```cmd
set MINGW_BIN=C:\mingw32\bin
copy "%MINGW_BIN%\libstdc++-6.dll" ..\tfc\dlls
copy "%MINGW_BIN%\api-ms-win-crt-runtime-l1-1-0.dll" ..\tfc\dlls
# repeat for the remaining DLLs
```

To automate packaging, run `dlls\package_dist.bat`. It copies `ntf.dll` and the
required runtimes into `dist\windows\` so you can zip the folder and drop it
into your server.

## Troubleshooting

### Windows Issues

#### "Command not found: mingw32-make"
- Ensure MinGW-w64 bin directory is in your PATH
- Try `make` instead of `mingw32-make`
- Restart VS Code after modifying PATH

#### "Cannot find include files"
- Check that header paths in makefile are correct
- Verify engine/, common/, and pm_shared/ directories exist

#### DLL fails to load in Half-Life
- Ensure you're building for 32-bit (i386) architecture
- Check that all source files compiled successfully
- Verify ntf.def export definitions are correct

### Linux Issues

#### "error: 'stricmp' was not declared"
- The makefile defines `-Dstricmp=strcasecmp`
- If issues persist, check makefile_linux BASEFLAGS

#### "undefined reference to" errors
- Ensure `-ldl` linker flag is present
- Check that all .o files are included in linking step

#### Permission denied when running make
- Run: `chmod +x makefile_linux`

#### "-m486" flag not recognized (modern GCC)
- Edit makefile_linux and change `-m486` to `-m32`
- Or remove the flag entirely for modern systems

### VS Code Issues

#### IntelliSense errors but builds successfully
- Check `.vscode/c_cpp_properties.json` include paths
- Run "C/C++: Edit Configurations (JSON)" from command palette
- Verify compiler path in configuration

#### Build task not found
- Ensure `.vscode/tasks.json` exists
- Reload VS Code window: `Ctrl+Shift+P` → "Developer: Reload Window"

#### Cannot debug
- Debugging requires GDB (Linux) or GDB/LLDB (Windows)
- Install debugging tools and update `.vscode/launch.json`

## Building from Command Line

If you prefer not to use VS Code tasks:

### Windows (MinGW)
```bash
cd dlls
mingw32-make -f Makefile.mingw
```

### Windows (Borland)
```cmd
cd dlls
make
```

### Linux
```bash
cd dlls
make -f makefile_linux
```

## Additional Notes

### Compiler Flags

#### Windows (MinGW):
- `-m32`: Build 32-bit binary (required for Half-Life)
- `-shared`: Create shared library (DLL)
- `-O2`: Optimization level 2

#### Linux:
- `-m32` or `-m486`: Build 32-bit binary (Half-Life is 32-bit)
- `-fPIC`: Position Independent Code (required for shared libraries)
- `-shared`: Create shared library (.so)
- `-O2`: Optimization level 2

### Half-Life SDK Notes

This project uses the Half-Life SDK headers (engine/, common/, pm_shared/). These are standard headers from the Half-Life SDK and define the interface between the game engine and mod DLLs.

### MetaMod Compatibility

NeoTF can work with MetaMod. See `ntf_help.txt` for configuration instructions.

## License

This code contains portions from Valve's Half-Life SDK and is subject to the Half-Life SDK license. See source file headers for details.

## Support

For issues specific to building:
1. Check the Troubleshooting section above
2. Verify your compiler and tools are correctly installed
3. Check that all prerequisites are met

For NeoTF-specific issues, see `ntf_help.txt`.
