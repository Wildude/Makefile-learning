# Makefile Learning

This project is focused on testing and experimenting with Makefiles for an SDL2-based C/C++ project. It includes example Makefiles and source files to demonstrate building, cleaning, and managing dependencies for SDL2 applications.

## Why makefiles?

1. makefiles automatically track the dependencies in files making compilation efficient by only compiling files that have changed. 
This makes compilation faster
2. makefiles promote modular project structure where declaration and definition is split into different files.
Also makes compilation faster

## Features

- Example Makefiles tailored for SDL2 projects
- Sample C/C++ source files using SDL2
- Practice with build automation and dependency management
- Explanations of common Makefile targets and variables relevant to SDL2
- batch files that automate creation/deletion of important directories (windows only)

## Getting Started

1. Clone this repository.
2. Ensure SDL2 and its development libraries are installed on your system.
3. Explore the example source files and Makefiles.
4. Follow the instructions to build and run the SDL2 examples.

## Prerequisites

- GCC or another C/C++ compiler
- `make` utility installed
- SDL2 development libraries

## Usage

To build the example SDL2 programs, run:

```sh
make -f makefile.core
```
To build the example GUI programs, run:
```sh
make -f makefile.both
```
To build the example OpenGL programs, run:
```sh
build
```
To clean up compiled files, run:

```sh
make clean
```

## Contributing

Contributions and suggestions are welcome! Please open an issue or submit a pull request.
