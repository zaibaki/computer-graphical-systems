# Truck Animation

A simple 2D truck animation demonstrating graphics programming with two different implementations:
- **OpenGL/GLUT** - Modern cross-platform graphics
- **BGI (Borland Graphics Interface)** - Classic DOS-style graphics

## Project Structure

```
├── truck_animation.c    # OpenGL/GLUT implementation
├── truck_anime_bgi.c    # BGI implementation
├── graphics.h           # BGI compatibility layer (SDL2 backend for Linux)
├── conio.h              # Console I/O compatibility (Linux)
├── dos.h                # DOS compatibility (Linux)
└── test.c               # Basic OpenGL test program
```

---

## Linux (Ubuntu/Debian)

### Prerequisites

```bash
# For OpenGL/GLUT version
sudo apt-get install freeglut3-dev libgl1-mesa-dev libglu1-mesa-dev

# For BGI version
sudo apt-get install libsdl2-dev
```

### Compilation

```bash
# OpenGL/GLUT version
gcc -o truck truck_animation.c -lGL -lGLU -lglut -lm

# BGI version
gcc -o truck_bgi truck_anime_bgi.c $(sdl2-config --cflags --libs) -lm
```

### Running

```bash
./truck       # OpenGL version
./truck_bgi   # BGI version
```

---

## Windows (Dev-C++)

### OpenGL/GLUT Version Setup

1. **Download freeglut**
   - Get freeglut from: https://www.transmissionzero.co.uk/software/freeglut-devel/
   - Download the MinGW package

2. **Install freeglut files**
   - Copy `freeglut.dll` to `C:\Windows\System32\` (or project folder)
   - Copy header files to `C:\Program Files (x86)\Dev-Cpp\MinGW64\include\GL\`
   - Copy library files to `C:\Program Files (x86)\Dev-Cpp\MinGW64\lib\`

3. **Create project in Dev-C++**
   - File → New → Project → Console Application
   - Add `truck_animation.c` to the project

4. **Configure linker settings**
   - Project → Project Options → Parameters → Linker
   - Add the following:
     ```
     -lfreeglut
     -lopengl32
     -lglu32
     ```

5. **Compile and run**
   - Press F11 to compile and run

### BGI Version Setup (Using WinBGIm)

1. **Download WinBGIm**
   - Get WinBGIm from: https://winbgim.codecutter.org/
   - Or use the version bundled with some Dev-C++ distributions

2. **Install WinBGIm files**
   - Copy `graphics.h` and `winbgim.h` to `C:\Program Files (x86)\Dev-Cpp\MinGW64\include\`
   - Copy `libbgi.a` to `C:\Program Files (x86)\Dev-Cpp\MinGW64\lib\`

3. **Modify the source file**
   - Change the includes at the top of `truck_anime_bgi.c`:
     ```c
     #include <graphics.h>   // Use angle brackets for system header
     #include <conio.h>
     #include <stdlib.h>
     #include <dos.h>
     ```

4. **Create project in Dev-C++**
   - File → New → Project → Console Application
   - Add `truck_anime_bgi.c` to the project

5. **Configure linker settings**
   - Project → Project Options → Parameters → Linker
   - Add the following:
     ```
     -lbgi
     -lgdi32
     -lcomdlg32
     -luuid
     -loleaut32
     -lole32
     ```

6. **Compile and run**
   - Press F11 to compile and run

---

## Controls

- **Any key** - Exit the animation (BGI version)
- **Close window** - Exit the animation (OpenGL version)

## Features

Both versions display:
- City skyline with buildings and windows
- Shopping mall
- Road with a speed bump
- Traffic light
- Animated truck that responds to the bump
