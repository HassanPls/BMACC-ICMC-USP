# Unit 1 · Chapter 3 — Dot Products and Embeddings

**Curso:** Linear Algebra for AI and ML (AI Course Press)  

Anotações pessoais do Capítulo 3. O objetivo é entender o produto interno (dot product), o seu significado geométrico (cosseno e projeção) e como ele é usado em embeddings e buscas por similaridade.

---

## Ideia central

Uma nota curta e um relatório longo repetem as mesmas ideias. O relatório maior deve receber a pontuação de match mais alta?

A resposta depende do que o **comprimento do vetor** significa. O produto interno cresce com o tamanho; o cosseno ignora o tamanho e mede apenas a direção.

---

## Produto interno (dot product)

Duas coordenadas medem relevância para álgebra e biologia:

    Query (preferência): q = (2, -1)
    Documento:           d = (3, 4)

Multiplicar entradas correspondentes e somar:

    qᵀd = 2 × 3 + (-1) × 4 = 6 - 4 = 2

O sobrescrito T transforma coluna em linha.

Dobrar o documento dobra a pontuação (2 -> 4). Isso faz sentido para utilidade total, mas se repetições deveriam ter pouco efeito, precisamos de uma forma de comparar apenas direções.

---

## Interpretação geométrica: sombra (projeção)

Um ângulo mede uma rotação. θ (teta) é o símbolo do ângulo.

Para vetores não nulos:

    qᵀd = ||q|| × ||d|| × cos(θ)

Imagem mental: o segundo vetor projeta uma "sombra" perpendicular sobre a linha do primeiro. O comprimento com sinal da sombra é `||d|| cos θ`. Multiplicar por `||q||` dá `qᵀd`.

- Ângulo de 0°: cos = 1 -> sombra máxima positiva.
- Ângulo de 90°: cos = 0 -> sombra zero -> vetores ortogonais.
- Ângulo de 180°: cos = -1 -> sombra máxima negativa -> vetores opostos.

A identidade também sai expandindo `||q - d||²` e comparando com a lei dos cossenos: os termos cruzados dão `-2qᵀd` de um lado e `-2||q||||d|| cos θ` do outro.

---

## Normalizar antes de buscar

Dividir cada vetor não nulo pelo seu comprimento produz um vetor unitário. O produto interno entre unitários é a **similaridade de cosseno**, entre -1 e 1.

- Rescalar por número positivo não altera o cosseno (numerador e denominador são multiplicados pelo mesmo fator).
- O vetor zero não tem direção. Tratar explicitamente (ex.: retornar mensagem de query vazia).

---

## Dot product vs. Cosine: um exemplo

Query: `(1, 0)`. Documento A: `(1, 0)`. Documento B: `(3, 4)`.

    Dot:
      A · q = 1
      B · q = 3          -> B vence (porque é 5x maior)

    Cosine:
      A: 1 / (1 × 1) = 1
      B: 3 / (5 × 1) = 0.6 -> A vence

B tem comprimento 5. Dividindo por esse comprimento, o cosseno de B vira 0.6; A mantém 1. Mudando a escala de B por um fator t positivo, o dot score é multiplicado por t, mas o cosseno não muda.

---

## Equivalência cosseno <-> distância euclidiana (em vetores unitários)

Em vetores unitários:

    ||a - b||² = 2 - 2 cos(θ)

Como a função é decrescente no cosseno, maximizar o cosseno é o mesmo que minimizar a distância euclidiana. Isso serve como teste prático de implementação: se você normalizar os vetores, os dois rankings têm que ser idênticos.

Exemplo com q = (1, 0), A = (0.8, 0.6), B = (0, 1):

    Cossenos:  A = 0.8,  B = 0
    Dist²:     A = 0.4,  B = 2
    Ambos preferem A.

---

## Embeddings

Um embedding é uma representação vetorial aprendida ou atribuída a um item.

- Modelos de word-vectors aprendem a partir de padrões de uso.
- Uma coordenada real pode combinar muitas propriedades ao mesmo tempo.
- Um cosseno alto diz o que **aquela representação específica** considera similar.
- É preciso validar o ranking com exemplos que pessoas consideram relevantes — a métrica sozinha não garante relevância real.

---

## Exercícios do capítulo

Dot product de `(2, -3, 1)` e `(4, 2, 5)`:

    2×4 + (-3)×2 + 1×5 = 8 - 6 + 5 = 7

Vetores não nulos com dot product zero têm ângulo de 90° (cosseno zero).

Multiplicar uma entrada por 3 não muda o cosseno (numerador e denominador triplicam).

Distância ao quadrado entre vetores unitários opostos = 4 (distância 2, ao quadrado 4).

Query zero é caso especial: a direção é indefinida (normalizar exigiria divisão por zero).

---

## Resumo

- Dot product: multiplica entradas correspondentes e soma; cresce com o comprimento.
- Geometricamente: `qᵀd = ||q|| ||d|| cos θ`, a sombra de um vetor sobre o outro.
- Ortogonal = dot product zero (90°).
- Normalizar (dividir pela norma) dá cosseno entre -1 e 1 e elimina o efeito de escala positiva.
- Em vetores unitários, cosseno máximo = distância euclidiana mínima (`||a-b||² = 2 - 2cos θ`).
- Dot product pode inverter o ranking quando os comprimentos diferem; cosseno não.
- Embedding = vetor que representa um item; cosseno mede a similaridade segundo aquele modelo.
- Validar o ranking com julgamento humano, não só com a métrica.
- Vetor zero não tem direção: tratar separadamente.

---

*Anotações pessoais de estudo. Conteúdo original do curso MATH1002 — AI Course Press.*