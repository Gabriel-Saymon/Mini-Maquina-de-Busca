#ifndef INDEXADOR_H
#define INDEXADOR_H

#include <stddef.h>

/**
 * @brief Estrutura que representa um termo no índice invertido.
 */
typedef struct NoTermo
{
    char* termo;       // termo normalizado (minúsculo)
    int*  docs;        // docIDs em ordem crescente, sem duplicatas
    int   qtd_docs;    // usados
    int   cap_docs;    // capacidade
    struct NoTermo* prox; // mantido só por compatibilidade binária (não usado)
} NoTermo;


/**s
 * @brief Estrutura opaca que representa o índice invertido.
 * 
 * Internamente, é implementado como uma árvore rubro-negra.
 */
typedef struct RBIndex HashIndex; // estrutura opaca


/**
 * @brief Cria um índice invertido vazio.
 *
 * @param tamanho Parâmetro ignorado (preservado por compatibilidade).
 * @return HashIndex* Ponteiro para o índice criado.
 */
HashIndex* criar_indexador(int tamanho /*ignorado*/);


/**
 * @brief Insere um termo associado a um documento no índice invertido.
 *
 * Se o termo já existir, apenas adiciona o doc_id na lista (sem duplicar).
 *
 * @param h Ponteiro para o índice.
 * @param termo Termo a ser inserido (string já normalizada).
 * @param doc_id ID do documento onde o termo aparece.
 */
void inserir_termo(HashIndex* h, const char* termo, int doc_id);


/**
 * @brief Busca um termo no índice invertido.
 *
 * @param h Ponteiro para o índice.
 * @param termo Termo a ser procurado (string normalizada).
 * @return NoTermo* Ponteiro para a estrutura do termo, ou NULL se não encontrado.
 */
NoTermo* buscar_termo(HashIndex* h, const char* termo);


/**
 * @brief Libera toda a memória associada ao índice invertido.
 *
 * @param h Ponteiro para o índice.
 */
void liberar_indexador(HashIndex* h);


/**
 * @brief Processa um conjunto de documentos e insere seus termos no índice.
 *
 * Para cada documento listado em `docs`, abre o arquivo correspondente
 * (na pasta indicada), tokeniza seu conteúdo, normaliza os termos e insere
 * no índice, ignorando stopwords.
 *
 * @param indexador Ponteiro para o índice.
 * @param docs Vetor de nomes de arquivos (documentos).
 * @param n_docs Quantidade de documentos.
 * @param pasta Caminho da pasta onde estão os documentos.
 * @param sw Ponteiro para a estrutura de stopwords (pode ser NULL).
 */

struct Stopwords;
void processar_documentos(HashIndex* indexador, char** docs, int n_docs,
                          const char* pasta, struct Stopwords* sw); // Usado pela etapa de indexação (mesma assinatura usada antes)

#endif
