pub mod instance_holder;

#[path = "./command_pool/mod.rs"]
pub mod command_pool;
#[path = "./setup/mod.rs"]
pub mod setup;
#[path = "./shader/mod.rs"]
pub mod shader;
#[path = "./texture/mod.rs"]
pub mod texture;

pub const MAX_FRAMES_IN_FLIGHT: u32 = 4;
