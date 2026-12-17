# NineSols360 — Xbox 360 port work

The repository includes the Android ARM64 recompilation source and a separate Xbox 360
bring-up target. The Xbox 360 GitHub Actions workflow now builds a small Xenon test title
and packages it as `default.xex` using the public xenosworks/xsdk toolchain.

**This is not a playable Nine Sols port.** The Android/Horizon/NVN/Vulkan runtime is not
compatible with the Xbox 360 CPU/GPU/platform. The XEX is only a toolchain and packaging
smoke test. See `xbox360/README.md` and `xbox360/docs/PORTING_NOTES.md`.
