So we use [polyfill-glibc](https://github.com/corsix/polyfill-glibc/) to make it so the binary can target glibc 2.23 (without having to actually compile on older systems, as we'd then lose some c++ features).

There's one or two polyfills that they might never add because they reference kernel features that are outright not there.

However...alot of those features are actually weak references, and the program will operate just fine without them.

So we implement a few of them in `polyfill.c`, and provide `renames.txt`, which can then be passed to the program as follows:

`polyfill-glibc --target-glibc=2.23 --rename-dynamic-symbols=<ioilib_path>/src/polyfill/renames.txt ioilib/libioilib.so`
