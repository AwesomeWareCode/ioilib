use cmake::Config;

fn main() {
    let dst = Config::new(".")
        .define("IOILIB_IGNORE_IN_SOURCE", "ON")
        .no_build_target(true)
        .build();

    println!("cargo:rustc-link-search=native={}/build", dst.display());
    #[cfg(target_os = "windows")]
    println!(
        "cargo:rustc-link-search=native={}/build/Debug",
        dst.display()
    );
    #[cfg(target_os = "windows")]
    println!(
        "cargo:rustc-link-search=native={}/build/Release",
        dst.display()
    );

    println!("cargo:rustc-link-lib=ioilib");

    // cc::Build::new()
    //     .files(vec!["./ioilib-rs/dummy.cpp"])
    //     .includes(vec!["./include/"])
    //     .cpp(true)
    //     .compile("ioilib_bridge");
}
