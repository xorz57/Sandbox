# sandbox

A project built on [SDL3](https://wiki.libsdl.org/SDL3/README-linux#build-dependencies).

<img width="1410" height="878" alt="image" src="https://github.com/user-attachments/assets/82a2803b-2175-4e1c-a592-c52f6374bd2b" />

*Screenshot captured: 2026-12-27 (for reference).*

## Building

```sh
sudo dnf install git-lfs
git lfs install
git lfs pull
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
