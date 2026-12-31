# Brasil GT — Dreamcast

**0.9.4 · Serra Dourada**  
Corrida arcade para Sega Dreamcast em C com KallistiOS e PowerVR. Seis compactos, doze carros na pista e oito voltas.

## Garagem 360°

A versão 0.9.4 redesenha os seis carros a partir de fotografias e medidas de época. A garagem mostra o ano, a versão e a cilindrada de cada modelo. O carro do jogador usa a malha detalhada e os adversários usam versões simplificadas. Consulte o [estudo de carrocerias com fotos e fichas técnicas](docs/garagem.md).

| Volkswagen | Fiat e Ford | Chevrolet |
| --- | --- | --- |
| Gol GTS 1.8 · 1987 | Palio ED 1.0 · 1996 | Corsa Wind 1.0 · 1994 |
| Fusca 1200 · 1959 | Fiesta 1.3 · 1995 | Celta 1.0 · 2000/01 |

### Arquivo da versão 0.9.3

![Fiesta 95 na garagem](docs/screenshots/fiesta-95-0.9.3.png)

O Fiesta 1.3 de quatro portas representa o [modelo importado de Valência em 1995](https://www1.folha.uol.com.br/fsp/1995/2/12/veiculos/1.html). Os carros são interpretações estilizadas em baixa contagem de polígonos, com acabamento de lápis de cor.

| Dianteiras | Traseiras |
| --- | --- |
| ![Seis carros em três quartos de frente](docs/screenshots/dianteiras-0.9.3.png) | ![Seis carros em três quartos de costas](docs/screenshots/carros-0.9.3.png) |
| ![Vista superior do Fiesta](docs/screenshots/fiesta-alto-0.9.3.png) | ![Fiesta na pista](docs/screenshots/corrida-0.9.3.png) |

Veja as seis carrocerias de [frente](docs/screenshots/frente-0.9.3.png), de [perfil](docs/screenshots/perfil-0.9.3.png) e [por trás](docs/screenshots/traseira-0.9.3.png). Na ordem das imagens, Gol GTS e Fusca, Palio e Celta, Corsa e Fiesta.

As prévias usam a geometria e a interface do jogo em um renderizador local. A aparência e o desempenho no Flycast e no hardware ainda precisam de validação.

**Histórico** · [Carros 0.9.2](docs/screenshots/carros-0.9.2.png) · [Garagem 0.9.0](docs/screenshots/garagem-0.9.0.png) · [Corrida 0.9.0](docs/screenshots/corrida-0.9.0.png) · [Carros 0.9.1](docs/screenshots/carros-0.9.1.png)

## Como jogar

Em [Dreamcast Build](https://github.com/inglezcomz/Brasil-GT/actions/workflows/dreamcast.yml), abra a execução concluída da versão desejada e baixe o artefato **brasil-gt-cdi**. Descompacte o ZIP e abra o CDI no Flycast.

- Na garagem, escolha o carro com o direcional. Gire a câmera com o analógico e eleve a vista segurando L. A rotação automática volta após três segundos sem mover o analógico.
- START abre a garagem e confirma a largada.
- Na corrida, R acelera, L freia e o analógico ou o direcional controla a direção. A aciona o nitro, Y troca a câmera e X alterna o áudio.

## Compilação

Com Python 3, KallistiOS e a toolchain SH-4 configurados, rode `make`. O gerador `tools/fleet.py` produz `src/fleet.h` antes de compilar o executável `Brasil-GT.elf`. O [workflow](.github/workflows/dreamcast.yml) inclui a geração do áudio, o empacotamento e a publicação do CDI.
