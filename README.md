# Pedalboard Pro Desktop (v0.1)

## Compilar no Windows 10
1. Instale o Visual Studio 2022 (carga "Desenvolvimento para desktop com C++"), o CMake 3.22+ e o Git.
2. No "Developer PowerShell for VS 2022", dentro desta pasta:

       cmake -B build -G "Visual Studio 17 2022" -A x64
       cmake --build build --config Release

   A primeira configuração baixa o JUCE 8.0.4 (precisa de internet).
3. Execute:
   `build\PedalboardPro_artefacts\Release\Pedalboard Pro Desktop.exe`

## Uso
- Ligue o instrumento em uma interface de áudio e use fones. Abaixe o volume antes.
- Em "Áudio / MIDI", escolha o driver, deixe marcada só a entrada do instrumento e ajuste o buffer (128 ou 256).
- Para menor latência, use "Windows Audio (Exclusive Mode)". ASIO exige o SDK da Steinberg.
- Clique em "ATIVAR SOM" (o app começa mudo).
- Duplo clique em um knob restaura o padrão.
- Palco: botões grandes, sem knobs. Estúdio: edição completa.
- MIDI USB: CC 80/81/82 (valor >= 64) alternam os pedais. Conecte antes de abrir o app.

## Estrutura
- `src/dsp`: efeitos e cadeia de sinal
- `src/ui`: pedais e knobs
- `src/MainComponent.*`: áudio, MIDI e tela principal

## Novo efeito
Crie uma classe derivada de `Effect` (nome, cor, até 8 parâmetros, `prepare`, `process`)
e adicione-a em `EffectChain`. Os controles aparecem sozinhos.
Delay e chorus devem alocar buffers somente em `prepare`.

## Próximos passos
Presets, suavização de parâmetros, MIDI Learn, saída estéreo (reverb) e IRs de caixa (`juce::dsp::Convolution`).

## Licença
O JUCE é AGPLv3 ou comercial; verifique antes de distribuir.

## Instalador (.exe)
**Na nuvem (sem instalar ferramentas):** crie um repositório no GitHub e envie o conteúdo desta pasta,
incluindo `.github`. Na aba Actions, abra "Instalador Windows", aguarde terminar e baixe o artefato
`PedalboardPro-Instalador` (um zip com o Setup).

**No seu PC:** instale Visual Studio 2022 (C++), CMake, Git e Inno Setup 6, e dê duplo clique em
`gerar-instalador.bat`. O Setup sai em `dist`.

O instalador não é assinado digitalmente, então o SmartScreen pode exibir um aviso.
