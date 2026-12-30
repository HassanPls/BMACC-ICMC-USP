# Linear Algebra for AI and ML — Studying Notes & Practice

> **Status:** Em aprendizado ativo  
> **Curso:** MATH1002 — Free Course (AI Course Press · Applied mathematics)  
> **Foco:** Fundamentos de Álgebra Linear aplicados a Machine Learning e Deep Learning, com laboratórios práticos em Python/NumPy.

Este repositório/documento reúne meu progresso de estudos no curso **"Linear Algebra for AI and ML"**. O objetivo é registrar conceitos, exercícios práticos, notebooks e projetos enquanto aprendo — não se trata de material autoral do curso, mas de anotações e implementações pessoais baseadas no conteúdo estudado.

---

## Sobre o curso

O curso parte de uma pergunta simples — *"Como um computador diferencia um 3 de um 8 escrito à mão?"* — e constrói, ao longo de **20 capítulos**, **40 figuras interativas** e **24 laboratórios em Python**, a base matemática necessária para entender desde vetores e transformações lineares até PCA, atenção em transformers e classificação de dígitos.

- **Pré-requisitos:** aritmética básica, números negativos e equações simples (ex.: `2x + 1 = 7`). Não exige matrizes ou cálculo prévios.
- **Formato:** figuras interativas, quizzes, vídeos curtos (11 video lessons, < 1 min cada) e notebooks em Python.
- **Capstone:** classificação de 5.620 dígitos manuscritos com auditoria de erros por escritor.

---

## Estrutura do curso (o que estou estudando)

### Unidade 1 — Vetores e mapas
- De pixels a vetores
- Comprimento, distância e escala
- Produtos internos (dot products) e embeddings
- Matrizes e batches
- Transformações lineares
- **Projeto 1:** construir uma busca por similaridade

### Unidade 2 — Sistemas e ajuste de dados
- Resolução de sistemas lineares
- Span, rank e os quatro subespaços
- Coordenadas, determinantes e inversas
- Ortogonalidade e projeção
- Aprendendo uma reta a partir de dados
- **Projeto 2:** calibrar um sensor

### Unidade 3 — Decomposições matriciais
- Construção de base ortonormal (QR)
- Autovetores e mapas repetidos
- Covariância e formas quadráticas
- Decomposição em valores singulares (SVD)
- Análise de componentes principais (PCA)
- **Projeto 3:** comprimir uma imagem em escala de cinza

### Unidade 4 — Aprendizado com matrizes
- Condicionamento e regressão ridge
- Camadas neurais e gradientes
- Atenção como multiplicação de matrizes
- Adaptação de baixo rank (LoRA)
- Reconhecimento de dígitos manuscritos
- **Capstone:** classificar dígitos de novos escritores

---

## Conceitos-chave estudados

| Conceito | Definição resumida |
|----------|--------------------|
| **Escalar, vetor e matriz** | Um número, uma lista ordenada e um arranjo retangular de números. |
| **Coordenadas e dimensão** | Coeficientes que localizam um vetor em uma base; número de direções independentes. |
| **Transposta (`Aᵀ`)** | Lê colunas como linhas. `xᵀy` é escalar; `xyᵀ` é matriz. |
| **Normas (`‖x‖₂`, `‖A‖F`)** | Comprimento euclidiano e norma de Frobenius. |
| **Span, base e rank** | Combinações lineares, coleção independente que gera o espaço e nº de colunas independentes. |
| **Espaço nulo** | Entradas que mapeiam para zero. |
| **Ortogonal / ortonormal** | Produto interno zero; vetores de norma 1. |
| **Projeção e resíduo** | Ponto mais próximo no subespaço e a diferença até o alvo. |
| **QR** | Fatoração em colunas ortonormais e matriz triangular superior. |
| **Autovetor / autovalor** | Vetor não nulo que a matriz mapeia para múltiplo escalar de si mesmo. |
| **Covariância** | Dispersão conjunta assinada de duas medições (amostra com `n − 1`). |
| **SVD e `σ`** | Direções perpendiculares de entrada, alongamentos `σ` e direções perpendiculares de saída. |
| **PCA** | Direções perpendiculares de maior variância a partir de observações centradas. |
| **Gradiente** | Uma sensibilidade por entrada; aproxima a variação de primeira ordem da saída. |
| **Softmax** | Exponencia os scores e normaliza para pesos não negativos que somam 1. |
| **MSE** | Erro quadrático médio entre medido e predito. |
| **Centroide** | Média coordenada a coordenada de um conjunto de pontos (ex.: todos os exemplos de um dígito). |

---

## Projetos práticos

1. **Similarity Search** — ranquear documentos curtos sob três scores e explicar mudanças no vencedor.
2. **Calibrate a Sensor** — ajustar uma reta, introduzir feature redundante e testar extrapolação.
3. **Compress a Grayscale Image** — escolher um rank sob limite de armazenamento e reportar erro de reconstrução.
4. **Classify Digits from New Writers (Capstone)** — auditar um classificador PCA em 5.620 dígitos manuscritos e explicar seus erros.

---

## Fontes e referências do curso

O curso se baseia em cursos universitários de álgebra linear, textos de matemática aplicada, pesquisa original e documentação de bibliotecas:

- Boyd & Vandenberghe — *Introduction to Applied Linear Algebra*
- Strang — *MIT 18.06SC* e *MIT 18.065 (Lecture 6)*
- Stanford CS229 — *Linear Algebra Review*
- Deisenroth, Faisal & Ong — *Mathematics for Machine Learning*
- Dive into Deep Learning — *Linear algebra*
- scikit-learn — *Cosine similarity*, *PCA*, *Ridge*
- Mikolov et al. (2013) — *Efficient Estimation of Word Representations*
- NumPy — *Matrix multiplication*, *Broadcasting*, *solve*, *lstsq*, *QR*, *eigh*, *SVD*, *Condition number*, *Moore–Penrose inverse*
- Eckart & Young (1936) — *The approximation of one matrix by another of lower rank*
- PyTorch — *Linear*
- Vaswani et al. (2017) — *Attention Is All You Need*
- Hu et al. (2021) — *LoRA*
- Alpaydin & Kaynak (1998) — *Optical Recognition of Handwritten Digits* (UCI ML Repository, CC BY 4.0)

---

## Nota de transparência

- Este material é **registro pessoal de estudo**, não uma reprodução oficial do curso.
- Os conceitos, figuras e projetos citados pertencem ao curso **MATH1002 — AI Course Press**.
- As implementações em Python/NumPy presentes nos notebooks são fruto do meu aprendizado prático ao longo dos capítulos.

---

## Licença / uso

Uso pessoal e educacional. Para o conteúdo original do curso, consulte a plataforma oficial do **AI Course Press**.