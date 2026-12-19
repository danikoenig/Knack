Free clipper plug-in for macOS (Apple Silicon), VST3, Audio Unit and CLAP. By Dani Koenig.

### New in v1.1.1
- **Fix:** NaN or Inf at the input no longer poisons the plug-in permanently (it was silent until a restart or Erase). Such samples are now treated as silence

### New in v1.1.0
- **True-peak limiter**: the output limiter now also catches peaks between the samples (4x interpolation). With hard clipping, the true peak at OUTPUT 0 used to reach about +1 dB with HQ and up to +4 dB without HQ; now it stays within about 0.2 dB (HQ) and 0.6 dB (no HQ) of 0 dBFS
- Latency is 8 samples higher (reported to your DAW)
- Manuals: new tips on what to clip (drums, kick, sub), clipping in stages and clipper before limiter

### v1.0.5
- **Frame**: the window now has the same 4 px orange frame as Gain, Dub Delay and Remember, so all plugins share one look

### New in v1.0.4
- New header: big KNACK on top, "by Dani Koenig" small at the bottom (window slightly taller)

### v1.0.3
- **Manuals**: new PDF manuals in English and German, attached to this release (also linked on the download page)
- Manual covers quick start, every control, recipes and install

**Download `Knack-Installer.pkg`** and double-click it. Full guide: see INSTALL.txt in the ZIP or in the repository.

### New in v1.0.2
- **CLAP format** (Bitwig, Reaper ...), installed by the installer to /Library/Audio/Plug-Ins/CLAP

### v1.0.1
- Cleaner curve display (no GR / percent text), CLIP starts at 20 %

### Features
- One big CLIP knob: drive into the clipper, with a curve display (sine to fully squashed) and a red glow that grows with the intensity
- SOFT / HARD slider: from round soft clip to hard clip
- INPUT with level meter and CALIBRATE (auto input: loudest peak lands at -6 dBFS)
- MIX: parallel clipping, latency-compensated
- OUTPUT with limiter: 0 = 0 dBFS. Pull it down and the limiter starts, with GR meter and readout in 0.1 dB steps
- HQ: 4x oversampling (switch next to OUTPUT)
- Resizable window

Requirements: Apple Silicon Mac (M1 or newer), macOS 11 or newer.
