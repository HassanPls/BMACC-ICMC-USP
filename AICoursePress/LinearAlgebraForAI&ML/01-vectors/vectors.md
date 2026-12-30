# Unit 1 · Chapter 1 — From Pixels to Vectors

**Curso:** Linear Algebra for AI and ML (AI Course Press)  

Anotações pessoais do Capítulo 1. O objetivo é entender como uma imagem vira um vetor de números e como funcionam as operações básicas nesse espaço.

---

## Ideia central

Uma imagem 2x2 vira uma lista de 4 números lidos linha por linha (da esquerda para a direita). Exemplo:

    [3, 3, 0, 2]

- Cada número é um escalar.
- A lista ordenada é um vetor.
- A dimensão é 4 (quantidade de posições).
- No projeto final a mesma ideia é usada com 64 posições (imagem 8x8).

A ordem importa: inverter o vetor muda a posição física do pixel e confunde o modelo.

---

## Vetor como seta

Com duas features (x, y), um vetor é uma seta da origem (0, 0) até o ponto. Coordenadas negativas indicam direção oposta.

Soma de vetores é feita componente a componente:

    u = (2, 1)
    v = (-1, 2)
    u + v = (1, 3)

---

## Escala e combinação linear

Multiplicar um vetor por um número multiplica cada entrada:

    2u = (4, 2)
    -1u = (-2, -1)   # inverte a direção

Uma soma do tipo 2u - v é uma combinação linear. Os coeficientes dizem quanto de cada vetor usar.

---

## Média

A média de dois vetores é uma combinação linear com pesos iguais:

    media = (A + B) / 2 = 0.5*A + 0.5*B

Em dígitos escritos à mão, a média de vários "7" gera um template borrado: traços comuns ficam escuros, os incomuns desaparecem.

---

## Exemplo resolvido (ponto médio)

Dois scans com posições Left e Right:

    Scan A: (6, 0)
    Scan B: (2, 8)

Passos:
1. Diferenca B - A = (-4, 8)
2. Metade da diferenca = (-2, 4)
3. A + (-2, 4) = (4, 4)
4. Conferindo por B: B - (-2, 4) = (4, 4)

Resultado: (4, 4).

A média só funciona se as posições corresponderem. Se um scanner lê invertido, é preciso reordenar antes.

---

## Resumo

- Imagem vira vetor linha por linha.
- Ordem dos componentes faz parte da representação.
- Soma e escala funcionam componente a componente.
- Combinação linear = pesos aplicados a vetores.
- Média = combinação com pesos 0.5 e 0.5.
- Coordenadas precisam estar alinhadas antes de combinar.

---

*Anotações pessoais de estudo. Conteúdo original do curso MATH1002 — AI Course Press.*