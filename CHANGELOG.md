# Changelog

## 0.9.10 — Carreira, Copa Nordeste e cenários das cidades

- A carreira começa com uma seletiva de seis voltas em Curitiba, de Corsa Wind ou Palio ED. O pódio define o contrato para a temporada de 16 provas.
- Classificação em duas voltas, com a segunda cronometrada para o grid. Os 11 adversários ocupam os lugares obtidos na sessão.
- O jornal Giro Motor acompanha a disputa. As entrevistas alteram a moral no box. Ao fim do ano, a equipe avalia a renovação e outros times podem oferecer uma vaga.
- A Copa Nordeste passa por Recife, Maceió, Salvador e Fortaleza, com 5, 4, 3 e 3 voltas, respectivamente.
- As 17 pistas recebem apresentações em tempo real, paisagens próprias e arquibancadas com torcedores animados na reta de chegada.
- A aceleração, o freio, a perda de aderência e o nitro ganharam respostas progressivas. Há vácuo, mudanças de linha dos rivais e reação da câmera às batidas.
- O jogo simplifica a geometria dos carros distantes, reaproveita ângulos do circuito e carrega um panorama por vez.
- O perfil `BRGT910.VMS` requer 14 blocos livres e importa os dados compatíveis sem substituir arquivos de versões anteriores.

## 0.9.9 — Copa Centro-Oeste

- Campo Grande, Cuiabá, Goiânia e Brasília substituem as quatro pistas provisórias da terceira copa. As etapas têm 3, 2, 2 e 2 voltas.
- Campeonatos e Arcade usam até 10,5 km com mínimo de duas voltas. Brasília soma 10,952 km. Ghost Mode segue sem limite.
- Corrigido o desaparecimento do piso sob o carro em Jacarepaguá e outros circuitos longos. A pista usa bordas compartilhadas, textura contínua e visibilidade pelas duas extremidades de cada trecho.
- Minimapa sem painel de fundo. Todos os marcadores seguem o traçado, inclusive quando o pelotão se agrupa.
- A direção exige ação nas curvas e permite fechá-las com o freio. Rivais usam nitro individual e acompanham um ritmo diferente em cada dificuldade.
- Cinco luzes vermelhas em sequência e cinco verdes simultâneas. O botão Y alterna entre câmera próxima, capô e primeira pessoa.
- Música em repetição removida. Motor do jogador, trocas de marcha, tráfego próximo, derrapagens e impactos acompanham a corrida.
- O perfil usa `BRGT99.VMS` e requer 14 blocos livres. A importação preserva o arquivo da 0.9.8.

## 0.9.8 — Copa Sudeste

- Copa 2 com Jacarepaguá, Lima Duarte, Mogi Guaçu e Interlagos. As demais copas são Sul, Centro-Oeste e Nordeste, nessa ordem relativa.
- Teto de 10,5 km para cada corrida de campeonato e Arcade. Porto Alegre e Londrina passam a ter três voltas. O seletor informa a distância total. O Ghost Mode mantém voltas livres.
- O Gol GTS leva dois nitros, o Corsa três, o Palio quatro e o Fusca cinco. A garagem e o painel mostram as cargas. Revisão de velocidade, arrancada, aderência, consumo e ritmo dos adversários.
- Semáforo vertical com avisos sonoros e relógio bloqueado antes do verde. O piloto reage ao nitro e às ultrapassagens.
- Câmera próxima e primeira pessoa no botão Y. Minimapa com marcadores do piloto, rivais, chefe e fantasma.
- O carro segue em movimento depois da linha enquanto a classificação e o tempo ficam na tela.
- Novo arquivo de 14 blocos no VMU, com leitura da 0.9.7 e preservação dos arquivos anteriores.

## 0.9.7 — Pilotos e Copa Sul

- No primeiro acesso, escolha um dos oito retratos e informe nome, idade e nacionalidade. O jogo reconhece o perfil nas partidas seguintes com o mesmo VMU.
- Depois de START, o menu dá acesso a Campeonatos, Arcade e Ghost Mode. Carreira, Tela Dividida e Multiplayer Online estão marcados como Em breve.
- A dificuldade escolhida antes da garagem altera ritmo, aceleração e velocidade em curva dos rivais. No Ghost Mode, muda a meta de ouro.
- O bronze na classificação geral libera a copa seguinte e suas quatro pistas. O chefe corre na última prova com os demais adversários. O ouro na copa libera o carro dele.
- A Copa Sul passa por Porto Alegre, Penha, Londrina e Florianópolis, com quatro, cinco, quatro e seis voltas. Cada cidade aparece em destaque com o estado logo abaixo.
- O Ghost Mode registra a melhor volta de cada pista e reproduz a trajetória em um carro translúcido. O jogador pode continuar por quantas voltas quiser.
- O arquivo `BRGT97.VMS` ocupa 14 blocos e importa as conquistas do `BRGT1999.VMS` sem alterar o original. O jogo guarda os tempos dos doze traçados mantidos.
- Correção do corte da música do menu no Dreamcast. O trecho de oito segundos usa 64.000 amostras e um canal reservado.

## 0.9.6 — Abertura e tela de título

- Filme de 22 segundos com o emblema do GTS, o Palio visto de cima, o Corsa na praia, a ola espelhada, quatro batidas no escuro e o Fusca no túnel.
- Nova marca Brasil GT e comando APERTE START sobre uma volta em primeira pessoa pelas 16 pistas, sem carros nem instrumentos.
- START pula o filme. Outro toque abre a garagem. B retorna ao título. O Gol GTS, a progressão, os recordes e o formato do VMU foram preservados.
- Renderizador em C++ para o filme, efeitos sonoros da abertura e testes de transição, tempo, espelhamento e câmera.

## 0.9.5 — Garagem 1999

- Gol GTS 1987 preservado. O Peugeot 106 XN azul de primeira geração ocupa o lugar do Celta. Chegam o Chevette Tubarão, o Chevette Hatch cinza, o Del Rey Ghia vinho e o Corolla SE-G prata.
- Dez carros com duas malhas por modelo. Quatro estão disponíveis desde a largada, quatro vêm dos duelos e dois de conquistas especiais.
- Quatro campeonatos de quatro etapas, com classificação por pódio e um duelo na final. Quinze traçados inéditos se juntam a Serra Dourada em quatro ambientes.
- Grande Prêmio de oito voltas, Contra o Relógio com meta de ouro e mapa do circuito no seletor. Pausa, reinício e retorno à garagem.
- Títulos, conquistas e recordes são salvos no VMU. A simulação da temporada integra a compilação.
- Capturas do CDI no Flycast e referências de carroceria em [docs/garagem.md](docs/garagem.md).

## 0.9.4 — Primeiras séries
- Novas malhas de jogo e de tráfego para os seis carros. O arquivo docs/garagem.md reúne as referências e medidas.
- Entre-eixos, pneus, rodas, vidros, vincos, faróis, lanternas e para-choques próprios por modelo.
- A placa traseira de Palio e Celta ocupa o para-choque. Gol GTS e Fusca recebem detalhes das primeiras séries brasileiras escolhidas.
- Ano e motorização na garagem, enquadramento mais próximo, ajuste na profundidade do céu e nas superfícies das calotas.
- Mantidas a dirigibilidade, a pista, a corrida de oito voltas e a garagem 360°.

## 0.9.3 — Revisão de carrocerias
- Novos perfis de teto, vidros laterais e traseiros, arcos de roda, para-choques e lanternas do Palio, Celta, Corsa Wind e Fiesta 95.
- Malhas completas e simplificadas do Gol GTS e Fusca preservadas.
- Galeria atualizada em docs/screenshots.


## 0.9.2 — Fiesta 95 e garagem 360°
- Fiesta 1.3 espanhol de quatro portas substitui a carroceria de 2005.
- Seis dianteiras próprias, retrovisores, frisos, capôs, rodas e traseiras revisados.
- Analógico gira a vista na garagem. L eleva a câmera.
- Galeria de prévias em docs/screenshots.


## 0.9.1 — Brazilian garage
- Replace runtime box profiles with six individually shaped bodies generated by tools/fleet.py.
- Model rounded wheel arches, pillars, separate lamp layouts and wheel designs.
- Reduce detail for distant opponents. No handling changes.

## 0.9.0 — Serra Dourada
- Layered sunset, garage orbit, pit buildings, signal bridge and Gol GTS tail details.
- Midfield grid, revised opponents, smoother steering, lighter side contact and speed camera.
- Signed timing-line crossings, best lap and reserve pace for pit return.
- Preserve low-speed U-turns and 120 Hz KartCore integration.


## 0.8.6 — Free turnaround
- Low-speed sustained steering switches to unrestricted heading, including wrong-way travel.
- Returns to KartCore assisted handling when aligned forward and steering released.
- Wrong-way HUD warning and forward-only lap gate.
- 0.8.5 introduced the original KartCore drive equations at 120 Hz without drift.
- Emulator validation pending.

## 0.8.0 — Production pipeline preview
- Editable OBJ mesh with UV coordinates and material slots, converted at build time.
- First Gol GTS body study, directional face shading, higher-resolution wheels and simple contact shadows.
- Existing procedural textures, other cars and circuit remain provisional; not a finished vertical slice.
- CDI 0.8.0; emulator and hardware validation pending.

## 0.7.0 — Arcade presentation (includes 0.6.0)
- Portuguese title, garage selection, race results and bitmap lettering.
- Speed, fuel, nitro, rank, lap, elapsed time and FPS HUD.
- Original procedural eight-second music loop and engine, impact and nitro samples; X toggles new audio playback.
- Audio assets included in CDI; emulator validation pending.

## 0.5.2 — Continuous road
- Camera-space near-plane polygon clipping with interpolated texture coordinates.
- Preserve visible portions of road, barriers and scenery; fast path for fully visible quads.
- CDI 0.5.2; visual validation pending.

## 0.5.1 — Timing fix
- Fixed 60 Hz simulation driven by KOS microsecond timer, independent of render FPS.
- Buffered controller press events, fixed-step camera and AI, bounded catch-up after stalls.
- CDI 0.5.1; emulator validation pending.

## 0.5.0 — Arcade handling & rivals
- Stronger high-speed steering, quicker input response, separate travel heading and brake-assisted drift.
- Rival acceleration, curvature-dependent speed and lane changes for overtaking.
- Reduced distant scenery draw range; performance measurement pending.
- CDI 0.5.0; emulator tuning pending.

## 0.4.5 — Graphite & independent steering (includes 0.4.4)
- Player world-space position and independent heading; neutral steering no longer follows track curvature.
- Nearest-track projection for wall contact, lap progress and rival collision; checkpoint gate for laps.
- Smoothed chase camera, graphite edges on nearby car body/glass, paper HUD panels and simple impact/nitro strokes.
- CDI 0.4.5; handling and visual validation pending.

## 0.4.3 — Colored Pencil World (includes 0.4.2)
- Six distinct procedural body textures, separate glass, rubber and metal finishes.
- Dedicated paper, graphite road, grass, rock and concrete textures.
- Fourteen 64x64 RGB565 textures (112 KiB total), cached polygon header selection.
- CDI 0.4.3; emulator visual validation pending.

## 0.4.1 — Pencil rendering prototype
- Native PowerVR RGB565 procedural 64x64 grain and crosshatch texture, modulated by surface color.
- Textured car and scenery polygons, paper-like sky and ground, muted pencil palette.
- No external assets or programmable shaders; visual and performance validation pending.
- CDI 0.4.1.

## 0.4.0
- Revised original speedway geometry, grandstands, pit buildings, trees, mountain scenery, covered tunnel section, colored roadside boards and start gantry/checkered line.
- Distance culling for track and rival meshes.
- CDI 0.4.0; emulator and hardware validation pending.

## 0.3.0
- Six original procedural low-poly body and cabin profiles.
- Four polygonal wheels per car, hubcaps, shaded body panels, windows, bumpers, front and rear lights.
- Selfboot CDI version 0.3.0; visual and performance validation pending.

## 0.2.0
- D-pad steering, throttle and brake; analog steering retained.
- Smoothed steering, lateral inertia and model-specific grip.
- Arcade player/rival and barrier collision, speed penalties and impact indicator.
- Visible barriers and lane markings.
- Three camera modes (Y), rival speed based on track distance, reset of rival positions.
- CDI packaging version 0.2.0. Emulator validation pending.

## 0.1.0
- Native SH-4 racing prototype, six placeholder cars, eleven rivals, eight laps, fuel and nitro.
- Selfboot CDI reported working in Flycast by user.
