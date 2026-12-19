# Cube Architect

Simple experiment of building a voxel based drawing canvas hopefully
ready for browser compatibility.

## TODO

- [ ] Handle web loop exit properly
- [ ] Abstract voxel concepts into their own "library"
- [ ] Add UI windows 
- [ ] Add UI simple text editor

## Desktop

* CMake 3.22
* C11 compiler (and a C++ one for raylib)
* Make or Ninja
* Probably some Linux Desktop specific stuff... figure it out.

To run with cmake,

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/cube-architect
```

(You can also just run `make` if you're on a superior OS)

## Browser

```sh
emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
cmake --build build-web --parallel
python3 -m http.server 8000 --directory build-web
```

Open [localhost:8000](http://localhost:8000/).

## Font

CMake embeds Crumbline directly in the executable. For font license check
[license](assets/fonts/LICENSE.txt).
