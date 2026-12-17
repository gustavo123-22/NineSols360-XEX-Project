# Código específico da plataforma

Implemente aqui, em módulos separados, as interfaces de plataforma:

- `platform_video.*`: apresentação e renderização para GPU Xenos.
- `platform_input.*`: controle Xbox 360.
- `platform_audio.*`: saída de áudio.
- `platform_storage.*`: saves e arquivos.
- `platform_threads.*`: threads e sincronização.

Não reutilize implementações Android/Horizon sem uma adaptação explícita.
