# Karak
- Simple rogue-like game where you explore underground and fight monsters.

## Game
**Goal:** Kill the Dragon.

**Controls:** One character from keyboard confirmed by Enter. You can use first letters of word sides to move to them (n for north,...), i to open inventory,... Menu changes based on available options (in fight x in a hallway, ...)

**UI:** Game runs inside a TTY emulator. If ANSI is not supported, it is stripped.

**Run requirement:** Correctly built binary of the game (it should be possible to build it on any Unix-like OSes and Windows NT)

## Build instructions

### Prerequisites
- C++20+ compatible compiler: like g++, clang++, ...
- CMake 3.31+
- Installed by your favourite package manager.

```bash
sudo dnf install gcc-c++ make cmake git
```

```bash
xcode-select --install
brew install cmake
```

### Build

#### Native
- May be handled by your IDE (if you use one)
```bash
cd build
cmake ..
cmake --build .
```
- The output binary will be inside the build directory

#### Windows cross-compilation
- Install mingw64 toolchain
```bash
sudo dnf install mingw64-gcc mingw64-gcc-c++
```

- Make build-windows directory
```bash
mkdir -p build-windows
```

- From that folder run
```bash
cmake -DCMAKE_TOOLCHAIN_FILE=../mingw-w64-toolchain.cmake ..
cmake --build .
```

- Output will be Project_X.exe inside the build-windows directory
- You may use Wine64 to test it on the build system
### IMAGES
- In order to make images to work, you need to copy <b>Enemies</b> folder into the folder that contains <b>.exe</b> file after you built it

### RUN
```bash
./build/Project_X
```
- Or use built-in features of your IDE (if you use one)
- Or open it from a file manager

## Documentation
- This project uses Doxygen
- There is a prepared Python script to generate HTML docs and serve them on your localhost:8000
- To run that script you will need to install Python, Doxygen and run:

```bash
./GenerateDocs.py
```
