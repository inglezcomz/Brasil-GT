# Brasil GT — Sega Dreamcast homebrew

Protótipo técnico de corrida arcade nativo para Sega Dreamcast (KallistiOS / PowerVR).

**Versão:** 0.3.0-alpha. **Estado:** código experimental, execução no Flycast ainda não validada.

## Garagem
Gol GTS quadrado, Fusca, Palio, Celta, Corsa e Fiesta. Nesta versão inicial, os seis modelos são **malhas low-poly procedurais com perfis individuais**, sem malhas 3D definitivas.

## Pista
Circuito oval original e simplificado, inspirado no ritmo arcade de Three Seven Speedway (Daytona USA). Não são usados arquivos, marcas, mapas ou modelos da SEGA.

## Como compilar
O projeto requer KallistiOS e toolchain SH-4, ou utilize o workflow de GitHub Actions em `.github/workflows/dreamcast.yml`.

Com ambiente KOS carregado, rode `make`. Saída esperada: `Brasil-GT.elf`.

## Teste
GitHub → Actions → Dreamcast Build → última execução → artefato **brasil-gt-elf**. Abra o ELF com uma versão de Flycast que aceite ELF homebrew (ou conversão compatível). O CDI selfboot é publicado no artefato brasil-gt-cdi quando a compilação termina com sucesso. A versão 0.1.0 foi testada pelo usuário no Flycast; a 0.3.0 ainda não foi validada.

## Controles
D-pad esquerda/direita: escolher carro antes de iniciar. START: largada. Gatilho direito: acelerar. Gatilho esquerdo: frear. Analógico horizontal: direção. A: nitro.

## Limitações
Sem música, sem textos legíveis no HUD, sem modelos licenciados, sem classificação real de adversários ou colisões. A pista e a câmera são protótipos. O desempenho e a compatibilidade só poderão ser confirmados após compilar e testar.
