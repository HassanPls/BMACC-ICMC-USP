# Unit 1 · Chapter 4 — Matrices and Batches

**Curso:** Linear Algebra for AI and ML (AI Course Press)  

Anotações pessoais do Capítulo 4. O objetivo é entender como matrizes organizam lotes (batches) de exemplos, como funciona a multiplicação matriz-matriz (`@`), a transposição, o broadcasting de bias e o conceito de tensor.

---

## Ideia central

Um modelo pontua 3 documentos com 2 features cada. Precisamos de 2 notas por documento. Quantos números aparecem na saída?

Resposta: 3 × 2 = 6 números (uma matriz de resultados).

---

## Rotulando os eixos

Matriz `X` = exemplos nas linhas, features nas colunas.

    3 exemplos, 2 features -> shape 3 × 2

- Leia primeiro o número de linhas (exemplos).
- Em matemática: `Xᵢⱼ` = linha i, coluna j (começa em 1).
- Em NumPy: `X[0, 1]` = primeiro exemplo, segunda feature (começa em 0).

---

## Pesos (scorers) e forma de W

Um scorer com pesos `(2, -1)` gera um produto interno para cada linha de `X`.

Colocando um segundo scorer `(1, 3)` ao lado, como segunda coluna:

    W = [[2,  1],
         [-1, 3]]   -> shape 2 × 2

Cada entrada de `XW` cruza uma linha (exemplo) com uma coluna (scorer). Resultado: 6 scores.

Para a linha `(3, 1)`:
- scorer 1: 3×2 + 1×(-1) = 5
- scorer 2: 3×1 + 1×3 = 6

---

## Dimensões na multiplicação

    (n × d) @ (d × k) -> (n × k)

- `n`: exemplos (linhas de X)
- `d`: features (colunas de X, linhas de W) — precisa bater
- `k`: scorers/perguntas (colunas de W)

O `d` interno é o número de produtos somados para cada score. `n` e `k` rotulam os sobreviventes.

Em NumPy:
- `@` = multiplicação de matrizes (linha × coluna)
- `*` = multiplicação elemento a elemento

Cuidado: com matrizes quadradas, `@` e `*` rodam sem erro. Sempre confira uma entrada calculada à mão.

---

## Transpose

Transpor troca linhas por colunas: shape `(k × d)` vira `(d × k)`.

Se os scorers vêm armazenados com um por linha (tabela `k × d`), é preciso usar `W.T` para combinar com `X`:

    X @ W.T

Armadilha: quando `d == k` (tabela quadrada), o shape não muda ao transpor. Um teste de shape não pega o erro — só comparar um valor calculado à mão.

---

## Broadcasting de bias

Bias = um ajuste por saída (scorer).

Scores (3 × 2) + bias `[1, -2]` (shape 2):

    coluna 1 ganha +1
    coluna 2 ganha -2
    repetido em todas as linhas

Resultado: o mesmo shape `3 × 2`.

- Bias com shape `(2,)` ou `(1, 2)`: um ajuste por scorer (repetido nas linhas).
- Bias com shape `(3, 1)`: um ajuste por exemplo (repetido nas colunas).

Regra do NumPy: alinha as dimensões finais; dimensão igual a 1 é repetida.

Teste com contagens desiguais (ex.: 3 exemplos, 2 scorers) para que trocar os papéis fique visível.

---

## Tensores

Array multidimensional é chamado de tensor.

Batch de imagens coloridas tem 4 eixos:

    (exemplos, altura, largura, canais)

- Antes de `reshape`, rotule cada eixo.
- Achatar (flatten) uma imagem muda o endereço de cada pixel.
- Os passos seguintes precisam usar a mesma convenção de ordem.

---

## Exemplo resolvido

Dois scorers guardados como linhas:

    A = (2, 4)
    B = (1, 3)

Exemplo com features `(2, 1)`.

- Com `W.T` (correto): 2×2 + 1×4 = 8 e 2×1 + 1×3 = 5. Saída `(8, 5)`.
- Com `W` direto (errado): 2×2 + 1×1 = 5 e 2×4 + 1×3 = 11. Saída `(5, 11)`.

Ambas as tabelas têm shape 2 × 2 — só o cálculo manual revela o erro.

---

## Exercícios do capítulo

- `X` (5 × 4), `W` (4 × 3) -> `XW` tem shape 5 × 3 = 15 entradas.
- Produto linha por coluna em NumPy: `@`.
- Transposta de 3 × 2 vira 2 × 3.
- Bias para 5 × 3 (um por saída): vetor de comprimento 3.
- Para pesos quadrados, comparar um score calculado à mão pega a transposição errada.

---

## Resumo

- `X`: linhas = exemplos, colunas = features.
- `W`: linhas = features, colunas = scorers (ou transpor se guardado ao contrário).
- `@` faz produto matricial; `*` faz produto elemento a elemento.
- `(n × d) @ (d × k) -> (n × k)`; o `d` interno some.
- Transpor troca linhas e colunas.
- Quando os pesos são quadrados, shape não detecta transposição errada — verifique um valor à mão.
- Bias é um ajuste por saída; broadcasting alinha a última dimensão e repete.
- Bias por scorer tem forma `(k,)`; bias por exemplo tem forma `(n, 1)`.
- Tensor = array multidimensional; batch de imagens coloridas = 4 eixos `(n, h, w, c)`.
- Antes de achatar, saiba a ordem dos eixos (convenção de pixels).

---

*Anotações pessoais de estudo. Conteúdo original do curso MATH1002 — AI Course Press.*