# sandbox

A project built on [SDL3](https://wiki.libsdl.org/SDL3/README-linux#build-dependencies). See that page for required system build dependencies.

<img width="1410" height="878" alt="image" src="https://github.com/user-attachments/assets/105d364f-06c3-42cf-a0a5-29061e403d46" />

*Screenshot captured: 2026-12-27 (for reference).*

## Building

```sh
git submodule update --init --recursive
```

### Debug

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

### Release

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
