# NineSols360 — Xbox 360 build

This folder currently builds a **toolchain test title** (`default.xex`) with the public
`xenosworks/xsdk` PowerPC/Xenon toolchain. It is not yet a playable port of Nine Sols.

## Build in GitHub Actions

The workflow at `.github/workflows/build.yml` builds the Xenon GCC toolchain, builds the
xsdk runtime, compiles `xbox360/src/main.cpp`, packages the ELF as XEX2, and uploads
`default.xex` as an Actions artifact.

Run it from GitHub: **Actions → Build NineSols360 XEX → Run workflow**.

## Important limitation

The Android source is a Switch ARM64 static recompilation using Horizon/NVN and Vulkan.
Xbox 360 uses PowerPC Xenon and Xenos. The Android APK, ARM64 libraries, Vulkan backend,
Horizon services and original game modules cannot be reused as an Xbox 360 executable.

The generated XEX only proves that the Xenon toolchain and XEX packaging pipeline work.
A playable port still needs a new Xbox 360 platform layer, renderer, input/audio/storage
integration, and game-code adaptation. No proprietary game files are included.


## Saída do build

O artefato para copiar ao Xbox 360 é `default.xex` (XEX2). Durante o processo,
o compilador gera um ELF intermediário; `xsdk_add_xex()` chama `elf2xex.py`
para empacotá-lo em XEX2. O ELF não é o arquivo final. O workflow valida o
magic `XEX2` antes de publicar o artefato.

Este scaffold ainda é apenas um executável de bring-up, não contém o jogo Nine
Sols portado. Um build bem-sucedido confirma a geração do título de teste, não
a compatibilidade ou execução do jogo completo.
