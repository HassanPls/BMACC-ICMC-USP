# Exercício Prático: Árvore AVL (Rotações e Representação)

**Disciplina:** SCC0223 / SCC223 - Estruturas de Dados I  
**Objetivo:** Praticar o cálculo do Fator de Balanceamento ($FB = h_{esq} - h_{dir}$), a aplicação das 4 rotações (Simples à Direita, Simples à Esquerda, Dupla Esquerda-Direita e Dupla Direita-Esquerda) e as formas de representação da árvore.

---

## Parte 1: Simulação Passo a Passo (Inserções)

Considere uma **Árvore AVL inicialmente vazia**. Insira, na ordem exata apresentada abaixo, as seguintes chaves inteiras:

$$\text{Sequência de Inserção: } \quad 30, \quad 20, \quad 10, \quad 40, \quad 50, \quad 35, \quad 25, \quad 22$$

**O que você deve fazer:**
1. Desenhe o estado da árvore após cada inserção.
2. Indique o **Fator de Balanceamento ($FB$)** de cada nó.
3. Sempre que ocorrer desbalanceamento ($FB = +2$ ou $FB = -2$), identifique:
   * O **nó crítico** (nó mais jovem/profundo desbalanceado);
   * O **tipo de rotação** aplicada;
   * O desenho da árvore **logo após** a rotação.

---

## Parte 2: Simulação de Remoções

Partindo da árvore final obtida ao término da **Parte 1**, execute as seguintes remoções na ordem indicada (utilizando o **sucessor em-ordem**, ou seja, o menor elemento da subárvore direita, quando o nó tiver 2 filhos):

$$\text{Sequência de Remoção: } \quad 10, \quad 30$$

**O que você deve fazer:**
1. Mostre a remoção estilo ABB.
2. Atualize os Fatores de Balanceamento na volta da recursão e aplique a rotação necessária caso algum nó fique desbalanceado.

---

## Parte 3: Representação da Árvore Final

Com base na árvore resultante ao final da **Parte 2**, escreva suas três representações clássicas:

1. **Representação Aninhada (Parênteses / Chaves):** no formato `{raiz, {subárvore_esq}, {subárvore_dir}}` (use `{}` para subárvore vazia se um nó tiver apenas um filho).
2. **Percursos em Profundidade:** liste a sequência de chaves para:
   * Pré-Ordem (R-E-D)
   * Em-Ordem (E-R-D)
   * Pós-Ordem (E-D-R)
3. **Representação Sequencial Estática (em Array):** preencha um vetor (índice começando em `0`, onde filho esquerdo $= 2i + 1$ e filho direito $= 2i + 2$), indicando com `-` as posições vazias.

---
---

# Gabarito Comentado (Confira apenas após tentar resolver!)

## Respostas da Parte 1 (Inserções)

* **Inserir `30`, `20`:**
  * Raiz `30` ($FB = +1$), filho esquerdo `20` ($FB = 0$). Árvore balanceada.

* **Inserir `10`:**
  * Entra à esquerda de `20`.
  * Fatores antes da rotação: `30` ($FB = +2$), `20` ($FB = +1$), `10` ($FB = 0$).
  * **Desbalanceamento no nó `30` ($FB = +2$, filho `20` com $FB = +1$):** Sinais iguais e positivos $\rightarrow$ **Rotação Simples à Direita** em `30`.
  * **Árvore resultante:** Raiz `20` ($FB = 0$), esquerdo `10` ($FB = 0$), direito `30` ($FB = 0$).

* **Inserir `40`:**
  * Entra à direita de `30`.
  * Fatores: `20` ($FB = -1$), `10` ($FB = 0$), `30` ($FB = -1$), `40` ($FB = 0$). Balanceada.

* **Inserir `50`:**
  * Entra à direita de `40`.
  * Fatores antes da rotação: `20` ($FB = -2$), `30` ($FB = -2$), `40` ($FB = -1$), `50` ($FB = 0$).
  * **Nó mais jovem desbalanceado é `30` ($FB = -2$, filho `40` com $FB = -1$):** Sinais iguais e negativos $\rightarrow$ **Rotação Simples à Esquerda** em `30`.
  * **Árvore resultante:**
    * Raiz: `20` ($FB = -1$)
    * Filho esq de `20`: `10` ($FB = 0$)
    * Filho dir de `20`: `40` ($FB = 0$), com filhos `30` ($FB = 0$) e `50` ($FB = 0$).

* **Inserir `35`:**
  * Entra à direita de `30`.
  * Fatores antes da rotação: `20` ($FB = -2$), `40` ($FB = +1$), `30` ($FB = -1$), `35` ($FB = 0$), `50` ($FB = 0$).
  * **Desbalanceamento no nó `20` ($FB = -2$, filho `40` com $FB = +1$):** Sinais opostos, `20` negativo $\rightarrow$ **Rotação Dupla Direita-Esquerda** em `20`:
    1. Rotação Simples à Direita em `40` (`30` sobe, `40` desce para a direita de `30`, `35` vira filho esquerdo de `40`).
    2. Rotação Simples à Esquerda em `20` (`30` vira a nova raiz geral, `20` vira filho esquerdo de `30`).
  * **Árvore resultante:**
    * Raiz: `30` ($FB = 0$)
    * Subárvore esquerda de `30`: `20` ($FB = +1$), filho esq `10` ($FB = 0$).
    * Subárvore direita de `30`: `40` ($FB = 0$), filhos `35` ($FB = 0$) e `50` ($FB = 0$).

* **Inserir `25`:**
  * Entra à direita de `20`.
  * Fatores: `30` ($FB = 0$), `20` ($FB = 0$, filhos `10` e `25`), `40` ($FB = 0$, filhos `35` e `50`). Árvore perfeitamente balanceada!

* **Inserir `22`:**
  * Entra à esquerda de `25`.
  * Fatores: `30` ($FB = +1$), `20` ($FB = -1$), `10` ($FB = 0$), `25` ($FB = +1$), `22` ($FB = 0$), `40` ($FB = 0$), `35` ($FB = 0$), `50` ($FB = 0$).
  * Todos os nós possuem $FB \in \{-1, 0, +1\}$. Nenhuma rotação necessária.

---

## Respostas da Parte 2 (Remoções)

* **Remover `10` (nó folha):**
  * Remove `10` (filho esquerdo de `20`).
  * Atualizando FBs na volta:
    * Nó `20` passa a ter filho esquerdo `NULL` ($h = -1$) e filho direito `25` ($h = 1$) $\rightarrow$ **$FB(20) = -1 - 1 = -2$**!
  * **Desbalanceamento no nó `20` ($FB = -2$, filho direito `25` com $FB = +1$):** Sinais opostos, `20` negativo $\rightarrow$ **Rotação Dupla Direita-Esquerda** em `20`:
    1. Rotação Simples à Direita em `25` (`22` sobe, `25` vira filho direito de `22`).
    2. Rotação Simples à Esquerda em `20` (`22` assume o lugar de `20`, `20` vira filho esquerdo de `22`).
  * **Árvore resultante:**
    * Raiz: `30` ($FB = 0$)
    * Filho esq de `30`: `22` ($FB = 0$), com filhos `20` ($FB = 0$) e `25` ($FB = 0$).
    * Filho dir de `30`: `40` ($FB = 0$), com filhos `35` ($FB = 0$) e `50` ($FB = 0$).

* **Remover `30` (nó com 2 filhos):**
  * Substitui `30` pelo menor da subárvore direita (`35`), e remove o nó folha `35` (filho esquerdo de `40`).
  * Atualizando FBs na volta:
    * Nó `40` fica apenas com filho direito `50` $\rightarrow$ $FB(40) = -1$.
    * Nova raiz `35` fica com subárvore esquerda de altura 1 (`22`) e direita de altura 1 (`40`) $\rightarrow$ $FB(35) = 0$.
  * Árvore permanece balanceada!

---

## Respostas da Parte 3 (Representações da Árvore Final)

Árvore final: raiz `35`, esquerda `22` (filhos `20` e `25`), direita `40` (filho esquerdo vazio, filho direito `50`).

1. **Representação Aninhada:**
   `{35, {22, {20}, {25}}, {40, {}, {50}}}`

2. **Percursos em Profundidade:**
   * **Pré-Ordem:** `35, 22, 20, 25, 40, 50`
   * **Em-Ordem:** `20, 22, 25, 35, 40, 50` *(sempre crescente!)*
   * **Pós-Ordem:** `20, 25, 22, 50, 40, 35`

3. **Representação em Array (Índices 0 a 6):**
   * Índice `0` (raiz): `35`
   * Índice `1` ($2\cdot 0 + 1$): `22`
   * Índice `2` ($2\cdot 0 + 2$): `40`
   * Índice `3` ($2\cdot 1 + 1$): `20`
   * Índice `4` ($2\cdot 1 + 2$): `25`
   * Índice `5` ($2\cdot 2 + 1$): `-` *(vazio)*
   * Índice `6` ($2\cdot 2 + 2$): `50`
   * **Vetor:** `[ 35 | 22 | 40 | 20 | 25 | - | 50 ]`