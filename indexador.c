#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "indexador.h"
#include "stopwords.h"

/**
 * @brief Normaliza um token em minúsculas e remove caracteres não alfanuméricos (exceto '-').
 *
 * @param s String a ser normalizada (modificada in-place).
 */
static void normalizar_token(char* s)
{
    int j = 0;
    for (int i = 0; s[i]; i++) {
        if (isalnum((unsigned char)s[i]) || s[i] == '-') {
            s[j++] = (char)tolower((unsigned char)s[i]);
        }
    }
    s[j] = '\0';
}


/**
 * @brief Estrutura de nó da árvore rubro-negra usada no índice.
 */
typedef struct RBNode
{
    NoTermo* item;        /**< Termo indexado. */
    struct RBNode* l;     /**< Filho esquerdo. */
    struct RBNode* r;     /**< Filho direito. */
    int red;              /**< Cor do nó: 1 = vermelho, 0 = preto. */
} RBNode;

/**
 * @brief Estrutura principal do índice (árvore rubro-negra).
 */
struct RBIndex
{ 
    RBNode* root; /**< Raiz da árvore. */
};

/** @brief Retorna se um nó é vermelho. */
static int is_red(RBNode* x) { 
    return x && x->red; 
}


/** @brief Rotaciona nó para a esquerda (balanceamento RB-Tree). */
static RBNode* rotate_left(RBNode* h){
    RBNode* x = h->r;
    h->r = x->l;
    x->l = h;
    x->red = h->red;
    h->red = 1;
    return x;
}


/** @brief Rotaciona nó para a direita (balanceamento RB-Tree). */
static RBNode* rotate_right(RBNode* h){
    RBNode* x = h->l;
    h->l = x->r;
    x->r = h;
    x->red = h->red;
    h->red = 1;
    return x;
}


/** @brief Inverte cores dos nós (balanceamento RB-Tree). */
static void flip_colors(RBNode* h){
    h->red = !h->red;
    if(h->l) h->l->red = !h->l->red;
    if(h->r) h->r->red = !h->r->red;
}

/** @brief Compara dois termos lexicograficamente. */
static int cmp_termo(const char* a, const char* b){ 
    return strcmp(a,b); 
}


/**
 * @brief Cria uma nova estrutura NoTermo.
 *
 * @param termo String do termo.
 * @param doc_id Documento inicial associado.
 * @return Ponteiro para NoTermo alocado.
 */
static NoTermo* novo_no_termo(const char* termo, int doc_id){
    NoTermo* t = (NoTermo*)malloc(sizeof(NoTermo));
    if(!t){ perror("NoTermo"); exit(1);} 
    t->termo = strdup(termo);
    t->cap_docs = 4;
    t->docs = (int*)malloc(t->cap_docs*sizeof(int));
    if(!t->docs){ perror("docs"); exit(1);} 
    t->docs[0] = doc_id;
    t->qtd_docs = 1;
    t->prox = NULL; 
    return t;
}

/** @brief Cria um novo nó da árvore RB a partir de um termo. */
static RBNode* rb_new(NoTermo* item){
    RBNode* n = (RBNode*)malloc(sizeof(RBNode));
    if(!n){ perror("RBNode"); exit(1);} 
    n->item = item; 
    n->l = n->r = NULL; 
    n->red = 1; 
    return n;
}

/**
 * @brief Inserção recursiva na árvore rubro-negra.
 *
 * @param h Raiz atual.
 * @param termo Termo a ser inserido.
 * @param doc_id ID do documento associado.
 * @return Raiz atualizada após balanceamento.
 */
static RBNode* insert_rec(RBNode* h, const char* termo, int doc_id){
    if(!h) return rb_new(novo_no_termo(termo, doc_id));
    int c = cmp_termo(termo, h->item->termo);
    if(c<0)      h->l = insert_rec(h->l, termo, doc_id);
    else if(c>0) h->r = insert_rec(h->r, termo, doc_id);
    else {
        NoTermo* nt = h->item;
        // adiciona doc_id se ainda não presente
        if (nt->qtd_docs==0 || nt->docs[nt->qtd_docs-1]!=doc_id){
            if(nt->qtd_docs==nt->cap_docs){
                nt->cap_docs *= 2;
                nt->docs = (int*)realloc(nt->docs, nt->cap_docs*sizeof(int));
                if(!nt->docs){ perror("realloc docs"); exit(1);} 
            }
            nt->docs[nt->qtd_docs++] = doc_id;
        }
        return h;
    }
    if (is_red(h->r) && !is_red(h->l)) h = rotate_left(h);
    if (is_red(h->l) && is_red(h->l->l)) h = rotate_right(h);
    if (is_red(h->l) && is_red(h->r))   flip_colors(h);
    return h;
}

/**
 * @brief Busca recursiva de um termo na árvore RB.
 *
 * @param h Nó atual.
 * @param termo Termo a procurar.
 * @return Ponteiro para NoTermo, ou NULL se não encontrado.
 */
static NoTermo* search_rec(RBNode* h, const char* termo){
    while(h){ 
        int c = cmp_termo(termo,h->item->termo); 
        if(c<0) h = h->l; 
        else if(c>0) h = h->r; 
        else return h->item; 
    }
    return NULL;
}

/**
 * @brief Libera memória recursivamente em pós-ordem.
 */
static void free_post(RBNode* h){ 
    if(!h) return; 
    free_post(h->l); 
    free_post(h->r); 
    free(h->item->termo); 
    free(h->item->docs); 
    free(h->item); 
    free(h);
} 

// ==========================
// Funções da API pública
// ==========================

HashIndex* criar_indexador(int tamanho){ 
    (void)tamanho; 
    HashIndex* idx = (HashIndex*)malloc(sizeof(HashIndex)); 
    if(!idx){
        perror("RBIndex"); exit(1);
    } 
    idx->root = NULL; 
    return idx; 
}

void inserir_termo(HashIndex* h, const char* termo, int doc_id){ 
    if(!h||!termo) return; 
    h->root = insert_rec(h->root, termo, doc_id); 
    if(h->root) h->root->red = 0; 
}

NoTermo* buscar_termo(HashIndex* h, const char* termo){ 
    if(!h||!termo) return NULL; 
    return search_rec(h->root, termo); 
}

void liberar_indexador(HashIndex* h){ 
    if(!h) return; 
    free_post(h->root); 
    free(h);
} 

/**
 * @brief Processa um conjunto de documentos e insere seus termos no índice.
 *
 * @param indexador Estrutura do índice.
 * @param docs Vetor de nomes de arquivos.
 * @param n_docs Quantidade de documentos.
 * @param pasta Diretório onde estão os arquivos.
 * @param sw Estrutura de stopwords (opcional).
 */
void processar_documentos(HashIndex* indexador, char** docs, int n_docs, const char* pasta, struct Stopwords* sw){
    char caminho[1024];
    char* line = NULL;
    size_t len = 0;

    for (int d=0; d<n_docs; d++){
        snprintf(caminho, sizeof(caminho), "%s/%s", pasta, docs[d]);
        FILE* f = fopen(caminho, "r"); 
        if(!f){ perror("abrir doc"); exit(1);} 

        while (getline(&line, &len, f) != -1){
            char* save = NULL;
            char* tok = strtok_r(line, " \t\r\n", &save);
            while (tok){
                normalizar_token(tok);
                if(tok[0] && (!sw || !eh_stopword(sw, tok))){
                    inserir_termo(indexador, tok, d);
                }
                tok = strtok_r(NULL, " \t\r\n", &save);
            }
        }
        fclose(f);
    }

    free(line);
}
