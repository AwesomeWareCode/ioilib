#include "static_block.hpp"
#include "ioilib_rust.h"
#include <ioilib/utils/panic.hpp>

static_block {
    il_rust_install_panic([](const char * msg) {
        printf("Wh\n");
        panic(msg);
    });
}
