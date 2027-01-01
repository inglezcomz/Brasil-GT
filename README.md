# Brasil GT — Dreamcast

**0.9.8 · Copa Sudeste e largada**

Corrida arcade da Momentum Lab em C, KallistiOS e PowerVR. O projeto imagina uma produção brasileira de 1999 para o Dreamcast. A direção adapta o KartCore 1.1.0 do Inglez Kart Engine.

![Menu principal com os seis modos](docs/screenshots/menu-0.9.7.png)

## Começar a jogar

Baixe o artefato **brasil-gt-cdi** da [compilação 0.9.8](https://github.com/inglezcomz/Brasil-GT/actions/runs/53175001192). Extraia o ZIP e abra `Brasil-GT-0.9.8.cdi` no Flycast. START pula a abertura. Na tela de título, pressione START para entrar.

Na primeira vez, escolha um dos oito retratos, digite o nome, ajuste idade e nacionalidade e confirme. Há quatro homens e quatro mulheres. O retrato e os dados do piloto servem apenas para personalizar o perfil. Na próxima partida com o mesmo VMU o jogo abre o menu principal.

| Criar piloto | Digitar o nome |
| --- | --- |
| ![Os oito retratos](docs/screenshots/piloto-0.9.7.png) | ![Teclado na tela](docs/screenshots/teclado-0.9.7.png) |
| **Dificuldade** | **Escolha do carro** |
| ![Três níveis](docs/screenshots/dificuldade-0.9.7.png) | ![GTS na garagem](docs/screenshots/gol-0.9.8.png) |

## Controles

| Onde | Comando | Ação |
| --- | --- | --- |
| Cadastro | Cima e baixo | Selecionar o campo |
| Cadastro | Esquerda e direita | Trocar retrato, idade ou país |
| Cadastro | A ou START | Usar A para avançar ou START para salvar quando o nome estiver pronto |
| Teclado | Direcional, A, X e START | Navegar, inserir, apagar e concluir o nome de até 12 caracteres |
| Menu | Direcional, A e B | Escolher, confirmar e voltar |
| Garagem | Esquerda e direita | Percorrer os dez carros e ver requisitos |
| Garagem | Analógico e gatilho L | Girar e elevar a câmera |
| Garagem | A ou START | Escolher campeonato ou pista |
| Campeonatos | Cima e baixo | Escolher uma das quatro copas |
| Campeonatos | Esquerda e direita | Consultar os quatro traçados da copa |
| Arcade e Ghost Mode | Cima e baixo, esquerda e direita | Trocar de pista ou de região |
| Prova escolhida | START ou A | Largar na pista selecionada ou iniciar a copa na primeira etapa |
| Corrida | R e L ou cima e baixo | Acelerar e frear |
| Corrida | Analógico ou direcional | Virar |
| Corrida | A, Y e X | Acionar o nitro, alternar entre a câmera próxima e a primeira pessoa e ativar ou silenciar o áudio |
| Corrida | START | Pausar e retomar |
| Pausa | A ou B | Reiniciar a etapa ou sair da sessão |
| Resultado | START ou A | Avançar para a próxima prova ou voltar ao seletor |

## Modos de jogo

Depois de escolher o modo, defina a dificuldade, escolha o carro e selecione o campeonato ou a pista.

- **Campeonatos** reúne quatro provas com doze carros. O chefe participa do grid da final. O pódio na soma dos pontos abre o campeonato seguinte. O ouro também libera o carro do chefe.
- **Arcade** permite uma corrida avulsa nas pistas das copas abertas. O seletor mostra a extensão de uma volta e a distância total da prova.
- **Ghost Mode** permite voltas ilimitadas, sem adversários físicos, nitro ou consumo de combustível. Cada passagem válida registra o tempo da volta. Ao melhorar a marca, você passa a disputar com o fantasma da sua melhor volta naquela pista. Ele aparece em azul, sem colisão. Use START e depois B para encerrar.
- **Modo Carreira**, **Tela Dividida** para até quatro jogadores locais e **Multiplayer Online** aparecem como **Em breve**. Os recordes são locais. A versão atual não inclui ranking online.

No Arcade e nos Campeonatos, a dificuldade muda a velocidade dos rivais, o ritmo nas curvas e a aceleração na saída. No Ghost Mode, ela ajusta o tempo para ouro. O recorde é compartilhado entre níveis e carros na mesma pista.

## Na pista

O semáforo acende de cima para baixo. O vermelho e o amarelo duram um segundo cada. Segure R para acelerar quando aparecer o verde. O relógio, os adversários e o consumo só começam no verde. A pausa interrompe a contagem e o reinício repete a largada.

| Vermelho | Amarelo | Verde |
| --- | --- | --- |
| ![Aguardar](docs/screenshots/vermelho-0.9.8.png) | ![Preparar](docs/screenshots/amarelo-0.9.8.png) | ![Largar](docs/screenshots/verde-0.9.8.png) |

Use Y para alternar entre as duas câmeras. O minimapa identifica seu carro em amarelo, os adversários em azul, o chefe da final em laranja e o fantasma em verde-água. O piloto reage em português ao nitro e às ultrapassagens. Há frases especiais ao superar o chefe. As falas para rivais humanos ficam reservadas para quando o multiplayer existir.

| Nitro na câmera próxima | Primeira pessoa em Interlagos |
| --- | --- |
| ![Nitro em Jacarepaguá](docs/screenshots/nitro-0.9.8.png) | ![Vista do piloto](docs/screenshots/primeira-pessoa-0.9.8.png) |
| **Ultrapassagem** | **Ghost Mode** |
| ![Reação da piloto](docs/screenshots/ultrapassagem-0.9.8.png) | ![Recorde e fantasma recuperados](docs/screenshots/ghost-0.9.8.png) |

Após a bandeirada, o carro segue automaticamente e os demais pilotos continuam na pista. O painel fixa a classificação, o tempo e os pontos na passagem pela linha. A ou START avança. No meio de uma copa, B abandona o campeonato.

| Chegada | Volta de desaceleração |
| --- | --- |
| ![Resultado em Florianópolis](docs/screenshots/chegada-0.9.8.png) | ![Mesma classificação com o carro em movimento](docs/screenshots/volta-honra-0.9.8.png) |

## Limite por prova

O Arcade e os Campeonatos usam o teto de **10.500 m**. O jogo parte de 6 voltas para circuitos abaixo de 1.100 m, 5 para circuitos abaixo de 2.000 m e 4 para os demais. Reduz a quantidade até caber no limite. O cálculo em [routes.h](src/routes.h) também se aplica aos próximos circuitos. O teste de temporada exige que cada pista comporte ao menos uma volta inteira. O Ghost Mode continua livre.

As extensões abaixo são de jogo. Os circuitos adaptam os mapas recebidos à dirigibilidade arcade. A demonstração do título percorre também as pistas bloqueadas.

## Campeonato 1 · Região Sul

O primeiro traçado segue o mapa de Tarumã e recebe o nome Porto Alegre no jogo. Penha segue o sentido invertido indicado pelas setas. O último traçado usa a referência de Ingleses.

| Etapa | Cidade | Estado | Volta | Voltas | Prova |
| --- | --- | --- | ---: | ---: | ---: |
| 1 | Porto Alegre | Rio Grande do Sul | 3.000 m | 3 | 9.000 m |
| 2 | Penha | Santa Catarina | 1.250 m | 5 | 6.250 m |
| 3 | Londrina | Paraná | 3.145 m | 3 | 9.435 m |
| 4 | Florianópolis | Santa Catarina | 905 m | 6 | 5.430 m |

| Porto Alegre | Penha |
| --- | --- |
| ![Porto Alegre](docs/screenshots/porto-alegre-0.9.8.png) | ![Penha](docs/screenshots/penha-0.9.8.png) |
| **Londrina** | **Florianópolis** |
| ![Londrina](docs/screenshots/londrina-0.9.8.png) | ![Florianópolis](docs/screenshots/florianopolis-0.9.8.png) |

## Campeonato 2 · Região Sudeste

Cada circuito parte de um conjunto de pontos do [mapa do Sudeste](src/southeast.h). Jacarepaguá segue o traçado de 1978 a 1989. Lima Duarte usa o circuito externo da foto aérea. A reta de Mogi Guaçu segue a seta da referência e a de Interlagos leva ao S do Senna.

| Etapa | Circuito | Estado | Volta | Voltas | Prova |
| --- | --- | --- | ---: | ---: | ---: |
| 1 | Jacarepaguá | Rio de Janeiro | 5.000 m | 2 | 10.000 m |
| 2 | Lima Duarte | Minas Gerais | 3.200 m | 3 | 9.600 m |
| 3 | Mogi Guaçu | São Paulo | 3.500 m | 3 | 10.500 m |
| 4 | Interlagos | São Paulo | 4.310 m | 2 | 8.620 m |

| Jacarepaguá | Lima Duarte |
| --- | --- |
| ![Jacarepaguá](docs/screenshots/jacarepagua-0.9.8.png) | ![Lima Duarte](docs/screenshots/lima-duarte-0.9.8.png) |
| **Mogi Guaçu** | **Interlagos** |
| ![Mogi Guaçu](docs/screenshots/mogi-guacu-0.9.8.png) | ![Interlagos](docs/screenshots/interlagos-0.9.8.png) |

## Classificação e desbloqueios

Os dez primeiros recebem 25, 18, 15, 12, 10, 8, 6, 4, 2 e 1 ponto, respectivamente. Em empate, ganha quem tiver mais vitórias, depois mais segundos lugares e assim por diante. Se o empate persistir, prevalece o resultado da etapa mais recente.

| Copa | Requisito | Carro liberado com o ouro |
| --- | --- | --- |
| 1 · Sul | Disponível desde o início | Chevette Tubarão 1974 |
| 2 · Sudeste | Bronze ou melhor no Sul | Chevette Hatch 1981 |
| 3 · Centro-Oeste | Bronze ou melhor no Sudeste | Del Rey Ghia 1990/91 |
| 4 · Nordeste | Bronze ou melhor no Centro-Oeste | Corolla SE-G 1998/99 |

Centro-Oeste e Nordeste continuam provisórios, com os oito traçados fictícios anteriores.

![Copa Sudeste bloqueada antes do pódio no Sul](docs/screenshots/bloqueio-0.9.8.png)

## Abertura

O emblema vermelho do GTS aparece sob um reflexo de luz. O motor continua roncando no escuro. O Palio cruza o quadro da direita para a esquerda, visto de cima. A câmera acompanha o Corsa pela areia molhada e corta para uma ola nas duas arquibancadas. Quatro batidas de coração marcam a pausa antes de o Fusca passar pela câmera fixa no túnel.

| Emblema do Gol | Palio ED |
| --- | --- |
| ![GTS](docs/screenshots/emblema-0.9.6.png) | ![Palio](docs/screenshots/palio-0.9.6.png) |
| **Corsa Wind** | **Fusca 1200** |
| ![Corsa na praia](docs/screenshots/corsa-0.9.6.png) | ![Fusca no túnel](docs/screenshots/tunel-0.9.6.png) |
| **Ola** | **Arquibancada espelhada** |
| ![Ola](docs/screenshots/ola-0.9.6.png) | ![Ola espelhada](docs/screenshots/espelho-0.9.6.png) |

Depois da [entrada da marca](docs/screenshots/logo-0.9.6.png), a câmera percorre em primeira pessoa as 16 pistas. A cada 5,5 segundos muda o circuito. O ciclo de 88 segundos continua até o jogador apertar START. A logo e o comando ficam fixos, sem carros, painel ou rivais. O trajeto é uma demonstração e não registra tempo nem altera o progresso.

| Serras | Litoral |
| --- | --- |
| ![Serra Dourada](docs/screenshots/pov-serra-0.9.6.png) | ![Praia Brava](docs/screenshots/titulo-0.9.6.png) |
| **Interior** | **Metrópole** |
| ![Terra Roxa](docs/screenshots/pov-interior-0.9.6.png) | ![Linha Verde](docs/screenshots/pov-cidade-0.9.6.png) |

As capturas da abertura vêm do CDI da versão 0.9.6 no Flycast. Os quatro circuitos do Sul foram substituídos na 0.9.7. O filme usa animação original com os modelos do jogo e efeitos sonoros recriados. A pintura azul do Corsa vale apenas para a abertura. A garagem mantém as cores da versão anterior.

## Garagem 360°

O GTS tem a maior velocidade final entre os iniciais. O Fusca ganha aderência nas curvas e três cargas extras em relação ao GTS. O acionamento usa uma carga por vez. Enquanto o nitro estiver ativo, outro toque em A preserva a próxima carga. A duração é calculada pela distância da prova e é a mesma para todos os carros na mesma corrida.

| Gol GTS · 2 nitros | Corsa Wind · 3 nitros |
| --- | --- |
| ![Gol GTS](docs/screenshots/gol-0.9.8.png) | ![Corsa](docs/screenshots/corsa-0.9.8.png) |
| **Palio ED · 4 nitros** | **Fusca · 5 nitros** |
| ![Palio](docs/screenshots/palio-0.9.8.png) | ![Fusca](docs/screenshots/fusca-0.9.8.png) |

O Gol GTS 1987, o Fusca 1959, o Corsa Wind 1994 e o Palio ED 1996 estão disponíveis de saída. As carrocerias seguem o [estudo de fotos e medidas](docs/garagem.md). O carro do jogador usa uma malha detalhada. Os adversários usam modelos simplificados. [Veja o Chevette Hatch na garagem](docs/screenshots/garagem-0.9.5.png).

- **Pequeno Gigante** — Vença um campeonato com cada um dos quatro carros iniciais para liberar o Peugeot 106 XN 1994. Você pode repetir a mesma copa com carros diferentes.
- **Mestre do Tempo** — Conquiste ouro em quatro pistas diferentes para liberar o Fiesta espanhol 1995. Melhorar o tempo numa pista que já tem ouro mantém a contagem.

![Os dez carros em três ângulos no Flycast](docs/screenshots/carros-0.9.5.jpg)

## Progresso no VMU

O perfil usa o primeiro VMU e ocupa 14 blocos em `BRGT98.VMS`. Além do cadastro, ele guarda pódios, carros liberados, medalhas, tempos e a trajetória de cada volta recordista. A cada um dos 128 pontos do circuito, o jogo registra quando o carro chegou e a posição lateral. O fantasma interpola esses dados durante a volta seguinte. Se você sair de uma copa incompleta, a próxima tentativa começa na primeira etapa.

Na primeira execução com o VMU da 0.9.7, o jogo lê `BRGT97.VMS` e cria outro arquivo. Reserve 14 blocos livres. O piloto, os pódios por número de copa, os carros e o progresso para liberar o Fiesta são mantidos. Os tempos e fantasmas seguem nas doze pistas preservadas. Os quatro novos circuitos do Sudeste começam sem recordes.

Quando há somente o arquivo antigo `BRGT1999.VMS`, a importação preserva as conquistas e os tempos das oito pistas mantidas e pede o cadastro do piloto. Os arquivos de origem permanecem intactos. Sem VMU, o progresso vale durante a sessão.

## Compilação e testes

O [workflow do Dreamcast](.github/workflows/dreamcast.yml) gera as vinte malhas, testa a abertura e a progressão, renderiza o filme, compila o ELF, gera o áudio e monta o CDI. Com Python 3, KallistiOS e a toolchain SH-4 configurados, rode `make` para o ELF. Para criar os dados do disco, rode também `make cinema` com g++ e OpenMP no host e `python3 tools/audio.py`.

O [renderizador](tools/film.cpp) usa a mesma geometria gerada por `tools/fleet.py`. O [roteiro de quadros](src/reel.h) define os cortes a 24 quadros por segundo. O vídeo ocupa 7.473.152 bytes na memória principal durante a abertura. Cada bloco de 2 × 2 pixels usa um índice de oito bits em uma tabela RGB565 por quadro. A segunda arquibancada reutiliza a primeira com a coordenada horizontal invertida. O jogo libera a memória do filme ao entrar no título.

Os efeitos de motor e torcida em `assets` foram gerados com Sound. A [mixagem](tools/foley.py) acrescenta pulsos de combustão, vento, reverberação e as quatro batidas. O disco usa efeitos mono a 16 kHz. Para atualizar a textura da marca depois de editar [title.svg](tools/title.svg), rode `sh tools/title.sh` com Inkscape, ImageMagick e Perl.

Para rodar a simulação em um computador com compilador C e Python 3, use os comandos abaixo na raiz do repositório.

```sh
python3 tools/fleet.py src/fleet.h
cc -std=c11 -O2 tests/season.c -lm -o /tmp/brgt-test
/tmp/brgt-test
cc -std=c11 -O2 tests/opening.c -lm -o /tmp/brgt-scenes
/tmp/brgt-scenes
```

O teste exercita a lógica do jogo com entradas de controle programadas. Inclui uma corrida Arcade, as 64 etapas das quatro copas com os quatro carros iniciais e 40 voltas cronometradas. Uma das sessões de Ghost Mode segue por dez voltas consecutivas. A camada de teste dispensa renderização, áudio e VMU.

Na 0.9.8, o teste também cobre o teto das 16 provas, a imobilização antes do verde, as duas câmeras, as reações, a quantidade de nitro, a importação e os quatro segundos após a bandeirada. No Flycast, uma corrida Arcade com comandos automatizados no Fácil terminou com o Fusca da Bia em primeiro em Florianópolis, com 1min38s86. O teste incluiu as quatro largadas do Sudeste e a recuperação de um recorde de 18,73 s da 0.9.7. A validação no Dreamcast físico continua pendente.

No Flycast, a versão 0.9.7 passou pelos testes de cadastro, retorno do perfil após reiniciar, seleção das quatro pistas do Sul, corrida Arcade, pausa, Ghost Mode e recuperação do fantasma no VMU. Os dois blocos do arquivo anterior foram comparados após a importação e permaneceram idênticos. Os oito retratos foram gerados para o jogo e estão em `assets/drivers.rgb` como textura RGB565 de 512 × 256 pixels.

No Flycast, a verificação de 0.9.6 cobriu o filme inteiro com áudio, quatro batidas durante a tela preta, o ciclo das 16 pistas, o atalho de START, a volta com B, a seleção do GTS e a largada. O teste em hardware físico continua pendente.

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
