# ioilib

ioilib is:

- a modern way of developing graphics focused applications, for Windows/Mac/Linux, entirely through code (this entire project should be importable via cmake and usable via clang)
- inspired by the simplicity of `raylib`, while allowing for modern features and more acceptable presentation.
- very self-contained. dependencies are either Rust crates, single header libs, or they're dynamically loaded at runtime with `LoadLibrary`/`dlopen`. An exception is made for statically linking to glslang, for which there is no replacement.
- supports
  - Windows 7 and above
  - MacOS (Monterery and above)
  - Linux (Wayland, kernel 3.2.0, glibc 2.34, glibcxx 3.4.36)
  - WebAssembly (with limitations, see below)

Note that the codebase isn't completely portable. It has known issues under GCC, and I have no plans to support MSVC. You have to use Clang.

Other then that, theres no special setup. Just add as a cmake submodule and get started. If I ever open source this, remind me to add some examples on how to use it.

## WebAssembly

ioilib has a WebAssembly port that is useful for small web games. That statement is a given for anything on the web, but for ioilib in particular we (have to) prioritize binary size over all else (the program actually crashes if we're over 5mb size. fun!). One of the results of these limitations is that only PNG, WEBP, and AVIF images can be loaded. It is **highly** recommended if not required that you use [wasm-strip](https://webassembly.github.io/wabt/doc/wasm-strip.1.html) on the final output.

It does **not** use Emscripten. I've spent hours in the past trying to get that toolchain working, the result is several gigabytes wasted on my hard drive for a miserable coding experience. Instead, we use [wasi-sdk](https://github.com/webassembly/wasi-sdk) and [bjorn3/browser_wasi_shim](https://github.com/bjorn3/browser_wasi_shim/)
