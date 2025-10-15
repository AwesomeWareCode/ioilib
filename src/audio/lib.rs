use std::{
    collections::VecDeque,
    ffi::{CStr, CString},
    fs::OpenOptions,
    io::Read,
    mem::MaybeUninit,
    os::raw::{c_char, c_ushort, c_void},
    ptr,
};

use symphonia::{
    core::{
        audio::SampleBuffer,
        codecs::{Decoder, DecoderOptions},
        formats::{FormatOptions, FormatReader},
        io::{MediaSourceStream, MediaSourceStreamOptions},
        meta::MetadataOptions,
        probe::Hint,
    },
    default,
};

pub struct RustSoundInner {
    reader: MaybeUninit<Box<dyn FormatReader>>,
    decoder: MaybeUninit<Box<dyn Decoder>>,
    buffers: VecDeque<i16>,
    // rate: u32,
}

impl RustSoundInner {
    fn load_file(&mut self, filename: String) -> Result<(), Box<dyn std::error::Error>> {
        let file = OpenOptions::new().read(true).open(filename)?;

        let options = MediaSourceStreamOptions::default();
        let stream = MediaSourceStream::new(Box::new(file), options);

        let mut format_options = FormatOptions::default();

        format_options.enable_gapless = true;

        let res = default::get_probe().format(
            &Hint::new(),
            stream,
            &format_options,
            &MetadataOptions::default(),
        )?;

        // Get the selected track using the track ID.
        let track = match res.format.default_track() {
            Some(track) => track,
            _ => res.format.tracks().first().unwrap(),
        };

        self.decoder = MaybeUninit::new(
            symphonia::default::get_codecs()
                .make(&track.codec_params, &DecoderOptions::default())?,
        );

        self.reader = MaybeUninit::new(res.format);

        Ok(())
    }

    fn setup_buffers(&mut self) {
        let reader: &mut Box<dyn FormatReader + 'static> = unsafe { self.reader.assume_init_mut() };
        let decoder: &mut Box<dyn Decoder + 'static> = unsafe { self.decoder.assume_init_mut() };
        if let Ok(packet) = reader.next_packet() {
            let decoded = decoder.decode(&packet).unwrap();

            let mut buf = SampleBuffer::<i16>::new(decoded.capacity() as u64, *decoded.spec());
            buf.copy_interleaved_ref(decoded);
            let mut b = VecDeque::from(buf.samples_mut().to_vec());
            self.buffers.append(&mut b);
        }
    }
    fn callback(&mut self, data: *mut i16, size: usize) -> u16 {
        self.setup_buffers();

        let vec = self
            .buffers
            .iter_mut()
            .take(size)
            .map(|f| *f)
            .collect::<Vec<_>>();
        unsafe { ptr::copy_nonoverlapping(vec.as_ptr(), data, size) };

        self.buffers.rotate_right(size);
        self.buffers.truncate(size);

        return 0;
    }
}

#[unsafe(no_mangle)]
pub extern "C" fn create_sound_inner() -> *mut RustSoundInner {
    Box::leak(Box::new(RustSoundInner {
        reader: MaybeUninit::uninit(),
        decoder: MaybeUninit::uninit(),
        buffers: VecDeque::new(),
    })) as *mut RustSoundInner
}

#[unsafe(no_mangle)]
pub extern "C" fn drop_sound_inner(s: *mut RustSoundInner) {
    let _ = unsafe { Box::from_raw(s) };
}

#[unsafe(no_mangle)]
pub extern "C" fn sound_inner_load_file(
    s: *mut RustSoundInner,
    c_filename: *const c_char,
    err_out: *mut c_char,
) -> bool {
    assert!(!s.is_null());
    assert!(s.is_aligned());

    let inner = unsafe { s.as_mut() }.unwrap();

    let filename = unsafe { CStr::from_ptr(c_filename) }
        .to_string_lossy()
        .to_string();
    match inner.load_file(filename) {
        Ok(_) => {
            // inner.setup_buffers();
            return true;
        }
        Err(err) => {
            println!("{}", err);
            let c_err = CString::new(err.to_string()).unwrap();
            unsafe { err_out.copy_from_nonoverlapping(c_err.as_ptr(), 255) };
            return false;
        }
    };
}

#[unsafe(no_mangle)]
pub extern "C" fn sound_inner_callback(
    data: *mut i16,
    size: usize,
    userdata: *mut c_void,
) -> c_ushort {
    let inner = unsafe { (userdata as *mut RustSoundInner).as_mut() }.unwrap();
    return inner.callback(data, size);
}
