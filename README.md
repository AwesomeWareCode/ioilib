# ioilib

ioilib is:

- a modern way of developing graphics focused applications, for Windows/Mac/Linux, entirely through code (this entire project should be importable via cmake and usable via clang)
- inspired by the simplicity of `raylib`, while allowing for modern features and more acceptable presentation.
- very self-contained. dependencies are either Rust crates, single header libs, or they're dynamically loaded at runtime with `LoadLibrary`/`dlopen`. An exception is made for statically linking to glslang, for which there is no replacement.
- supports
  - Windows 7 and above
  - **(TODO)** MacOS (Monterery and above)
  - Linux (Wayland, kernel 3.2.0, glibc 2.34, glibcxx 3.4.36)
- usable via rust

Note that the codebase isn't completely portable. It has known issues under GCC, and I have no plans to support MSVC. You have to use Clang.

Other then that, theres no special setup. Just add as a cmake submodule and get started. If I ever open source this, remind me to add some examples on how to use it.
