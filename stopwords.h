#ifndef STOPWORDS_H
#define STOPWORDS_H

/**
 * @brief Estrutura que armazena stopwords usando tabela hash.
 */
typedef struct Stopwords Stopwords;

/**
 * @brief Carrega stopwords de um arquivo para a estrutura Stopwords.
 * 
 * Cada linha do arquivo deve conter uma palavra de stopword. As palavras são armazenadas em lowercase.
 * 
 * @param caminho Caminho do arquivo de stopwords
 * @return Ponteiro para a estrutura Stopwords criada. Deve ser liberado com liberar_stopwords().
 */
Stopwords* carregar_stopwords(const char* caminho);

/**
 * @brief Verifica se um termo é uma stopword.
 * 
 * A verificação é case-insensitive (todas as palavras são convertidas para lowercase).
 * 
 * @param sw Estrutura Stopwords
 * @param termo Palavra a ser verificada
 * @return 1 se for stopword, 0 caso contrário
 */
int eh_stopword(Stopwords* sw, const char* termo);

/**
 * @brief Libera a memória ocupada pela estrutura Stopwords.
 * 
 * @param sw Estrutura Stopwords a ser liberada
 */
void liberar_stopwords(Stopwords* sw);

#endif