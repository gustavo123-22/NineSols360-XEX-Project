# Análise de portabilidade

## O que o projeto original faz

Segundo o README e o CMake original:
- Recompila módulos ARM64 da versão Nintendo Switch para C.
- Executa o código recompilado sobre um HLE do kernel/serviços Horizon.
- Traduz NVN para Vulkan.
- O target Android gera uma biblioteca compartilhada `libmain.so` e um APK.
- Usa SDL3, FFmpeg, shaderc, Vulkan, ImGui e bibliotecas Android.

## Bloqueios para Xbox 360

| Área | Origem | Trabalho necessário |
|---|---|---|
| CPU | ARM64 | Portar/recompilar para PowerPC Xenon |
| Sistema | Android + HLE Horizon | Implementar camada Xbox 360 |
| Gráficos | NVN -> Vulkan | Backend próprio para Xenos |
| Binários | `.so` ARM64 / APK | Novo processo de link para `.xex` |
| Áudio | Wwise/HLE + Android | Adaptar saída e serviços |
| Entrada | Android/SDL | Controle Xbox 360 |
| Dependências | Android NDK e libs ARM64 | Substituir por versões compatíveis |

## Não fazer

- Não renomear `libmain.so` para `.xex`.
- Não tentar linkar bibliotecas Android ARM64 no Xbox 360.
- Não assumir que Vulkan está disponível nativamente no Xbox 360.
- Não afirmar que um build passou sem um log real do compilador e teste no console.
