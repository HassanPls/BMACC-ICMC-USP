# Unit 1 · Chapter 2 — Length, Distance and Scale

**Curso:** Linear Algebra for AI and ML (AI Course Press)  

Anotações pessoais do Capítulo 2. O objetivo é entender as diferentes normas (L1, L2, L∞), como elas mudam rankings de distância e por que a escala das features importa.

---

## Ideia central

Qual de dois possíveis matches de busca vem primeiro?
- Um erra pouco em vários lugares.
- O outro acerta quase tudo, mas tem um erro grande em um único lugar.

A resposta depende da **norma** (régua de distância) escolhida e da **escala** das features.

---

## Deslocamento e distância euclidiana (L2)

Deslocamento de p até q é `q - p`.

    p = (1, 1)
    q = (4, 5)
    q - p = (3, 4)

Pitágoras dá a distância em linha reta:

    ||x||₂ = √(3² + 4²) = 5

Fórmula geral:

    ||x||₂ = √(x₁² + x₂² + ... + xₙ²)

Toda potência ao quadrado é não negativa, então movimentos opostos não se cancelam.

---

## Norma L1 (Manhattan)

Soma dos valores absolutos. É como andar por quarteirões numa grade:

    (3, 4) -> |3| + |4| = 7

No mesmo exemplo: L1 = 7.

---

## Norma infinita (L∞)

Maior valor absoluto entre as componentes:

    (3, 4) -> max(3, 4) = 4

No mesmo exemplo: L∞ = 4.

---

## Comparando as três normas no mesmo ponto

Para o deslocamento (3, 4):

    L1  = 7
    L2  = 5
    L∞  = 4

A diagonal (L2) economiza distância em relação ao caminho pelas ruas (L1). O maior lado (L∞) é um limite inferior para a diagonal.

---

## Mudar a regra pode inverter o ranking

Compare offsets (3, 0) e (2, 2):

    L1:  3       e 4      -> (3, 0) vence
    L2:  3       e √8     -> (2, 2) vence  (√8 ≈ 2.83)

A L2 eleva ao quadrado e dá mais peso a um erro grande concentrado. Já a L1 trata erros linearmente.

**Escolha a distância que reflete quais erros importam no seu problema.**

---

## Truque do quadrado

Para apenas ordenar (ranking), basta comparar distâncias euclidianas ao quadrado:

- 9 vs 8  é equivalente a  3 vs √8
- A raiz preserva a ordem de números não negativos.

Mas para reportar/interpretar o valor final, tire a raiz — para voltar às unidades originais.

---

## A unidade escolhe o seu vizinho

Dois candidatos com diferenças em relação a uma query:

    A = (1 hora, 4 pontos)
    B = (2 horas, 1 ponto)

Em horas (números crus):

    ||A|| = √(1² + 4²) = √17 ≈ 4.123
    ||B|| = √(2² + 1²) = √5  ≈ 2.236
    -> B vence

Em minutos (1 hora = 60 minutos):

    A = (60, 4)   -> √(60² + 4²) ≈ 60.13
    B = (120, 1)  -> √(120² + 1²) ≈ 120.00
    -> A vence

Nenhum objeto mudou, só a unidade. A métrica L2 não é invariante à escala.

---

## O ponto exato de troca

Seja t o fator de conversão (minutos por hora):

    A² = t² + 16
    B² = 4t² + 1

A vence quando:

    t² + 16 < 4t² + 1
    15 < 3t²
    t² > 5
    t > √5 ≈ 2.236

Em horas (t = 1 < √5): B vence.  
Em minutos (t = 60 > √5): A vence.

---

## Como resolver isso na prática

Uma escolha defensável é dividir cada feature pelo seu **espalhamento típico medido nos exemplos de treino**:

- Subtrair uma média comum move os dois pontos igualmente e cancela na diferença.
- Dividir por uma escala muda a distância.
- Feature constante tem espalhamento zero: descarte ou defina uma escala fixa segura.
- Guarde todas as escalas ajustadas para reutilizar em exemplos futuros.

Regra de ouro: **as escalas devem vir sempre do conjunto de treino**, nunca do teste. Estimar escalas nos dados de teste deixa a distribuição deles influenciar o modelo (vazamento de dados).

---

## Exemplo resolvido

Dois pontos de referência com offsets de uma query:

    Ponto A = (3, 3)
    Ponto B = (5, 0)

Calculando cada norma:

    L1:   6  vs 5       -> B vence
    L2²: 18  vs 25      -> A vence
    L∞:   3  vs 5       -> A vence

Se cada eixo precisa ficar dentro de 4 unidades, só A se qualifica — a norma infinita codifica diretamente esse requisito. Um orçamento total de deslocamento pediria outra regra.

---

## Exercício rápido

Dois vetores diferem por (-6, 8). Qual a distância euclidiana?

    6² + 8² = 36 + 64 = 100
    √100 = 10

Resposta: 10.

---

## Resumo

- Deslocamento = q - p. Distância euclidiana = norma L2 = √(soma dos quadrados).
- L1 = soma dos valores absolutos (caminho por quarteirões).
- L∞ = maior valor absoluto (pior coordenada isolada).
- Cada norma pode dar um ranking diferente para os mesmos pontos.
- Comparar distâncias ao quadrado preserva o ranking; para reportar, tire a raiz.
- A escala das features muda quem é o vizinho mais próximo.
- Padronize features usando o espalhamento medido no treino.
- Subtrair uma média comum não altera a diferença entre dois pontos.
- Escolha a norma conforme o tipo de erro que importa na sua aplicação.

---

*Anotações pessoais de estudo. Conteúdo original do curso MATH1002 — AI Course Press.*