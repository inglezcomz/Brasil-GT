# Brasil GT — Dreamcast

**0.9.5 · Garagem 1999**  
Corrida arcade em C com KallistiOS e PowerVR. Uma produção atual da Momentum Lab que imagina um jogo de corrida brasileiro de 1999. Dez carros, quatro copas e dezesseis circuitos fictícios. A direção usa a adaptação do KartCore 1.1.0 do Inglez Kart Engine.

![Gol GTS na garagem do Brasil GT](docs/screenshots/gol-0.9.5.png)

## Como jogar

Baixe o artefato **brasil-gt-cdi** da [compilação 0.9.5](https://github.com/inglezcomz/Brasil-GT/actions/runs/53096912231). Extraia o ZIP e abra `Brasil-GT-0.9.5.cdi` no Flycast. O jogo começa com o Gol GTS selecionado. Para ir direto a Serra Dourada, pressione START duas vezes.

| Tela | Comando | Ação |
| --- | --- | --- |
| Garagem | Esquerda e direita | Percorrer os dez carros, incluindo a prévia dos bloqueados |
| Garagem | Analógico e gatilho L | Girar e elevar a câmera. A rotação automática volta após três segundos. |
| Garagem | A | Abrir modos e pistas |
| Eventos | Cima e baixo | Escolher Grande Prêmio, Campeonato ou Contra o Relógio |
| Eventos | Esquerda e direita | Escolher a pista ou a copa |
| Eventos | START ou B | Correr com o carro disponível ou voltar à garagem |
| Corrida | R e L ou cima e baixo | Acelerar e frear |
| Corrida | Analógico ou direcional | Virar |
| Corrida | A, Y e X | Acionar o nitro, mudar a câmera e alternar o áudio |
| Corrida | START | Pausar ou continuar |
| Pausa | A ou B | Reiniciar a etapa ou abandonar a prova e voltar à garagem |

## Os três modos

**Grande Prêmio** — Oito voltas contra onze adversários. A pista original de Serra Dourada continua disponível. Também dá para escolher qualquer um dos outros quinze traçados.

**Campeonato** — Escolha uma das quatro copas. Termine entre os três primeiros em cada uma das três provas de duas voltas. A quarta é um duelo de três voltas contra o chefe. A vitória libera o carro dele. Depois de uma derrota, START repete a etapa. B encerra a tentativa.

**Contra o Relógio** — Uma volta com largada parada, sem adversários nem nitro. Compare seu tempo com a meta de ouro antes de largar. O recorde é por pista e vale para todos os carros. Para buscar ouro, comece com o GTS.

| Escolha da copa | Escolha de pista |
| --- | --- |
| ![Menu da Copa Litoral](docs/screenshots/menu-0.9.5.png) | ![Meta e recorde da pista](docs/screenshots/crono-0.9.5.png) |

## As quatro copas

| Copa | Classificatórias | Final | Carro do chefe |
| --- | --- | --- | --- |
| Serras | Serra Dourada, Vale do Pinhão, Pedra Alta | Graciosa | Chevette Tubarão 1974 |
| Litoral | Praia Brava, Ilha do Mel, Costa Azul | Farol da Barra | Chevette Hatch 1981 |
| Interior | Terra Roxa, Rua do Café, Vale do Ipê | Rota do Sol | Del Rey Ghia 1990/91 |
| Metrópole | Linha Verde, Via Expressa, Marginal | Anel Paulista | Corolla SE-G 1998/99 |

Os traçados de uma mesma copa compartilham cenário, iluminação e elementos de pista. Há quatro ambientes visuais.

| Serras | Litoral |
| --- | --- |
| ![Serra Dourada](docs/screenshots/serras-0.9.5.png) | ![Praia Brava](docs/screenshots/litoral-0.9.5.png) |
| **Interior** | **Metrópole** |
| ![Terra Roxa](docs/screenshots/interior-0.9.5.png) | ![Linha Verde](docs/screenshots/metropole-0.9.5.png) |

## Garagem 360°

O Gol GTS 1987, o Fusca 1959, o Corsa Wind 1994 e o Palio ED 1996 estão disponíveis de saída. As carrocerias seguem o [estudo de fotos e medidas](docs/garagem.md). O carro do jogador usa uma malha detalhada. Os adversários usam modelos simplificados. [Veja o Chevette Hatch na garagem](docs/screenshots/garagem-0.9.5.png).

- **Pequeno Gigante** — Vença um campeonato com cada um dos quatro carros iniciais para liberar o Peugeot 106 XN 1994. Você pode repetir a mesma copa com carros diferentes.
- **Mestre do Tempo** — Conquiste ouro em quatro pistas diferentes para liberar o Fiesta espanhol 1995. Melhorar o tempo numa pista que já tem ouro mantém a contagem.

![Os dez carros em três ângulos no Flycast](docs/screenshots/carros-0.9.5.jpg)

## Progresso no VMU

A primeira unidade de memória detectada recebe o arquivo `BRGT1999.VMS` de dois blocos. O jogo grava títulos, vitórias dos iniciais, medalhas de ouro e recordes. É possível jogar sem VMU. Nesse caso os resultados ficam disponíveis só até fechar o jogo. Uma copa em andamento recomeça na primeira etapa ao sair para a garagem.

| Duelo na Graciosa | Recompensa |
| --- | --- |
| ![Final da Copa Serras](docs/screenshots/duelo-0.9.5.png) | ![Chevette liberado](docs/screenshots/vitoria-0.9.5.png) |
| **Garagem após reiniciar** | **Chevette na pista** |
| ![Chevette selecionável](docs/screenshots/chevette-0.9.5.png) | ![Chevette no grid](docs/screenshots/liberado-0.9.5.png) |
| **Copa gravada** | **Quarta medalha de ouro** |
| ![Título recarregado do VMU](docs/screenshots/carregado-0.9.5.png) | ![Fiesta liberado](docs/screenshots/fiesta-0.9.5.png) |

## Compilação e testes

O [workflow do Dreamcast](.github/workflows/dreamcast.yml) gera as vinte malhas, testa a progressão, compila o ELF, gera o áudio do projeto e monta o CDI. Com Python 3, KallistiOS e a toolchain SH-4 configurados, rode `make`.

Para rodar a simulação em um computador com compilador C e Python 3, use os comandos abaixo na raiz do repositório.

```sh
python3 tools/fleet.py src/fleet.h
cc -std=c11 -O2 tests/season.c -lm -o /tmp/brgt-test
/tmp/brgt-test
```

O teste exercita a lógica do jogo com entradas de controle programadas. Inclui um Grande Prêmio, as 64 etapas das quatro copas com os quatro iniciais e 32 voltas cronometradas. A camada de teste dispensa renderização, áudio e VMU.

As imagens de 0.9.5 vêm do CDI executado no Flycast com entradas automatizadas. A verificação no emulador incluiu a Copa Serras completa com o GTS, o desbloqueio do Chevette 74, uma nova largada com o carro após recarregar o VMU e quatro ouros que liberaram o Fiesta. O desbloqueio do 106 foi verificado na simulação em C. O desempenho no Dreamcast físico ainda precisa de teste.

## Arquivo da versão 0.9.3

![Fiesta 95 na garagem](docs/screenshots/fiesta-95-0.9.3.png)

O Fiesta 1.3 de quatro portas representa o [modelo importado de Valência em 1995](https://www1.folha.uol.com.br/fsp/1995/2/12/veiculos/1.html). Os carros são interpretações estilizadas em baixa contagem de polígonos, com acabamento de lápis de cor.

| Dianteiras | Traseiras |
| --- | --- |
| ![Seis carros em três quartos de frente](docs/screenshots/dianteiras-0.9.3.png) | ![Seis carros em três quartos de costas](docs/screenshots/carros-0.9.3.png) |
| ![Vista superior do Fiesta](docs/screenshots/fiesta-alto-0.9.3.png) | ![Fiesta na pista](docs/screenshots/corrida-0.9.3.png) |

Veja as seis carrocerias de [frente](docs/screenshots/frente-0.9.3.png), de [perfil](docs/screenshots/perfil-0.9.3.png) e [por trás](docs/screenshots/traseira-0.9.3.png). Na ordem das imagens, Gol GTS e Fusca, Palio e Celta, Corsa e Fiesta.

As prévias de 0.9.3 usam a geometria e a interface do jogo em um renderizador local.

**Histórico** · [Garagem 0.9.4](https://github.com/inglezcomz/Brasil-GT/blob/d5c93e946b5daf722163a0df6a400690ee7b390d/docs/garagem.md) · [Carros 0.9.2](docs/screenshots/carros-0.9.2.png) · [Garagem 0.9.0](docs/screenshots/garagem-0.9.0.png) · [Corrida 0.9.0](docs/screenshots/corrida-0.9.0.png) · [Carros 0.9.1](docs/screenshots/carros-0.9.1.png)
