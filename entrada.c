#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "entrada.h"


/**
 * @brief Estrutura de um nó da lista de adjacência
 */
struct No
{
    char*  doc;
    struct No* prox;
};


/**
 * @brief Estrutura de um vértice do grafo
 */
struct Vertice 
{
    char* doc;
    No* adj;
};


/**
 * @brief Estrutura do grafo
 */
struct Grafo
{
    Vertice* vertices;
    int qtd_vertices;
};


/**
 * @brief Lê uma linha de tamanho arbitrário de um arquivo
 * 
 * @param f Ponteiro para o arquivo aberto
 * @return char* Linha lida (alocada dinamicamente, deve ser liberada)
 */ 
char* ler_linha(FILE* f) { // Função auxiliar: lê uma linha de tamanho arbitrário
    char* linha = NULL;
    size_t len = 0;
    ssize_t nread = getline(&linha, &len, f);


    if (nread == -1) {
        free(linha);
        return NULL;
    }
    // remove '\n' e '\r' no final, se houver
    while (nread > 0 && (linha[nread-1] == '\n' || linha[nread-1] == '\r')) {
        linha[--nread] = '\0';
    }
    return linha;
}


/**
 * @brief Lê todas as linhas de um arquivo e retorna como vetor de strings
 * 
 * @param caminho Caminho do arquivo
 * @param qtd_linhas Saída: quantidade de linhas lidas
 * @return char** Vetor de strings alocadas dinamicamente (deve ser liberado com liberar_linhas)
 */
char** ler_arquivo_linhas(const char* caminho, int* qtd_linhas)
{
    FILE* f = fopen(caminho, "r"); 
    if (!f) {
        //fprintf(stderr, "Erro ao abrir arquivo: %s\n", caminho);
        exit(EXIT_FAILURE);
    }

    int capacidade = 128;
    char** linhas = malloc(capacidade * sizeof(char*));
    if (!linhas) {
        //fprintf(stderr, "Erro de memória em ler_arquivo_linhas.\n");
        fclose(f);
        exit(EXIT_FAILURE);
    }

    int count = 0;
    char* linha;
    while ((linha = ler_linha(f)) != NULL)
    {
        if (count >= capacidade)
        {
            capacidade *= 2;
            char** temp = realloc(linhas, capacidade * sizeof(char*));
            if (!temp)
            {
                for (int i = 0; i < count; i++) free(linhas[i]);
                free(linhas);
                fclose(f);
                exit(EXIT_FAILURE);
            }
            linhas = temp;
        }
        linhas[count++] = linha;
    }

    fclose(f);
    *qtd_linhas = count;
    return linhas;
}


/**
 * @brief Libera um vetor de linhas alocado por ler_arquivo_linhas
 * 
 * @param linhas Vetor de strings
 * @param qtd Quantidade de strings
 */
void liberar_linhas(char** linhas, int qtd)
{
    for (int i = 0; i < qtd; i++)
        free(linhas[i]);
    free(linhas);
}


/**
 * @brief Lê um grafo a partir de um arquivo
 * 
 * @param caminho Caminho do arquivo graph.txt
 * @return Grafo* Grafo alocado dinamicamente (deve ser liberado com liberar_grafo)
 */
Grafo* ler_grafo(const char* caminho)
{
    int qtd_linhas;
    char** linhas = ler_arquivo_linhas(caminho, &qtd_linhas);

    Grafo* g = malloc(sizeof(Grafo));
    g->vertices = malloc(qtd_linhas * sizeof(Vertice));
    g->qtd_vertices = qtd_linhas;

    for (int i = 0; i < qtd_linhas; i++)
    {
        char* linha = linhas[i];

        // Primeiro token é o documento
        char* token = strtok(linha, " ");
        g->vertices[i].doc = strdup(token);
        g->vertices[i].adj = NULL;

        // Próximos tokens são os adjacentes
        token = strtok(NULL, " ");
        while (token) {
            No* novo = malloc(sizeof(No));
            novo->doc = strdup(token);
            novo->prox = g->vertices[i].adj;
            g->vertices[i].adj = novo;
            token = strtok(NULL, " ");
        }
    }

    liberar_linhas(linhas, qtd_linhas);
    return g;
}


/**
 * @brief Libera toda a memória ocupada por um grafo
 * 
 * @param g Ponteiro para o grafo
 */
void liberar_grafo(Grafo* g)
{
    for (int i = 0; i < g->qtd_vertices; i++)
    {
        free(g->vertices[i].doc);
        No* atual = g->vertices[i].adj;
        while (atual) {
            No* tmp = atual;
            atual = atual->prox;
            free(tmp->doc);
            free(tmp);
        }
    }
    free(g->vertices);
    free(g);
}