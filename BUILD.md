# Build Instructions

An OpenGL/GLUT project. Run these from the project root; the executable goes into `build/`.

## Linux

```bash
g++ src/*.cpp -Iinclude -o build/space -lGL -lGLU -lglut
```

- Requires `freeglut` and OpenGL dev packages (e.g. on Fedora: `sudo dnf install freeglut-devel mesa-libGLU-devel`; on Debian/Ubuntu: `sudo apt install freeglut3-dev libglu1-mesa-dev`).

## Windows (MinGW / g++)

```bat
g++ src/*.cpp -Iinclude -o build/space.exe -lfreeglut -lopengl32 -lglu32
```

- Requires MinGW-w64 with freeglut installed, and the freeglut headers/libs on the compiler search path (add `-L` / `-I` flags pointing at your freeglut `lib`/`include` folders if they aren't already).
- `freeglut.dll` must be next to `space.exe` (or on `PATH`) to run the executable.

## Flag reference

| Flag | Purpose |
| --- | --- |
| `src/*.cpp` | All source files |
| `-Iinclude` | Add `include/` to the header search path |
| `-o build/space` (`.exe` on Windows) | Output executable into `build/` |
| `-lGL -lGLU -lglut` (Linux) | OpenGL, GLU, GLUT libraries |
| `-lopengl32 -lglu32 -lfreeglut` (Windows) | OpenGL, GLU, GLUT libraries |
