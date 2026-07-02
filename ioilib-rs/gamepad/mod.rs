use crate::gen_wrapper;

gen_wrapper!(il_gamepad, Gamepad, "Gamepad");

#[repr(C)]
pub enum GamepadButton {
    South = 1,
    East = 2,
    C = 3,
    North = 4,
    West = 5,
    Z = 6,
    LeftTrigger = 7,
    RightTrigger = 8,
    LeftTrigger2 = 9,
    RightTrigger2 = 10,
    Select = 11,
    Start = 12,
    Mode = 13,
    LeftThumb = 14,
    RightThumb = 15,
    DPadUp = 16,
    DPadDown = 17,
    DPadLeft = 18,
    DPadRight = 19,
}

#[repr(C)]
pub enum GamepadAxis {
    LeftStickX = 1,
    LeftStickY = 2,
    LeftZ = 3,
    RightStickX = 4,
    RightStickY = 5,
    RightZ = 6,
    DPadX = 7,
    DPadY = 8,
}

/// gamepad
impl Gamepad {
    pub fn is_connected(&self) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_gamepad_is_connected(g: il_gamepad) -> bool;
        }
        unsafe { il_gamepad_is_connected(self.0) }
    }
    pub fn name(&self) -> String {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_gamepad_name(g: il_gamepad, buf: *mut [u8; 255]);
        }
        let mut buf = [0; 255];
        unsafe {
            il_gamepad_name(self.0, &mut buf);
        };
        return String::from_utf8(buf.to_vec()).unwrap().replace("\0", "");
    }
    pub fn is_button_pressed(&self, button: GamepadButton) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_gamepad_is_button_pressed(g: il_gamepad, button: GamepadButton) -> bool;
        }
        unsafe { il_gamepad_is_button_pressed(self.0, button) }
    }
    pub fn is_button_down(&self, button: GamepadButton) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_gamepad_is_button_down(g: il_gamepad, button: GamepadButton) -> bool;
        }
        unsafe { il_gamepad_is_button_down(self.0, button) }
    }
    pub fn is_button_released(&self, button: GamepadButton) -> bool {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_gamepad_is_button_released(g: il_gamepad, button: GamepadButton) -> bool;
        }
        unsafe { il_gamepad_is_button_released(self.0, button) }
    }
    pub fn axis_movement(&self, axis: GamepadAxis) -> f32 {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_gamepad_axis_movement(g: il_gamepad, axis: GamepadAxis) -> f32;
        }
        unsafe { il_gamepad_axis_movement(self.0, axis) }
    }
    pub fn set_vibration(&self, weak: f32, strong: f32, ms: u32) {
        #[link(name = "ioilib")]
        unsafe extern "C" {
            fn il_gamepad_set_vibration(g: il_gamepad, weak: f32, strong: f32, ms: u32);
        }
        unsafe { il_gamepad_set_vibration(self.0, weak, strong, ms) }
    }
}
