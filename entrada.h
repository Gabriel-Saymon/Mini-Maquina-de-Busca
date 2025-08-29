#ifndef ENTRADA_H
#define ENTRADA_H

/**
 * @brief Estrutura de um nó da lista de adjacência
 */
typedef struct No No;


/**
 * @brief Estrutura de um vértice do grafo
 */
typedef struct Vertice Vertice;


/**
 * @brief Estrutura do grafo
 */
typedef struct Grafo Grafo;


/**
 * @brief Lê uma linha de tamanho arbitrário de um arquivo
 * 
 * @param f Ponteiro para o arquivo aberto
 * @return char* Linha lida (alocada dinamicamente, deve ser liberada)
 */ 
char* ler_linha(FILE* f);


/**
 * @brief Lê todas as linhas de um arquivo e retorna como vetor de strings
 * 
 * @param caminho Caminho do arquivo
 * @param qtd_linhas Saída: quantidade de linhas lidas
 * @return char** Vetor de strings alocadas dinamicamente (deve ser liberado com liberar_linhas)
 */
char** ler_arquivo_linhas(const char* caminho, int* qtd_linhas);


/**
 * @brief Libera um vetor de linhas alocado por ler_arquivo_linhas
 * 
 * @param linhas Vetor de strings
 * @param qtd Quantidade de strings
 */
void liberar_linhas(char** linhas, int qtd);


/**
 * @brief Lê um grafo a partir de um arquivo
 * 
 * @param caminho Caminho do arquivo graph.txt
 * @return Grafo* Grafo alocado dinamicamente (deve ser liberado com liberar_grafo)
 */
Grafo* ler_grafo(const char* caminho);


/**
 * @brief Libera toda a memória ocupada por um grafo
 * 
 * @param g Ponteiro para o grafo
 */
void liberar_grafo(Grafo* g);

#endif