# Brasil GT — Dreamcast

**0.9.10 · Modo Carreira e Copa Nordeste**

Corrida arcade da Momentum Lab em C, KallistiOS e PowerVR. O projeto imagina uma produção brasileira de 1999 para o Dreamcast. A direção adapta o KartCore 1.1.0 do Inglez Kart Engine.

![Reta de largada entre as arquibancadas do Recife](docs/screenshots/torcida-0.9.10.png)

## Começar a jogar

Baixe o artefato **brasil-gt-cdi** da [compilação 0.9.10](https://github.com/inglezcomz/Brasil-GT/actions/runs/53224035958). Extraia o ZIP e abra `Brasil-GT-0.9.10.cdi` no Flycast. START pula a abertura. Na tela de título, pressione START para entrar.

Na primeira vez, escolha um dos oito retratos, digite o nome, ajuste idade e nacionalidade e confirme. Há quatro homens e quatro mulheres. O retrato e os dados do piloto servem apenas para personalizar o perfil. Na próxima partida com o mesmo VMU o jogo abre o menu principal.

| Criar piloto | Digitar o nome |
| --- | --- |
| ![Os oito retratos](docs/screenshots/piloto-0.9.7.png) | ![Teclado na tela](docs/screenshots/teclado-0.9.7.png) |
| **Dificuldade** | **Escolha do carro** |
| ![Três níveis](docs/screenshots/dificuldade-0.9.7.png) | ![GTS na garagem](docs/screenshots/gol-0.9.8.png) |

Para estrear, suba uma opção no menu principal e confirme **Modo Carreira**. O primeiro contrato sai da seletiva de Curitiba. Para disputar o Nordeste fora da carreira, conquiste pelo menos o bronze no Centro-Oeste.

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
| Apresentação da cidade | A ou START | Ir para o semáforo |
| Carreira | Esquerda e direita | Escolher Corsa ou Palio na seletiva |
| Carreira | A ou START | Iniciar a classificação, ver o grid ou avançar após a prova |
| Coletiva e contratos | Cima e baixo, A | Selecionar e confirmar a resposta ou a proposta |
| Corrida | R e L ou cima e baixo | Acelerar e frear |
| Corrida | Analógico ou direcional | Virar |
| Corrida | A | Usar uma carga de nitro |
| Corrida | Y | Alternar entre câmera próxima, capô e primeira pessoa |
| Corrida | X | Silenciar ou reativar o áudio |
| Corrida | START | Pausar e retomar |
| Pausa | A ou B | Reiniciar a etapa ou sair da sessão |
| Resultado | START ou A | Avançar para a próxima prova ou voltar ao seletor |

## Modos de jogo

- **Modo Carreira** começa em Curitiba. O primeiro acesso permite escolher a dificuldade e o carro da seletiva. Depois, o VMU retoma a última sessão salva.
- **Campeonatos** reúne quatro provas com doze carros. O chefe participa do grid da final. O pódio na soma dos pontos abre o campeonato seguinte. O ouro também libera o carro do chefe.
- **Arcade** permite uma corrida avulsa nas pistas das copas abertas. O seletor mostra a extensão de uma volta e a distância total da prova.
- **Ghost Mode** permite voltas ilimitadas, sem adversários físicos, nitro ou consumo de combustível. Cada passagem válida registra o tempo da volta. Ao melhorar a marca, você passa a disputar com o fantasma da sua melhor volta naquela pista. Ele aparece em azul, sem colisão. Use START e depois B para encerrar.
- **Tela Dividida** para até quatro jogadores locais e **Multiplayer Online** aparecem como **Em breve**. Os recordes são locais. A versão atual não inclui ranking online.

No Arcade e nos Campeonatos, a dificuldade muda a velocidade dos rivais, o ritmo nas curvas e a aceleração na saída. No Ghost Mode, ela ajusta o tempo para ouro. O recorde é compartilhado entre níveis e carros na mesma pista.

## Carreira · A primeira vaga

Escolha entre o **Corsa Wind** e o **Palio ED**. Os 11 rivais também usam esses dois modelos. Em Curitiba, adaptamos o traçado enviado para 1.750 m. As seis voltas fecham exatamente 10,5 km. A seletiva vale um contrato de uma temporada e fica fora da pontuação do campeonato.

Antes de cada prova da carreira, inclusive a seletiva, são duas voltas individuais sem nitro. Use a primeira para aquecer e cruze a reta com velocidade. **Só a segunda volta define a largada**, mesmo que a primeira seja mais rápida. Os tempos dos outros pilotos são simulados conforme a pista, a dificuldade e a forma de cada rival. A posição obtida define a fila e o lado da pista na largada.

| Jardim Botânico de Curitiba | Seletiva no Paraná |
| --- | --- |
| ![Jardim Botânico de Curitiba](docs/screenshots/vista-curitiba-0.9.10.png) | ![Seletiva no Paraná](docs/screenshots/seletiva-0.9.10.png) |
| **Aquecimento e volta válida** | **Doze posições no grid** |
| ![Aquecimento e volta válida](docs/screenshots/pole-0.9.10.png) | ![Doze posições no grid](docs/screenshots/grid-0.9.10.png) |

O resultado da **corrida de seis voltas** determina a contratação.

| Chegada | Equipe | Carro da temporada | Meta por prova | Meta no ano |
| --- | --- | --- | --- | --- |
| 1º | Serra Motor | Gol GTS | Até 3º | Até 4º |
| 2º | Vértice | Corsa Wind | Até 5º | Até 6º |
| 3º | Pampa Racing | Palio ED | Até 7º | Até 8º |
| 4º a 12º | Nova tentativa em Curitiba | Corsa ou Palio | — | — |

### Do jornal ao box

O **Giro Motor** usa o resultado da corrida para montar a manchete. Na temporada, traz o pódio, o líder, os pontos e as posições que você ganhou ou perdeu. A coletiva tem oito perguntas possíveis, escolhidas segundo a situação da prova. Use o direcional para escolher uma das três respostas. O jogo mostra como o box reagiu e a mudança na moral.

| Chegada em Curitiba | Edição da seletiva |
| --- | --- |
| ![Chegada em Curitiba](docs/screenshots/vitoria-0.9.10.png) | ![Edição da seletiva](docs/screenshots/jornal-0.9.10.png) |
| **Sala de imprensa** | **Primeiro contrato** |
| ![Sala de imprensa](docs/screenshots/coletiva-0.9.10.png) | ![Primeiro contrato](docs/screenshots/assinatura-0.9.10.png) |
| **“Quero crescer com a equipe”** | **“É um trampolim para algo maior”** |
| ![“Quero crescer com a equipe”](docs/screenshots/moral-0.9.10.png) | ![“É um trampolim para algo maior”](docs/screenshots/reacao-0.9.10.png) |

### Calendário nacional

As quatro regiões se alternam. A ordem considera o quanto é preciso esterçar, a frequência das mudanças de direção e o espaço para corrigir uma curva. O ritmo dos rivais cresce ao longo da temporada. Maceió abre com curvas mais suaves e Florianópolis fecha o calendário com trechos estreitos e mudanças rápidas de direção.

| Etapa | Cidade | Região | Etapa | Cidade | Região |
| ---: | --- | --- | ---: | --- | --- |
| 1 | Maceió | Nordeste | 9 | Campo Grande | Centro-Oeste |
| 2 | Brasília | Centro-Oeste | 10 | Londrina | Sul |
| 3 | Porto Alegre | Sul | 11 | Mogi Guaçu | Sudeste |
| 4 | Jacarepaguá | Sudeste | 12 | Salvador | Nordeste |
| 5 | Goiânia | Centro-Oeste | 13 | Lima Duarte | Sudeste |
| 6 | Interlagos | Sudeste | 14 | Penha | Sul |
| 7 | Cuiabá | Centro-Oeste | 15 | Recife | Nordeste |
| 8 | Fortaleza | Nordeste | 16 | Florianópolis | Sul |

A carreira usa pontuação própria e o mesmo valor por posição das copas. Em empate na carreira vale a ordem original dos pilotos. O progresso nas copas e as voltas do Ghost Mode ficam separados.

### Renovação e propostas

O primeiro contrato começa com 60 de moral antes da coletiva. Cumprir a meta de uma corrida rende três pontos de moral. Ficar abaixo custa quatro. As respostas aos jornalistas também influenciam essa relação.

Para renovar, alcance a meta anual com pelo menos 48 de moral. A partir de 78, a equipe aceita até duas posições abaixo da meta. As outras equipes consideram colocação, vitórias e moral. Uma equipe pode dispensar você mesmo com propostas de outras. Se não houver vaga, volte à seletiva. Ao assinar, a próxima temporada começa em Maceió com a pontuação zerada.

| Renovação e ofertas de outras equipes | Dispensa com propostas de outras equipes |
| --- | --- |
| ![Renovação e ofertas de outras equipes](docs/screenshots/contratos-0.9.10.png) | ![Dispensa com propostas de outras equipes](docs/screenshots/saida-0.9.10.png) |

![Temporada 2 com o Corsa da Vértice](docs/screenshots/temporada2-0.9.10.png)

## Na pista

Antes da largada, a câmera percorre a paisagem por quatro segundos e desce até o grid em mais 2,3 segundos. A própria engine desenha os dois planos. Os barcos, a água e as árvores se movem em camadas, e as arquibancadas têm torcedores animados e bandeiras. Pressione **A** ou **START** para pular a apresentação. O relógio e o combustível aguardam o verde.

O vácuo aparece quando você encaixa o carro atrás de um rival em velocidade. Aproveite o impulso e saia de lado para passar. O nitro ganha força aos poucos. A aceleração, a perda de velocidade ao tirar o pé e a frenagem têm comportamentos distintos. A câmera antecipa a curva e reage aos impactos. Os adversários avaliam três linhas de passagem e mantêm a escolha enquanto houver espaço.

O painel sobre o grid acende cinco luzes vermelhas da esquerda para a direita. Você pode segurar o acelerador durante a contagem. As cinco luzes verdes liberam os carros, o relógio e o consumo no mesmo instante. A pausa congela a contagem. Reiniciar repete a largada.

| Aguardando | Grid pronto | Largada |
| --- | --- | --- |
| ![Contagem da largada](docs/screenshots/contagem-0.9.9.png) | ![Cinco luzes vermelhas](docs/screenshots/vermelho-0.9.9.png) | ![Cinco luzes verdes](docs/screenshots/verde-0.9.9.png) |

Alivie o acelerador antes de uma curva fechada e vire para o lado da saída. Com o volante centralizado, o carro tende a sair pela tangente. A freada ajuda a fechar a curva. A pista perde aderência junto à barreira. Cada rival usa o próprio nitro nas retas. O ritmo de cada nível independe da distância até o jogador.

O botão Y percorre três câmeras. A câmera do capô usa a carroceria do modelo escolhido. A primeira pessoa mantém a visão livre da pista. O traçado do minimapa tem contorno fino e fundo transparente. O ponto amarelo indica o piloto, o azul os rivais, o laranja o chefe da final e o verde-água o fantasma. Quando os carros passam juntos, os marcadores podem se sobrepor.

O motor responde à velocidade, às trocas de marcha e ao acelerador. O som do rival mais próximo muda com a distância e a velocidade relativa. Frear forte ou forçar uma curva faz os pneus cantarem. Batidas nas barreiras e nos outros carros têm som de impacto. A barra sobre o velocímetro indica o giro e o algarismo ao lado mostra a marcha. Os menus ficam em silêncio. A abertura mantém seus efeitos sonoros.

| Câmera próxima em Jacarepaguá | Câmera do capô em Cuiabá |
| --- | --- |
| ![Chevette na primeira curva](docs/screenshots/asfalto-0.9.9.png) | ![Capô do Fusca](docs/screenshots/capo-fusca-0.9.9.png) |
| **Primeira pessoa em Brasília** | **Disputa em Goiânia** |
| ![Pista livre de carroceria](docs/screenshots/primeira-pessoa-0.9.9.png) | ![Corsa em Goiânia](docs/screenshots/corsa-pista-0.9.9.png) |

| Nitro em Campo Grande | Ultrapassagem |
| --- | --- |
| ![Acionamento do nitro](docs/screenshots/nitro-0.9.9.png) | ![Reação do piloto](docs/screenshots/ultrapassagem-0.9.9.png) |

O piloto reage em português ao nitro e às ultrapassagens. Há frases especiais ao superar o chefe. As falas para rivais humanos ficam reservadas para quando o multiplayer existir.

Após a bandeirada, o carro segue automaticamente e os demais pilotos continuam na pista. O painel fixa a classificação, o tempo e os pontos na passagem pela linha. A ou START avança. No meio de uma copa, B abandona o campeonato.

| Chegada | Volta de desaceleração |
| --- | --- |
| ![Resultado em Florianópolis](docs/screenshots/chegada-0.9.8.png) | ![Mesma classificação com o carro em movimento](docs/screenshots/volta-honra-0.9.8.png) |

## Limite por prova

As provas da carreira, dos campeonatos e do Arcade têm limite de **10,5 km** com **mínimo de duas voltas**. O jogo começa com seis voltas para circuitos abaixo de 1.100 m, cinco para os de 1.100 a 1.999 m e quatro para os demais. Reduz a quantidade até caber no limite, preservando o mínimo. Quando uma volta passa de 5.250 m, a prova tem duas voltas mesmo que a distância total ultrapasse 10.500 m. A mesma [regra](src/routes.h) se aplica aos circuitos futuros. O Ghost Mode continua livre.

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

## Campeonato 3 · Região Centro-Oeste

A copa abre com o bronze ou melhor na classificação geral do Sudeste. Os traçados adaptam as referências enviadas para Campo Grande, Cuiabá, Goiânia e Brasília. Cuiabá segue o sentido horário. Em Brasília, as duas voltas somam 452 m acima do teto.

| Etapa | Cidade | Estado ou distrito | Volta | Voltas | Prova |
| --- | --- | --- | ---: | ---: | ---: |
| 1 | Campo Grande | Mato Grosso do Sul | 3.430 m | 3 | 10.290 m |
| 2 | Cuiabá | Mato Grosso | 4.450 m | 2 | 8.900 m |
| 3 | Goiânia | Goiás | 3.820 m | 2 | 7.640 m |
| 4 | Brasília | Distrito Federal | 5.476 m | 2 | 10.952 m |

| Campo Grande | Cuiabá |
| --- | --- |
| ![Campo Grande](docs/screenshots/campo-grande-0.9.9.png) | ![Cuiabá](docs/screenshots/cuiaba-0.9.9.png) |
| **Goiânia** | **Brasília** |
| ![Goiânia](docs/screenshots/goiania-0.9.9.png) | ![Brasília](docs/screenshots/brasilia-0.9.9.png) |

## Campeonato 4 · Região Nordeste

A Copa Nordeste abre com um pódio na classificação geral do Centro-Oeste. Cada circuito adapta o desenho de referência para o jogo.

| Etapa | Cidade | Estado | Volta | Voltas | Prova |
| --- | --- | --- | ---: | ---: | ---: |
| 1 | Recife | Pernambuco | 1.650 m | 5 | 8.250 m |
| 2 | Maceió | Alagoas | 2.580 m | 4 | 10.320 m |
| 3 | Salvador | Bahia | 3.425 m | 3 | 10.275 m |
| 4 | Fortaleza | Ceará | 2.830 m | 3 | 8.490 m |

| Recife | Maceió |
| --- | --- |
| ![Recife](docs/screenshots/recife-0.9.10.png) | ![Maceió](docs/screenshots/maceio-0.9.10.png) |
| **Salvador** | **Fortaleza** |
| ![Salvador](docs/screenshots/salvador-0.9.10.png) | ![Fortaleza](docs/screenshots/fortaleza-0.9.10.png) |
| **Gol no vácuo em Recife** | **Fusca na orla de Maceió** |
| ![Gol no vácuo em Recife](docs/screenshots/vacuo-0.9.10.png) | ![Fusca na orla de Maceió](docs/screenshots/fusca-0.9.10.png) |
| **Corsa e Farol da Barra** | **Palio em Fortaleza** |
| ![Corsa e Farol da Barra](docs/screenshots/farol-0.9.10.png) | ![Palio em Fortaleza](docs/screenshots/palio-0.9.10.png) |

## As cidades vistas da pista

Os cenários interpretam marcos das cidades em escala arcade. A linha do horizonte usa uma panorâmica de 360° por circuito. O jogo mantém na memória de vídeo apenas a panorâmica em uso. Curitiba aparece na seção da carreira.

| Porto Alegre · Gasômetro e Guaíba | Penha · parque junto à praia |
| --- | --- |
| ![Porto Alegre · Gasômetro e Guaíba](docs/screenshots/vista-porto-0.9.10.png) | ![Penha · parque junto à praia](docs/screenshots/vista-penha-0.9.10.png) |
| **Londrina · lago Igapó** | **Florianópolis · Ponte Hercílio Luz** |
| ![Londrina · lago Igapó](docs/screenshots/vista-londrina-0.9.10.png) | ![Florianópolis · Ponte Hercílio Luz](docs/screenshots/vista-floripa-0.9.10.png) |
| **Jacarepaguá · lagoa e Pedra da Gávea** | **Lima Duarte · serra e cachoeira** |
| ![Jacarepaguá · lagoa e Pedra da Gávea](docs/screenshots/vista-rio-0.9.10.png) | ![Lima Duarte · serra e cachoeira](docs/screenshots/vista-lima-0.9.10.png) |
| **Mogi Guaçu · silos no interior paulista** | **Interlagos · represa ao anoitecer** |
| ![Mogi Guaçu · silos no interior paulista](docs/screenshots/vista-mogi-0.9.10.png) | ![Interlagos · represa ao anoitecer](docs/screenshots/vista-interlagos-0.9.10.png) |
| **Campo Grande · ipês e ferrovia** | **Cuiabá · chapada no horizonte** |
| ![Campo Grande · ipês e ferrovia](docs/screenshots/vista-campo-0.9.10.png) | ![Cuiabá · chapada no horizonte](docs/screenshots/vista-cuiaba-0.9.10.png) |
| **Goiânia · relógio da estação** | **Brasília · Congresso e Paranoá** |
| ![Goiânia · relógio da estação](docs/screenshots/vista-goiania-0.9.10.png) | ![Brasília · Congresso e Paranoá](docs/screenshots/vista-brasilia-0.9.10.png) |
| **Recife · casario e ponte** | **Maceió · coqueiros e recifes** |
| ![Recife · casario e ponte](docs/screenshots/vista-recife-0.9.10.png) | ![Maceió · coqueiros e recifes](docs/screenshots/vista-maceio-0.9.10.png) |
| **Salvador · Farol da Barra** | **Fortaleza · Ponte dos Ingleses** |
| ![Salvador · Farol da Barra](docs/screenshots/vista-salvador-0.9.10.png) | ![Fortaleza · Ponte dos Ingleses](docs/screenshots/vista-fortaleza-0.9.10.png) |

## Classificação e desbloqueios das copas

Os dez primeiros recebem 25, 18, 15, 12, 10, 8, 6, 4, 2 e 1 ponto, respectivamente. Em empate, ganha quem tiver mais vitórias, depois mais segundos lugares e assim por diante. Se o empate persistir, prevalece o resultado da etapa mais recente.

| Copa | Requisito | Carro liberado com o ouro |
| --- | --- | --- |
| 1 · Sul | Disponível desde o início | Chevette Tubarão 1974 |
| 2 · Sudeste | Bronze ou melhor no Sul | Chevette Hatch 1981 |
| 3 · Centro-Oeste | Bronze ou melhor no Sudeste | Del Rey Ghia 1990/91 |
| 4 · Nordeste | Bronze ou melhor no Centro-Oeste | Corolla SE-G 1998/99 |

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

O arquivo `BRGT910.VMS` ocupa **14 blocos no primeiro VMU**. Reserve 14 blocos livres na primeira execução com um cartão antigo. O jogo cria um arquivo novo, preservando os anteriores. Ele procura a versão 0.9.9, depois 0.9.8, 0.9.7 e por fim `BRGT1999.VMS`. Da versão 0.9.9, preserva cadastro, medalhas, carros e os tempos e fantasmas dos 12 circuitos mantidos. Os quatro traçados novos do Nordeste começam sem recorde. Os ouros anteriores continuam contando para o Fiesta. Com o arquivo mais antigo, cadastre o piloto para continuar.

Há uma carreira por perfil. O jogo salva a etapa, a pontuação, o carro, o contrato e as decisões entre sessões. Se sair depois de classificar, você volta ao grid. Uma volta interrompida recomeça do início da sessão. Aguarde a gravação no VMU ao mudar de tela. Em Campeonatos, sair de uma copa incompleta ainda reinicia a disputa na primeira prova. Sem VMU, o progresso fica disponível durante a sessão.

## Compilação e testes

O [workflow do Dreamcast](.github/workflows/dreamcast.yml) gera as vinte malhas, testa a abertura e a progressão, renderiza o filme, compila o ELF, gera o áudio e monta o CDI. Com Python 3, KallistiOS e a toolchain SH-4 configurados, rode `make` para o ELF. Para criar os dados do disco, rode também `make cinema` com g++ e OpenMP no host, `python3 tools/foley.py` e `python3 tools/audio.py`. O gerador [horizons.cpp](tools/horizons.cpp) monta as texturas em `disc/sky.dat`. Os movimentos das apresentações estão em [vistas.h](src/vistas.h).

O [renderizador](tools/film.cpp) usa a mesma geometria gerada por `tools/fleet.py`. O [roteiro de quadros](src/reel.h) define os cortes a 24 quadros por segundo. O vídeo ocupa 7.473.152 bytes na memória principal durante a abertura. Cada bloco de 2 × 2 pixels usa um índice de oito bits em uma tabela RGB565 por quadro. A segunda arquibancada reutiliza a primeira com a coordenada horizontal invertida. O jogo libera a memória do filme ao entrar no título.

Os efeitos de motor, pneus, impacto e torcida em `assets` foram gerados para o jogo. A [mixagem](tools/foley.py) acrescenta pulsos de combustão, vento, reverberação e as quatro batidas. O motor usa duas bases mono de 16 kHz. O [gerador de áudio](tools/audio.py) prepara as amostras e o [mixer](src/motor.h) ajusta a reprodução durante a corrida. Para atualizar a textura da marca depois de editar [title.svg](tools/title.svg), rode `sh tools/title.sh` com Inkscape, ImageMagick e Perl.

Para rodar a simulação em um computador com compilador C e Python 3, use os comandos abaixo na raiz do repositório.

```sh
python3 tools/fleet.py src/fleet.h
cc -std=c11 -O2 tests/season.c -lm -o /tmp/brgt-test
/tmp/brgt-test
cc -std=c11 -O2 tests/career.c -lm -o /tmp/brgt-career
/tmp/brgt-career
cc -std=c11 -O2 tests/opening.c -lm -o /tmp/brgt-scenes
/tmp/brgt-scenes
```

O teste exercita a lógica do jogo com entradas de controle programadas. Inclui uma corrida Arcade, as 64 etapas das quatro copas com os quatro carros iniciais e 40 voltas cronometradas. Uma das sessões de Ghost Mode segue por dez voltas consecutivas. A camada de teste dispensa renderização, áudio e VMU.

A versão 0.9.10 também simula a seletiva e 16 etapas com classificação e corrida. O teste cobre os 12 lugares de largada, a volta válida mais lenta que a de aquecimento, os contratos por posição, as entrevistas, a dispensa sem proposta e a troca de equipe para o segundo ano.

No Flycast, o teste com comandos programados incluiu uma pole, a retomada pelo VMU, seis voltas de Corsa no Fácil e a contratação pela Serra Motor. O tempo de corrida foi 3min08s65. Os cenários de fim de contrato e o acesso direto às copas bloqueadas usam perfis de teste. A galeria mostra quadros capturados no emulador.

Na largada de Porto Alegre, nos seis primeiros segundos após o verde, a média observada no Flycast passou de cerca de 14 para 30 quadros por segundo. A simulação avança em passos de 1/60 s com dois cálculos de dinâmica por passo. O desempenho no Dreamcast físico ainda precisa ser medido.

Na 0.9.9, o teste percorre as 16 pistas com as três câmeras, verifica se os trechos perto do carro se mantêm visíveis e compara as posições do mapa com a linha da pista. Também verifica o mínimo de voltas, o painel de largada, o giro, a troca de marchas, os gatilhos de derrapagem e colisão e a migração dos perfis.

As capturas da 0.9.9 são do CDI no Flycast com comandos programados. Um VMU de teste com os pódios necessários deu acesso ao Centro-Oeste. Na passagem por Jacarepaguá, a verificação de 326 quadros consecutivos com o Chevette confirmou a correção do piso na reta e na primeira curva. A pausa e o botão X interromperam o áudio, e os arquivos de origem no VMU permaneceram idênticos. A validação em um Dreamcast físico continua pendente.

Na 0.9.8, o teste também cobriu o teto das 16 provas, a imobilização antes do verde, as duas câmeras, as reações, a quantidade de nitro, a importação e os quatro segundos após a bandeirada. No Flycast, uma corrida Arcade com comandos automatizados no Fácil terminou com o Fusca da Bia em primeiro em Florianópolis, com 1min38s86. O teste incluiu as quatro largadas do Sudeste e a recuperação de um recorde de 18,73 s da 0.9.7. A validação no Dreamcast físico continua pendente.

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
