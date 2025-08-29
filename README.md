# Trab3 — Mini‑Máquina de Busca (Índice por Árvore Rubro‑Negra) *ATUALIZAR*
  
> Implementa **Indexador**, **PageRank** e **Processador de Consultas**.

## 👥 Equipe
- Gabriel Saymon ([@Gabriel-Saymon](https://github.com/Gabriel-Saymon))
- Larissa Fernandes ([@larissafernandesds](https://github.com/larissafernandesds))
- Leandro Frigini ([@LFrigini](https://github.com/LFrigini))
- Rafaela Fernanda ([@rafaxxix](https://github.com/rafaxxix))

---

## 🔎 Visão geral
O sistema constrói um índice de termos a partir dos arquivos em `pages/`, remove *stopwords*, calcula **PageRank** sobre o grafo de links e responde consultas (AND lógico entre termos), ordenando os resultados por **PageRank decrescente** e, em caso de empate, por **nome do arquivo** em ordem lexicográfica crescente.

**Componentes principais:**
- **Indexador (`indexador.c/.h`)** – usa **Árvore Rubro‑Negra (LLRB)** para mapear `termo → lista ordenada de docIDs (postings)`, sem duplicatas.
- **PageRank (`pagerank.c/.h`)** – *power method* com `alpha = 0.85`, `PR(0) = 1/n`, critério de parada `E < 1e-6`. Nós sem saída mantêm a própria massa: `PR_next[j] += alpha*PR_prev[j]` quando `outdeg(j)=0`.
- **Processador de consultas (`main.c`)** – lê consultas de `stdin`, normaliza termos, remove *stopwords*, intersecta as listas e imprime o resultado no formato exigido.

---

## 📦 Estrutura esperada do *dataset*
```
<DIR>/
├─ index.txt        # lista de nomes de arquivos (um por linha), relativos a pages/
├─ stopwords.txt    # lista de stopwords (uma por linha)
├─ graph.txt        # grafo dirigido das páginas
├─ pages/           # textos listados em index.txt
└─ searches.txt     # (opcional) consultas para testes, uma por linha
```
**Observação sobre `graph.txt`:** suportamos duas formas de linha:
```
src count dst1 dst2 ...   # se existir um número logo após src, é ignorado
src dst1 dst2 ...         # forma tradicional sem contador
```

---

## ⌨️ Compilação e execução
Requisitos: `gcc` (Ubuntu), `make` e Valgrind (para verificação de memória).

```bash
make            # gera o binário trab3
./trab <DIR>   # entra no modo interativo (lê consultas de stdin)
# Ex.: usar um arquivo de consultas:
./trab <DIR> < <DIR>/searches.txt
```

Alvos úteis do `Makefile`:
```bash
make run DIR=<DIR>    # executa com o dataset apontado em DIR (ex.: DIR=./dataset)
make val DIR=<DIR>    # valida com Valgrind (--leak-check=full)
make clean            # remove objetos e binário
```

---

## 🧾 Formato da saída
Para cada consulta (linha lida de `stdin`), o programa imprime **exatamente**:
```
search:<linha da consulta original>
pages:<nomes dos arquivos, em ordem>
pr:<valores de PageRank correspondentes, mesma ordem>
```
- **Ordenação**: PageRank decrescente; empate por **nome** crescente (lexicográfico).
- **Interseção**: apenas páginas que contêm **todos** os termos (AND lógico).

---

## 🧠 Regras de tokenização e índice
- Os **termos** são compostos por **letras**, **dígitos** e **hífen** (`-`).
- **Separadores**: espaço, tabulação e quebra de linha.
- **Sem acentos**; tudo convertido para **minúsculas**.
- **Stopwords** são ignoradas **no índice** e **nas consultas**.
- As *postings* (listas de docIDs) ficam **ordenadas** e **sem duplicatas** (checamos o último docID inserido para evitar repetição dentro do mesmo documento).

---

## 📐 PageRank — detalhes da implementação
- **Inicialização**: `PR(0) = 1/n` para todos os nós.
- **Iteração**: `PR_next[i] = (1 - alpha)/n + alpha * sum_{j→i} PR_prev[j]/outdeg(j)`;  
  se `outdeg(j) = 0`, **não** redistribuímos globalmente — **acrescentamos** `alpha * PR_prev[j]` **ao próprio j**.
- **Parada**: `E = (1/n) * sum_i |PR_next[i] - PR_prev[i]| < 1e-6`.
- **Complexidade por iteração**: O(|V| + |E|).

---

## 🧪 Testes rápidos
1. Garanta que **todos os arquivos** listados em `index.txt` existem dentro de `pages/`.
2. Rode:
   ```bash
   ./trab <DIR> < <DIR>/searches.txt > saida.txt
   ./trab exemplo < exemplo/searches.txt > saida.txt
   ```
3. Compare com o gabarito (se disponível):
   ```bash
   diff -u <DIR>/sol.txt saida.txt
   ```

---

## 🧯 Qualidade e conformidade
- Sem variáveis globais, sem `goto`.
- Checado com **Valgrind** — objetivo: zero *leaks* e zero *invalid reads/writes*.
- Saída **exatamente** no formato especificado (nada além das três linhas por consulta).

---

## 🗂️ Arquitetura do código (visão rápida)
- `main.c` — orquestra: carrega `index.txt`/`stopwords.txt`, indexa `pages/`, calcula PR e processa consultas.
- `indexador.c/.h` — índice por **Árvore Rubro‑Negra (LLRB)**; `processar_documentos(...)` varre os textos e insere termos.
- `pagerank.c/.h` — constrói adjacências de saída a partir de `graph.txt` e executa o *power method*.
- `stopwords.c/.h` — carrega e consulta *stopwords*.
- `entrada.c/.h` — utilitário para ler listas (`index.txt`), etc.
- `Makefile` — alvos: `all`, `run`, `val`, `clean`.

---

## 📄 Licença
Uso acadêmico. Se reutilizar, mantenha os créditos da equipe.
