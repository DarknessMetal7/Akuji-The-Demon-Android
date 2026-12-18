# Akuji The Demon Android

Port SDL2 para Android do homebrew final de Nintendo 3DS
([Akuji-The-Demon-3DS](https://github.com/DarknessMetal7/Akuji-The-Demon-3DS)),
em portugues brasileiro. Arte, mapas, musicas e textos sao proprios
(nenhum asset do jogo original): o demonio rosa Akuji precisa achar as
**6 caveiras de cristal**, recuperar os poderes e enfrentar o heroi.

## O jogo
- 16 salas tela-a-tela em 5 zonas: Prisao, Caverna, Biblioteca,
  Torre da Lua e Altar.
- Poderes: **Fogo**, **Dash** (toque 2x na direcao), **Wallkick**,
  **Nuvem**, **Morcego** (planar segurando o pulo) e **Fogo Maior**
  (segure o fogo para carregar).
- Inimigos: gosmas, morcegos, esqueletos e aranhas.
- Chefes: Golem de Pedra, Mago da Caverna e o Heroi final.
  A porta do altar so abre com as 6 caveiras.
- Musica (3 temas) e sons sintetizados via SDL2, sem arquivos de audio.
- Save automatico na pasta interna do app.

## Controles
- **Touch**: D-Pad virtual a esquerda; botoes a direita
  (grande = pulo/confirma, baixo = fogo/cancela, cima = especial);
  pausa no topo central.
- **Gamepad**: D-Pad/analogico, A pulo, B fogo, X/Y especial,
  Start pausa.
- **Teclado**: setas/WASD, Z pulo, X fogo, C especial, Enter pausa.

## Build
O GitHub Actions baixa o SDL2 2.30.9, monta o projeto Gradle/NDK
(arm64-v8a, armeabi-v7a e x86_64) e publica o artefato
`Akuji-The-Demon-Android.apk` em cada run verde da aba Actions.
Baixe o APK do ultimo run, instale no aparelho (permita instalar
de fontes desconhecidas) e jogue em paisagem.

By DarknessMetal7
