# Stukje NOCTURN

Sintetizador semi-modular original (Model N-01) (VST3 + Standalone, Windows 64-bit) para techno escuro: baixos profundos, leads distorcidos e pads cinematográficos.

## Instalar
Corre `Stukje-NOCTURN-1.0.0-Windows-Setup.exe`. O instalador deixa-te escolher:
- a pasta do plugin VST3 (por defeito `C:\Program Files\Common Files\VST3`);
- a pasta da aplicação standalone.

Depois, na tua DAW, faz um "rescan" dos plugins e procura **Stukje NOCTURN** nos instrumentos.

## Arquitetura do som
Clica na placa **NOCTURN** (canto superior esquerdo) para escolher a cor de destaque (violeta ou vermelho) e o acabamento (escuro ou claro). A escolha fica guardada.

| Secção | O que faz |
|---|---|
| 01 VCO I | Serra, pulso (largura variável), triângulo ou ruído. Oitavas 32' a 4'. |
| 02 VCO II | Serra, quadrada, pulso estreito, triângulo ou **ring mod** (VCO I x VCO II). Semitom, fino e **SYNC** (hard sync ao VCO I). |
| 03 Mixer | Sub-oscilador (uma oitava abaixo), ruído com cor (branco a escuro) e **drift** analógico. |
| 04 Filtros | Passa-alto e passa-baixo de 2 pólos em série, tipo "35", com saturação no feedback. O **PEAK** grita e auto-oscila no máximo. DRIVE satura a entrada. |
| 05 Mod Envelope | Delay, Attack, Decay, Sustain, Release. Vai para o corte dos filtros (EG AMT) e para o patch bay. |
| 06 Amp Envelope | ADSR do volume, com sensibilidade à velocidade. |
| 07/08 LFO I e II | 6 formas (TRI, SAW, RAMP, SQR, S&H, DRIFT). **SYNC** ao tempo da DAW. O LFO I tem atalhos para pitch e cutoff. |
| 09 Voice | MONO, LEGATO ou POLY (8 vozes), unison até x4 com detune e abertura estéreo, pitch bend. |
| 10 ESG | Processador de sinal externo: usa áudio de outra faixa (sidechain) como seguidor de envelope (fonte **ESG** no patch bay), passa esse áudio pelos filtros (INPUT) e pode disparar notas (GATE). |
| 11 Patch Bay | Arrasta um cabo de uma saída (cima) para uma entrada (baixo). Até 8 cabos; a profundidade de cada um fica na barra por baixo (duplo clique = zero). Botão direito num cabo para o desligar. |
| 13 Perform | **GLIDE** com modo ALWAYS (todas as notas deslizam) ou LEGATO (só notas sobrepostas, estilo acid). **Arpejador**: ARP liga, LATCH mantém o padrão, modos UP/DOWN/UP-DN/RAND/ORDER, 1 a 4 oitavas, rate sincronizado, GATE (100% = notas ligadas que deslizam) e SWING. |
| 12 Efeitos | Drive (WARM, HARD, FOLD, CRUSH), chorus, delay ping-pong sincronizado e reverb grande. |

## Presets
40 sons de fábrica em BASS, ACID, ARP, LEAD, PAD, SEQ e FX (os ACID e ARP com o arpejador ligado: basta segurar um acorde). Usa as setas ou clica no nome para escolher por categoria.
**SAVE** grava os teus sons em `Documentos\Stukje\NOCTURN\Presets` (ficheiros `.nocturn`).

## ESG com sidechain (exemplo Ableton Live)
1. Põe o NOCTURN numa faixa MIDI e escolhe o preset **ESG Ghost Filter**.
2. No dispositivo, abre o sidechain e escolhe a faixa de áudio (bateria, voz…).
3. Toca uma nota: o filtro passa a respirar com o áudio externo. Sobe **INPUT** para ouvires o próprio áudio a passar pelos filtros, ou liga **GATE** para o áudio disparar notas.

## Compilar a partir do código
Precisa de Visual Studio 2022 (C++), CMake e Inno Setup 6. O JUCE está em `external/JUCE`.

```powershell
.\build.ps1 -Installer
```

Isto compila o VST3 e a versão standalone, corre os testes (render de todos os presets e carregamento do VST3 como numa DAW) e cria o instalador em `dist\`.
