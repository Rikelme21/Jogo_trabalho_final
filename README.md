# Expedição na Ilha dos Algoritmos

Trabalho Final da disciplina **INF01202 - Algoritmos e Programação** (UFRGS).

**Integrantes da dupla:**
* Rikelme Urbano Marques - Cartão: 00619691
* Arthur Martins de Souza  - Cartão: 00618822

---

## Sobre o jogo

É um jogo 2D de exploração por turnos feito em **C** com a biblioteca gráfica **Raylib**. O jogador controla um explorador que precisa andar pelo mapa, coletar a quantidade mínima de cristais e chegar até a saída (`S`) antes da energia zerar.

Cada movimento válido gasta **1 de energia** e conta **1 turno**. Se bater na parede ou tentar sair do mapa, aparece um aviso na tela e não gasta nada.

---

## Como compilar e rodar

Escolhemos a interface gráfica **Raylib**. Para compilar no Linux/WSL usando o comando pedido no enunciado (sem warnings):

```bash
gcc -std=c11 -Wall -Wextra -o jogo src/*.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

Para executar o jogo (o arquivo `fases.txt` precisa estar na mesma pasta do executável):

```bash
./jogo
```

**Tamanho mínimo da janela:** `1280 x 720` pixels. Se algum mapa for maior que o normal, o próprio programa aumenta a janela automaticamente para caber o mapa e o painel lateral.

---

## Controles

* **Tela inicial:**
  * **Teclado (`A-Z` e `Backspace`):** digita e apaga o nome do jogador.
  * **`ENTER`:** começa o jogo.
* **Durante a partida:**
  * **`W` ou `Seta para cima`:** move para cima.
  * **`S` ou `Seta para baixo`:** move para baixo.
  * **`A` ou `Seta para esquerda`:** move para a esquerda.
  * **`D` ou `Seta para direita`:** move para a direita.
  * **`Q`:** desiste da partida e vai para a tela final.
* **Tela de fim de jogo:**
  * **`R`:** se perdeu, reinicia a mesma fase; se ganhou ou desistiu, recomeça o jogo desde a Fase 1.
  * **`N`:** começa um novo jogo desde a Fase 1 (aparece quando perde).
  * **`Q`:** fecha o jogo.

---

## Elementos do mapa e eventos

| Símbolo | O que é | O que faz no jogo |
| :---: | :--- | :--- |
| **`P`** | Início do jogador | Marca onde o personagem começa na fase (depois vira chão livre `.`). |
| **`.`** | Chão livre | Caminho normal para andar. |
| **`#`** | Parede | Bloqueia a passagem do jogador e das caixas. |
| **`C`** | Cristal | Soma `+1` cristal e vira chão livre (`.`). |
| **`R`** | Recarga | Dá **`+4` de energia**. Só funciona uma vez e vira `.`. |
| **`A`** | Armadilha | Tira **`-4` de energia** (nunca deixa ficar negativa, trava em `0`). Só funciona uma vez e vira `.`. |
| **`E`** | Evento surpresa | Só funciona uma vez (vira `.`). Sorteia 1 de 4 coisas: **`+1` cristal**, **`+4` de energia**, **`-4` de energia** ou **volta para o início da fase**. |
| **`B`** | Caixa *(extra)* | Pode ser empurrada se a casa da frente estiver livre (`.`) ou tiver um buraco (`V`). |
| **`V`** | Buraco *(extra)* | Se o jogador pisar direto nele, perde na hora. |
| **`b`** | Buraco tampado *(extra)* | Aparece quando uma caixa (`B`) é empurrada dentro de um buraco (`V`), deixando passar por cima sem cair. |
| **`S`** | Saída | Passa de fase (ou vence o jogo na última) se já tiver os cristais mínimos. Se faltar cristal, avisa na tela e o jogo continua. |

---

## Caminho de vitória (Fase 1 do `fases.txt`)

Na **Fase 1** (`7 linhas x 10 colunas`, **Energia inicial:** `33`, **Cristais necessários:** `3`), o jogador começa na linha 1, coluna 1 (`P`). Um caminho para vencer em 28 passos é:

1. **Direita (2x):** pega o 1º cristal (`1/3`, energia: `31`).
2. **Esquerda (2x) e Baixo (2x):** passa na recarga `R` e ganha `+4` de energia (energia: `31`).
3. **Direita (2x):** pega o 2º cristal (`2/3`, energia: `29`).
4. **Direita (5x) e Cima (2x):** atravessa o corredor do meio até o canto superior direito (energia: `22`).
5. **Esquerda (1x):** pega o 3º cristal (`3/3`, energia: `21`).
6. **Direita (1x) e Baixo (4x):** desce pelo corredor da direita até a última linha (energia: `16`).
7. **Esquerda (7x):** segue pelo corredor de baixo passando pelo evento `E` e pela armadilha `A` (`-4` de energia) até entrar na saída `S`.

**Resultado:** vence a fase com **3/3 cristais** e **5 de energia sobrando** (ou entre `1` e `9` de energia, dependendo do que sair no sorteio do evento `E`).

---

## Organização dos arquivos, extras e limitações

### Divisão dos módulos
* **`jogo.h`:** guarda a `struct Jogo`, as constantes de estado (`VITORIA`, `DERROTA`, etc.) e os protótipos das funções.
* **`main.c`:** abre a janela da Raylib, controla a tela inicial de digitar o nome, roda o loop principal do jogo e faz a troca de fases.
* **`mapa.c`:** lê e valida o arquivo `fases.txt` (`carregarMapa`), verifica colisões e empurrão de caixas (`movimentoValido`) e desenha o mapa e o painel lateral (`desenharJogo` e `desenharLegenda`).
* **`jogador.c`:** atualiza a linha e a coluna do jogador conforme a tecla apertada (`moverJogador`).
* **`eventos.c`:** aplica o efeito das casas especiais (`processarCasa`), verifica se chegou na saída (`chegouNaSaida`) e mostra a tela final (`mostrarFimDeJogo`).

### O que fizemos além do básico (extensões)
* **Várias fases:** o jogo lê 6 fases seguidas do arquivo `fases.txt`, separadas por `-`.
* **Evento aleatório:** usamos `rand()` e `srand(time(NULL))` na casa `E` para sortear 4 efeitos diferentes.
* **Caixas e buracos:** adicionamos caixas (`B`) que podem ser empurradas para tampar buracos (`V`), virando passagem (`b`).
* **Nome do jogador:** tela inicial para digitar o nome antes de começar e mostrar no painel e no final.

### Limitações conhecidas
* O jogo não salva ranking de melhores pontuações em arquivo binário quando fecha.
* O nome do arquivo de mapas (`fases.txt`) está fixo no código, não é passado como argumento no terminal.

---

## Testes realizados

| Caso | O que testamos | O que aconteceu | Resultado |
| :--- | :--- | :--- | :---: |
| **Carregar mapa** | Abrir o jogo normalmente | O mapa do `fases.txt` abriu e desenhou certo na tela | OK |
| **Arquivo faltando** | Tirar o `fases.txt` da pasta | Mostrou mensagem de erro no terminal e fechou sem travar | OK |
| **Arquivo com erro** | Testar linha menor, letra inválida ou dois `P` | Mostrou mensagem de erro clara e encerrou sem travar | OK |
| **Tamanho da janela** | Testar mapas diferentes | A janela ajustou o tamanho e coube mapa, painel e legenda | OK |
| **Bater na parede** | Tentar andar contra `#` | Não andou, não gastou energia/turno e avisou na tela | OK |
| **Borda do mapa** | Tentar sair dos limites da matriz | Não andou, não gastou energia/turno e avisou na tela | OK |
| **Pegar cristal** | Entrar na casa `C` | Aumentou o contador de cristais e a casa virou chão `.` | OK |
| **Recarga (`R`)** | Entrar na casa `R` | Somou `+4` de energia, mostrou aviso e virou `.` | OK |
| **Armadilha (`A`)** | Entrar na casa `A` | Tirou `-4` de energia (sem ficar negativa) e virou `.` | OK |
| **Evento já usado** | Voltar em cima de um `R`, `A` ou `E` já pego | Não aconteceu nada de novo | OK |
| **Saída sem cristais** | Pisar no `S` antes de pegar todos os cristais | O jogo continuou e avisou que faltam cristais | OK |
| **Vitória** | Chegar no `S` com os cristais necessários | Passou de fase e, no final, abriu a tela de Vitória | OK |
| **Derrota** | Deixar a energia zerar ou cair no buraco `V` | Abriu a tela de Derrota mostrando o motivo | OK |
| **Desistência** | Apertar `Q` durante o jogo | Abriu a tela de Desistência | OK |
| **Jogar de novo / Sair** | Apertar `R` / `N` e `Q` na tela final | Reiniciou a fase/jogo certo ou fechou a janela normal | OK |
