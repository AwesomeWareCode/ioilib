#![allow(dead_code)]

use std::{
    ffi::CString,
    os::raw::{c_char, c_void},
    ptr::null_mut,
};

use gilrs::{
    Axis, Button, GamepadId, Gilrs,
    ff::{BaseEffect, BaseEffectType, EffectBuilder, Replay, Ticks},
};

use gilrs::Gamepad;
use hashbrown::HashMap;

const GAMEPAD_BUTTON_STATE_PRESSED: u8 = 0b001;
const GAMEPAD_BUTTON_STATE_DOWN: u8 = 0b010;
const GAMEPAD_BUTTON_STATE_RELEASED: u8 = 0b100;

struct GamepadState {
    gilrs: Gilrs,
    gamepad_states: hashbrown::HashMap<GamepadId, hashbrown::HashMap<Button, u8>>,
    gamepad_axis_states: hashbrown::HashMap<GamepadId, hashbrown::HashMap<Axis, f32>>,
}
struct GamepadInner {
    id: &'static mut GamepadId,
    gamepad: &'static mut Gamepad<'static>,
}

#[repr(C)]
enum GamepadButton {
    South = Button::South as isize,
    East = Button::East as isize,
    C = Button::C as isize,
    North = Button::North as isize,
    West = Button::West as isize,
    Z = Button::Z as isize,
    LeftTrigger = Button::LeftTrigger as isize,
    RightTrigger = Button::RightTrigger as isize,
    LeftTrigger2 = Button::LeftTrigger2 as isize,
    RightTrigger2 = Button::RightTrigger2 as isize,
    Select = Button::Select as isize,
    Start = Button::Start as isize,
    Mode = Button::Mode as isize,
    LeftThumb = Button::LeftThumb as isize,
    RightThumb = Button::RightThumb as isize,
    DPadUp = Button::DPadUp as isize,
    DPadDown = Button::DPadDown as isize,
    DPadLeft = Button::DPadLeft as isize,
    DPadRight = Button::DPadRight as isize,
    Other = u8::MAX as isize,
}

#[repr(C)]
enum GamepadAxis {
    LeftStickX = Axis::LeftStickX as isize,
    LeftStickY = Axis::LeftStickY as isize,
    LeftZ = Axis::LeftZ as isize,
    RightStickX = Axis::RightStickX as isize,
    RightStickY = Axis::RightStickY as isize,
    RightZ = Axis::RightZ as isize,
    DPadX = Axis::DPadX as isize,
    DPadY = Axis::DPadY as isize,
    Unknown = u8::MAX as isize,
}

#[unsafe(no_mangle)]
extern "C" fn gilrs_internal_setup() -> *mut GamepadState {
    match Gilrs::new() {
        Ok(a) => Box::leak(Box::new(GamepadState {
            gilrs: a,
            gamepad_states: HashMap::new(),
            gamepad_axis_states: HashMap::new(),
        })),
        Err(err) => {
            println!("gilrs not setup, gamepads will not be supported: {}", err);
            null_mut()
        }
    }
}

#[unsafe(no_mangle)]
extern "C" fn gilrs_free(ptr: *mut c_void) {
    let _ = unsafe { Box::from_raw(ptr) };
}

#[unsafe(no_mangle)]
extern "C" fn gilrs_state_update(state: *mut GamepadState) {
    if state.is_null() {
        return;
    }
    assert!(state.is_aligned());
    let state = unsafe { state.as_mut().unwrap() };

    while let Some(ev) = state.gilrs.next_event() {
        match ev.event {
            gilrs::EventType::ButtonPressed(button, _code) => {
                if !state.gamepad_states.contains_key(&ev.id) {
                    state.gamepad_states.insert(ev.id, HashMap::new());
                };
                let buttons = state.gamepad_states.get_mut(&ev.id).unwrap();
                buttons.insert(button, GAMEPAD_BUTTON_STATE_PRESSED);
            }
            gilrs::EventType::ButtonRepeated(button, _code) => {
                if !state.gamepad_states.contains_key(&ev.id) {
                    state.gamepad_states.insert(ev.id, HashMap::new());
                };
                let buttons = state.gamepad_states.get_mut(&ev.id).unwrap();
                buttons.insert(button, GAMEPAD_BUTTON_STATE_DOWN);
            }
            gilrs::EventType::ButtonReleased(button, _code) => {
                if !state.gamepad_states.contains_key(&ev.id) {
                    state.gamepad_states.insert(ev.id, HashMap::new());
                };
                let buttons = state.gamepad_states.get_mut(&ev.id).unwrap();
                buttons.insert(button, GAMEPAD_BUTTON_STATE_RELEASED);
            }
            gilrs::EventType::AxisChanged(axis, f, code) => {
                if !state.gamepad_axis_states.contains_key(&ev.id) {
                    state.gamepad_axis_states.insert(ev.id, HashMap::new());
                };
                let axises = state.gamepad_axis_states.get_mut(&ev.id).unwrap();
                axises.insert(axis, f);
            }
            _ => {}
        }
    }
}

#[unsafe(no_mangle)]
extern "C" fn gilrs_get_gamepads(
    state: *mut GamepadState,
    size: *mut usize,
) -> *mut *mut GamepadInner {
    if state.is_null() {
        return null_mut();
    }
    assert!(state.is_aligned());
    let state = unsafe { state.as_mut().unwrap() };

    let gamepads = state
        .gilrs
        .gamepads()
        .map(|f| {
            Box::leak(Box::new(GamepadInner {
                id: Box::leak(Box::new(f.0)),
                gamepad: Box::leak(Box::new(f.1)),
            })) as *mut GamepadInner
        })
        .collect::<Vec<_>>();

    if(gamepads.len() == 0) {
        return null_mut();
    }

    unsafe {
        *size = gamepads.len();
    }

    return Box::leak(Box::new(gamepads)).as_mut_ptr();
}
#[unsafe(no_mangle)]
extern "C" fn gilrs_gamepad_is_connected(inner: *mut GamepadInner) -> bool {
    assert!(!inner.is_null());
    assert!(inner.is_aligned());
    let inner = unsafe { inner.as_mut() }.unwrap();

    return inner.gamepad.is_connected();
}

#[unsafe(no_mangle)]
extern "C" fn gilrs_gamepad_name(inner: *mut GamepadInner, out: *mut c_char, len: usize) {
    assert!(!inner.is_null());
    assert!(inner.is_aligned());
    let inner = unsafe { inner.as_mut() }.unwrap();

    let st = Box::leak(Box::new(CString::new(inner.gamepad.name()).unwrap()));

    unsafe { out.copy_from_nonoverlapping(st.as_ptr(), len) };
}

#[unsafe(no_mangle)]
extern "C" fn gilrs_gamepad_is_button_pressed(
    state: *mut GamepadState,
    inner: *mut GamepadInner,
    button: GamepadButton,
) -> bool {
    assert!(!state.is_null());
    assert!(state.is_aligned());
    assert!(!inner.is_null());
    assert!(inner.is_aligned());

    let state = unsafe { state.as_mut() }.unwrap();
    let inner = unsafe { inner.as_mut() }.unwrap();

    let btn = match button {
        GamepadButton::South => Button::South,
        GamepadButton::East => Button::East,
        GamepadButton::C => Button::C,
        GamepadButton::North => Button::North,
        GamepadButton::West => Button::West,
        GamepadButton::Z => Button::Z,
        GamepadButton::LeftTrigger => Button::LeftTrigger,
        GamepadButton::RightTrigger => Button::RightTrigger,
        GamepadButton::LeftTrigger2 => Button::LeftTrigger2,
        GamepadButton::RightTrigger2 => Button::RightTrigger2,
        GamepadButton::Select => Button::Select,
        GamepadButton::Start => Button::Start,
        GamepadButton::Mode => Button::Mode,
        GamepadButton::LeftThumb => Button::LeftThumb,
        GamepadButton::RightThumb => Button::RightThumb,
        GamepadButton::DPadUp => Button::DPadUp,
        GamepadButton::DPadDown => Button::DPadDown,
        GamepadButton::DPadLeft => Button::DPadLeft,
        GamepadButton::DPadRight => Button::DPadRight,
        _ => Button::Unknown,
    };

    if let Some(gamepad_state) = state.gamepad_states.get(inner.id) {
        if let Some(btn_state) = gamepad_state.get(&btn) {
            return (*btn_state & GAMEPAD_BUTTON_STATE_PRESSED) == GAMEPAD_BUTTON_STATE_PRESSED;
        }
    }

    println!("check");
    return false;
}

#[unsafe(no_mangle)]
extern "C" fn gilrs_gamepad_is_button_down(
    state: *mut GamepadState,
    inner: *mut GamepadInner,
    button: GamepadButton,
) -> bool {
    assert!(!state.is_null());
    assert!(state.is_aligned());
    assert!(!inner.is_null());
    assert!(inner.is_aligned());
    let state = unsafe { state.as_mut() }.unwrap();
    let inner = unsafe { inner.as_mut() }.unwrap();

    let btn = match button {
        GamepadButton::South => Button::South,
        GamepadButton::East => Button::East,
        GamepadButton::C => Button::C,
        GamepadButton::North => Button::North,
        GamepadButton::West => Button::West,
        GamepadButton::Z => Button::Z,
        GamepadButton::LeftTrigger => Button::LeftTrigger,
        GamepadButton::RightTrigger => Button::RightTrigger,
        GamepadButton::LeftTrigger2 => Button::LeftTrigger2,
        GamepadButton::RightTrigger2 => Button::RightTrigger2,
        GamepadButton::Select => Button::Select,
        GamepadButton::Start => Button::Start,
        GamepadButton::Mode => Button::Mode,
        GamepadButton::LeftThumb => Button::LeftThumb,
        GamepadButton::RightThumb => Button::RightThumb,
        GamepadButton::DPadUp => Button::DPadUp,
        GamepadButton::DPadDown => Button::DPadDown,
        GamepadButton::DPadLeft => Button::DPadLeft,
        GamepadButton::DPadRight => Button::DPadRight,
        _ => Button::Unknown,
    };

    if let Some(gamepad_state) = state.gamepad_states.get(inner.id) {
        if let Some(btn_state) = gamepad_state.get(&btn) {
            return ((*btn_state & GAMEPAD_BUTTON_STATE_PRESSED) == GAMEPAD_BUTTON_STATE_PRESSED)
                || (*btn_state & GAMEPAD_BUTTON_STATE_DOWN) == GAMEPAD_BUTTON_STATE_DOWN;
        }
    }
    return false;
}
#[unsafe(no_mangle)]
extern "C" fn gilrs_gamepad_is_button_released(
    state: *mut GamepadState,
    inner: *mut GamepadInner,
    button: GamepadButton,
) -> bool {
    assert!(!state.is_null());
    assert!(state.is_aligned());
    assert!(!inner.is_null());
    assert!(inner.is_aligned());
    let state = unsafe { state.as_mut() }.unwrap();
    let inner = unsafe { inner.as_mut() }.unwrap();

    let btn = match button {
        GamepadButton::South => Button::South,
        GamepadButton::East => Button::East,
        GamepadButton::C => Button::C,
        GamepadButton::North => Button::North,
        GamepadButton::West => Button::West,
        GamepadButton::Z => Button::Z,
        GamepadButton::LeftTrigger => Button::LeftTrigger,
        GamepadButton::RightTrigger => Button::RightTrigger,
        GamepadButton::LeftTrigger2 => Button::LeftTrigger2,
        GamepadButton::RightTrigger2 => Button::RightTrigger2,
        GamepadButton::Select => Button::Select,
        GamepadButton::Start => Button::Start,
        GamepadButton::Mode => Button::Mode,
        GamepadButton::LeftThumb => Button::LeftThumb,
        GamepadButton::RightThumb => Button::RightThumb,
        GamepadButton::DPadUp => Button::DPadUp,
        GamepadButton::DPadDown => Button::DPadDown,
        GamepadButton::DPadLeft => Button::DPadLeft,
        GamepadButton::DPadRight => Button::DPadRight,
        _ => Button::Unknown,
    };

    if let Some(gamepad_state) = state.gamepad_states.get(inner.id) {
        if let Some(btn_state) = gamepad_state.get(&btn) {
            return (*btn_state & GAMEPAD_BUTTON_STATE_RELEASED) == GAMEPAD_BUTTON_STATE_RELEASED;
        }
    }
    return false;
}

#[unsafe(no_mangle)]
extern "C" fn gilrs_gamepad_axis_movement(
    state: *mut GamepadState,
    inner: *mut GamepadInner,
    axis: GamepadAxis,
) -> f32 {
    assert!(!state.is_null());
    assert!(state.is_aligned());
    assert!(!inner.is_null());
    assert!(inner.is_aligned());
    let state = unsafe { state.as_mut() }.unwrap();
    let inner = unsafe { inner.as_mut() }.unwrap();

    let ax = match axis {
        GamepadAxis::LeftStickX => Axis::LeftStickX,
        GamepadAxis::LeftStickY => Axis::LeftStickY,
        GamepadAxis::LeftZ => Axis::LeftZ,
        GamepadAxis::RightStickX => Axis::RightStickX,
        GamepadAxis::RightStickY => Axis::RightStickY,
        GamepadAxis::RightZ => Axis::RightZ,
        GamepadAxis::DPadX => Axis::DPadX,
        GamepadAxis::DPadY => Axis::DPadY,
        GamepadAxis::Unknown => Axis::Unknown,
    };
    if let Some(axis_state) = state.gamepad_axis_states.get(inner.id) {
        if let Some(ax_state) = axis_state.get(&ax) {
            return *ax_state;
        }
    }
    return 0.0;
}
#[unsafe(no_mangle)]
extern "C" fn gilrs_gamepad_set_vibration(
    state: *mut GamepadState,
    inner: *mut GamepadInner,
    strong: f32,
    weak: f32,
    ms: u32,
) {
    assert!(!state.is_null());
    assert!(state.is_aligned());
    assert!(!inner.is_null());
    assert!(inner.is_aligned());
    let state = unsafe { state.as_mut() }.unwrap();
    let inner = unsafe { inner.as_mut() }.unwrap();

    if inner.gamepad.is_ff_supported() {
        let duration = Ticks::from_ms(ms);
        let effect = EffectBuilder::new()
            .add_effect(BaseEffect {
                kind: BaseEffectType::Strong {
                    magnitude: (strong * u16::MAX as f32) as u16,
                },
                scheduling: Replay {
                    play_for: duration,
                    with_delay: duration * 3,
                    ..Default::default()
                },
                envelope: Default::default(),
            })
            .add_effect(BaseEffect {
                kind: BaseEffectType::Weak {
                    magnitude: (weak * u16::MAX as f32) as u16,
                },
                scheduling: Replay {
                    after: duration * 2,
                    play_for: duration,
                    with_delay: duration * 3,
                },
                ..Default::default()
            })
            .add_gamepad(inner.gamepad)
            .finish(&mut state.gilrs)
            .unwrap();
        effect.play().unwrap();
    }
}
