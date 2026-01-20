# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

Compile OpenGL/GLUT programs with:
```bash
gcc -o <output> <source.c> -lGL -lGLU -lglut -lm
```

Examples:
```bash
gcc -o test test.c -lGL -lGLU -lglut -lm
gcc -o truck truck_animation.c -lGL -lGLU -lglut -lm
```

Run the compiled binary directly:
```bash
./truck
./test
```

## Project Overview

This is an OpenGL learning project using the GLUT (OpenGL Utility Toolkit) library for windowing and input handling on Linux.

### File Structure
- `test.c` - Basic OpenGL test with a colored triangle
- `truck_animation.c` - Main OpenGL implementation of an animated truck scene with double buffering
- `truck_anime_bgi.c` - Legacy BGI (Borland Graphics Interface) version for reference (uses `<graphics.h>`, DOS-specific, not compilable on modern Linux)

### Architecture

The OpenGL programs follow this structure:
1. **Initialization** (`init()`) - Sets up projection matrix with `gluOrtho2D()` using a flipped Y-axis coordinate system (0,0 at top-left to match BGI conventions)
2. **Display callback** (`display()`) - Main rendering function registered with `glutDisplayFunc()`
3. **Animation** - Uses `glutTimerFunc()` for frame-based animation with `glutPostRedisplay()` to trigger redraws
4. **Double buffering** - Uses `GLUT_DOUBLE` mode with `glutSwapBuffers()` for smooth animation

### Coordinate System
Screen coordinates use Y-axis flipped (Y increases downward) via `gluOrtho2D(0, width, height, 0)` to match traditional 2D graphics conventions.
