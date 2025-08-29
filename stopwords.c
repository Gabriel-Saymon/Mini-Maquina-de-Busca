#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "stopwords.h"

#define LOAD_FACTOR 0.70 /**< Fator de carga para redimensionamento da tabela hash */

/**
 * @brief Estrutura interna que armazena a tabela hash de stopwords.
 */
struct Stopwords
{
    char **table; /**< Tabela hash com palavras */
    int cap;      /**< Capacidade da tabela (potência de 2) */
    int size;     /**< Número de palavras armazenadas */
};


/**
 * @brief Duplica uma string alocando memória.
 * 
 * @param s String a ser duplicada
 * @return Ponteiro para nova string alocada
 */
static char* sw_strdup(const char* s)
{
    size_t n=strlen(s)+1;
    char* p=(char*)malloc(n);
    if(!p){ perror("malloc"); exit(EXIT_FAILURE); }
    memcpy(p,s,n);
    return p;
}

/**
 * @brief Função hash DJB2 para strings curtas.
 * 
 * @param s String de entrada
 * @return Hash calculado
 */
static unsigned long sw_hash_djb2(const char* s)
{
    unsigned long h=5381; 
    int c;
    while((c=(unsigned char)*s++)) 
        h=((h<<5)+h)+c; // h*33 + c
    return h;
}


/**
 * @brief Insere palavra na tabela hash interna.
 * 
 * Retorna 1 se inseriu, 0 se já existia.
 */
static int sw_insert_internal(const char* word, char** table, int cap)
{
    int mask = cap - 1;
    unsigned long h = sw_hash_djb2(word);
    int pos = (int)(h & mask);

    while(table[pos]){
        if(strcmp(table[pos], word)==0) return 0; // duplicata
        pos = (pos + 1) & mask;
    }
    table[pos] = sw_strdup(word);
    return 1;
}


/**
 * @brief Redimensiona a tabela hash dobrando sua capacidade.
 */
static void sw_resize(Stopwords* sw)
{
    int new_cap = sw->cap * 2;
    char** new_table = (char**)calloc(new_cap, sizeof(char*));
    if(!new_table){ perror("calloc"); exit(EXIT_FAILURE); }

    for(int i=0;i<sw->cap;i++){
        char* s = sw->table[i];
        if(!s) continue;
        int mask = new_cap - 1;
        unsigned long h = sw_hash_djb2(s);
        int pos = (int)(h & mask);
        while(new_table[pos]) pos = (pos + 1) & mask;
        new_table[pos] = s;
    }
    free(sw->table);
    sw->table = new_table;
    sw->cap = new_cap;
}


/**
 * @brief Converte string para lowercase in-place.
 */
static void to_lower_inplace(char* s){
    for(unsigned char* p=(unsigned char*)s; *p; ++p) 
        *p=(unsigned char)tolower(*p);
}


/**
 * @brief Insere palavra na estrutura Stopwords.
 */
static void sw_insert(Stopwords* sw, const char* raw)
{
    if(!raw || !*raw) return;
    char buf[512];
    size_t L = strlen(raw);
    if(L >= sizeof(buf)) L = sizeof(buf)-1;
    memcpy(buf, raw, L); buf[L]='\0';
    to_lower_inplace(buf);

    if((double)sw->size / sw->cap > LOAD_FACTOR) sw_resize(sw);
    int inserted = sw_insert_internal(buf, sw->table, sw->cap);
    if(inserted) sw->size++;
}


/**
 * @brief Carrega stopwords de arquivo para a estrutura Stopwords.
 */
Stopwords* carregar_stopwords(const char* caminho)
{
    FILE* f = fopen(caminho,"r");
    if(!f){ fprintf(stderr,"Erro ao abrir stopwords: %s\n", caminho); exit(EXIT_FAILURE); }

    Stopwords* sw = (Stopwords*)malloc(sizeof(Stopwords));
    if(!sw){ perror("malloc"); exit(EXIT_FAILURE); }
    sw->cap = 1024;
    sw->size = 0;
    sw->table = (char**)calloc(sw->cap, sizeof(char*));
    if(!sw->table){ perror("calloc"); exit(EXIT_FAILURE); }

    char buf[512];
    while(fgets(buf,sizeof(buf),f)){
        buf[strcspn(buf,"\r\n")] = '\0';
        if(!*buf) continue;
        sw_insert(sw, buf);
    }
    fclose(f);
    return sw;
}


/**
 * @brief Verifica se um termo é stopword.
 */
int eh_stopword(Stopwords* sw, const char* termo)
{
    if(!sw || !termo || !*termo) return 0;
    int mask = sw->cap - 1;
    unsigned long h = sw_hash_djb2(termo);
    int pos = (int)(h & mask);
    while(sw->table[pos]){
        if(strcmp(sw->table[pos], termo)==0) return 1;
        pos = (pos + 1) & mask;
    }
    return 0;
}


/**
 * @brief Libera memória da estrutura Stopwords.
 */
void liberar_stopwords(Stopwords* sw)
{
    if(!sw) return;
    for(int i=0;i<sw->cap;i++) free(sw->table[i]);
    free(sw->table);
    free(sw);
}
