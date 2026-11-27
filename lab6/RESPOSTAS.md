# AED — Lab 06 — Respostas

## Parte 1 — everest (`parte1/everest.c`)

Compilar/testar: `gcc -Wall -std=c99 -DTEST everest.c -o everest_test && ./everest_test`
(`./everest_test N p` imprime everest(N) mod p e S(N) mod p).

### 1.1
A recorrência divide por $n$, e a divisão não é compatível com $\bmod p$. Forma fechada, com $f(n)=\text{everest}(n)/n$:

$$f(2n)=f(n)$$
$$f(2n+1)=\frac{(2n+1)+(2n+1)f(n)}{2n+1}=1+f(n)$$

Logo $f(n)=\text{popcount}(n)$ (nº de bits a 1) e $\text{everest}(n)=n\cdot\text{popcount}(n)$.
Resultado: $[(N \bmod p)(\text{popcount}(N) \bmod p)] \bmod p$.

### 1.2
O ciclo faz um deslocamento por bit de $N$: $\lfloor \log_2 N \rfloor + 1$ iterações de custo constante.

$$T(N)=O(\log N)$$

Espaço $O(1)$: só contadores, sem recursão nem tabelas. (A recorrência original, recursiva, seria também $O(\log N)$ em tempo, mas $O(\log N)$ em pilha, e não funciona com $\bmod p$ por causa da divisão.)

### 1.3
$\text{everest}(i)^2=i^2\,\text{popcount}(i)^2$. Em vez de chamar `everest(i,p)` para cada $i$ ($O(\log i)$ cada), o popcount é atualizado incrementalmente:

$$\text{popcount}(i)=\text{popcount}(i-1)+1-\text{tz}(i)$$

onde $\text{tz}(i)$ é o nº de zeros no fim de $i$ (esses bits eram 1 em $i-1$, e o bit seguinte passa de 0 a 1). Cada termo é reduzido $\bmod p$ e somado $\bmod p$ (Nota 1), em `long long`.

### 1.4
Calcular $\text{tz}(i)$ custa $\text{tz}(i)+1$ passos. Metade dos $i$ têm $\text{tz}=0$, um quarto $\text{tz}=1$, etc.:

$$\sum_{i=1}^{N}\big(\text{tz}(i)+1\big) \le N\sum_{k\ge 0}\frac{k+1}{2^{k+1}} = 2N$$

Logo $O(1)$ amortizado por termo e

$$T(N)=O(N)$$

com espaço $O(1)$. A alternativa ingénua (chamar a 1.1 em cada termo) seria $O(N\log N)$; uma tabela `pc[i]=pc[i/2]+(i&1)` também dá $O(N)$, mas com memória $O(N)$. (Nota 2: para 1.1 a receita certa é a forma fechada; para a soma é reaproveitar o termo anterior.)

## Parte 2 — N rainhas (`src/`)

`make && valgrind --leak-check=full ./queens L C l0 c0 T` — T é o total de rainhas, incluindo a primeira.

### 2.1 — `copyBoard()` (board.c)
`Board` guarda a matriz `int**` $L\times C$ (0 = livre, 1 = rainha, $-k$ = casa invalidada pela $k$-ésima jogada), `play` (jogada que criou este tabuleiro), `lastplay` (última jogada tentada a partir dele), `ctr_free` e `queensPlaced`. `copyBoard` cria um tabuleiro novo com `initBoard`, copia a matriz casa a casa e copia todos os campos.

### 2.2 — `DFS()` (dfs.c)
A pilha guarda os antecessores do tabuleiro atual, ou seja, o caminho desde a raiz.
- **Avançar**: `boardSetLastPlay(pai, play)`, `push(pai)`, `atual = makeBoardMove(pai, …)` (cópia + rainha + invalidação de linha/coluna/diagonais).
- **Recuar** (sem jogadas, ou `thereisHope` falso): `deleteBoard(atual)`; se a pilha estiver vazia, não há solução (liberta a pilha e devolve `NULL`); senão `atual = pop()`. Como o pai guardou em `lastplay` a jogada que falhou, `getNewBoardMove` retoma na casa seguinte (ordem por linhas), e cada alternativa é tentada uma só vez.
- **Sucesso**: liberta os antecessores ainda na pilha (`deleteStack` não liberta os itens) e devolve o tabuleiro solução.

### 2.3 — `thereisHope()`
Conta as casas ainda livres (nem rainha nem invalidadas) e só continua se $\text{livres} \ge T-\text{colocadas}$. É uma condição necessária (cada rainha precisa de uma casa livre distinta), mas não suficiente. Serve de poda: corta ramos que de certeza não levam a solução, sem nunca cortar um ramo bom. Um critério mais forte seria contar linhas (ou colunas) com pelo menos uma casa livre, já que só cabe uma rainha por linha.

### 2.4 — valgrind limpo
- `main` liberta o tabuleiro inicial (o DFS trabalha sempre sobre cópias) e a solução.
- O DFS liberta cada tabuleiro abandonado, os antecessores no sucesso e a pilha em ambos os casos.

Resultado: *All heap blocks were freed*, 0 erros (testado com soluções, sem solução e tabuleiros não quadrados).

### Bugs corrigidos no código fornecido
1. `invalidatePlay`: a linha era percorrida até `L` em vez de `C`. Com $L \ne C$ ficava incompleta ou acedia fora da matriz.
2. `lastplay` inicial era $(0,0)$ e `getNewBoardMove` salta casas $\le$ `lastplay`, por isso a casa $(0,0)$ nunca era testada. Passou a $(0,-1)$.
3. `queens.c`: aceitava $l_0 = L$ / $c_0 = C$ (fora do tabuleiro) e $T=0$. Agora exige $0 \le l_0 < L$, $0 \le c_0 < C$, $T \ge 1$.

Verificação: comparado com força bruta para todos os tabuleiros até $6\times 6$, todas as posições iniciais e $T \le \min(L,C)+1$ (1988 casos, 0 falhas).
