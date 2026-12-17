# NineSols360 — diagnóstico de vídeo/controle para Xbox 360

Este alvo foi ajustado depois de analisar o vídeo enviado. O código anterior apenas escrevia três mensagens em `stdout` e retornava de `main()`: não desenhava vídeo e terminava imediatamente, comportamento compatível com a tela preta breve seguida pelo retorno à dashboard.

A versão atual é um **teste de bring-up de vídeo e controle**, não um port jogável de Nine Sols. Ela tenta mostrar a tela de abertura do XSDK, abre a apresentação 720p, mantém o título ativo enquanto apresenta quadros e varia a cor da tela com os analógicos e gatilhos. Pressionar **Back** encerra o título; sair pelo Guide/Home também retorna à dashboard. Se a inicialização de GPU/display ou a apresentação falhar, a função registra o código de erro no arquivo `.log` ao lado do XEX e fecha os recursos que conseguiu abrir.

## Limites de validação

A versão foi compilada com `xenosworks/xsdk`; o arquivo foi identificado estaticamente como XEX2. Ela não foi executada em console nem em emulador, portanto isso não valida funcionamento no hardware. O analisador do XSDK também apontou três instruções que o Xenia não implementa. Um build bem-sucedido não certifica segurança nem compatibilidade do XEX.

O projeto original fornecido contém um projeto Android e não inclui o jogo, seus assets, runtime de jogo ou uma camada de plataforma completa. Este diagnóstico não executa Nine Sols. Como houve um relato anterior de desligamento do console com outro XEX, não use o XEX em console sem validação independente.
