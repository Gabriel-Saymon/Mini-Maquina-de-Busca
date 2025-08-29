#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "pagerank.h"

#define ALPHA 0.85
#define EPS   1e-6

/**
 * @brief Estrutura auxiliar para mapear nome de documento para id
 */
typedef struct 
{ 
    const char* name; 
    int id; 
} NameId;


/**
 * @brief Função de comparação usada pelo qsort/bsearch
 */
static int cmp_nameid(const void* a, const void* b){ 
    const NameId* x=a; 
    const NameId* y=b; 
    return strcmp(x->name,y->name);
} 


/**
 * @brief Procura o id do documento no array NameId
 * 
 * @param map Array de NameId ordenado
 * @param n Número de elementos no array
 * @param name Nome do documento a buscar
 * @return id do documento ou -1 se não encontrado
 */
static int lookup_id(NameId* map,int n,const char* name)
{ 
    NameId key={name,-1}; 
    NameId* r=bsearch(&key,map,n,sizeof(NameId),cmp_nameid); 
    return r?r->id:-1; 
}


/**
 * @brief Lê uma linha de um arquivo, alocando memória dinamicamente
 * 
 * @param f Ponteiro para arquivo aberto
 * @return Linha lida (deve ser liberada com free), ou NULL no EOF
 */
static char* read_line(FILE* f)
{ 
    size_t cap=256,n=0; 
    char* s=malloc(cap); 
    if(!s) return NULL; 
    int c; 
    while((c=fgetc(f))!=EOF && c!='\n'){ 
        if(n+1>=cap){ 
            cap*=2; 
            char* t=realloc(s,cap); 
            if(!t){ free(s); return NULL; }
            s=t;
        } 
        s[n++]=(char)c; 
    } 
    if(c==EOF && n==0){ free(s); return NULL; }
    s[n]='\0'; 
    return s; 
}

/**
 * @brief Constrói lista de adjacência de saída para cada documento
 * 
 * @param graph_path Caminho do arquivo graph.txt
 * @param map Array de NameId
 * @param n_docs Número de documentos
 * @param out_adj Ponteiro para array de adjacências (será alocado aqui)
 * @param outdeg Ponteiro para array de graus de saída (será preenchido)
 */
static void build_out_adj(const char* graph_path, NameId* map, int n_docs, int*** out_adj, int* outdeg){
    FILE* f=fopen(graph_path,"r"); 
    if(!f){ perror("abrir graph.txt"); exit(1); }

    char* line;
    while((line=read_line(f))!=NULL){
        if(line[0]=='\0'){ free(line); continue; }

        char* save=NULL; 
        char* tok=strtok_r(line," \t\r",&save); 
        if(!tok){ free(line); continue; }

        int src=lookup_id(map,n_docs,tok);
        if(src>=0){
            // número de links de saída
            tok=strtok_r(NULL," \t\r",&save);
            int n_out = tok ? atoi(tok) : 0;
            outdeg[src] = n_out;

            if(n_out > 0){
                (*out_adj)[src] = (int*)malloc(n_out * sizeof(int));
                if(!(*out_adj)[src]){ perror("malloc out_adj"); exit(1); }

                for(int i=0; i<n_out; i++){
                    tok = strtok_r(NULL," \t\r",&save);
                    if(!tok) break;
                    int dst = lookup_id(map,n_docs,tok);
                    if(dst >= 0) (*out_adj)[src][i] = dst;
                }
            } else {
                (*out_adj)[src] = NULL;
            }
        }
        free(line);
    }
    fclose(f);
}

/**
 * @brief Calcula o PageRank dos documentos
 * 
 * 
 * @param dir Diretório com graph.txt
 * @param docs Vetor de nomes de documentos
 * @param n_docs Número de documentos
 * @return Vetor de double com PageRank de cada documento
 */
double* compute_pagerank(const char* dir, char** docs, int n_docs){
    NameId* map=malloc(n_docs*sizeof(NameId)); 
    if(!map){ perror("malloc map"); exit(1); }
    for(int i=0;i<n_docs;i++){ 
        map[i].name=docs[i]; 
        map[i].id=i; 
    } 
    qsort(map,n_docs,sizeof(NameId),cmp_nameid);

    char path[1024]; 
    snprintf(path,sizeof(path),"%s/graph.txt",dir);

    int** out_adj = (int**)calloc(n_docs,sizeof(int*));
    int* outdeg = (int*)calloc(n_docs,sizeof(int));
    if(!out_adj||!outdeg){ perror("malloc adj"); exit(1); }

    build_out_adj(path,map,n_docs,&out_adj,outdeg);

    double* pr_prev=malloc(n_docs*sizeof(double)); 
    double* pr_next=malloc(n_docs*sizeof(double)); 
    if(!pr_prev||!pr_next){ perror("malloc pr"); exit(1); }

    for(int i=0;i<n_docs;i++) pr_prev[i]=1.0/(double)n_docs;

    while(1){
        double base=(1.0-ALPHA)/(double)n_docs;
        for(int i=0;i<n_docs;i++) pr_next[i]=base;

        for(int j=0;j<n_docs;j++){
            if(outdeg[j]>0){
                double contrib=ALPHA*pr_prev[j]/(double)outdeg[j]; 
                for(int k=0;k<outdeg[j];k++){ 
                    int i=out_adj[j][k]; 
                    pr_next[i]+=contrib; 
                }
            } else {
                // dangling node
                pr_next[j]+=ALPHA*pr_prev[j];
            }
        }

        double err=0.0; 
        for(int i=0;i<n_docs;i++) err += fabs(pr_next[i]-pr_prev[i]); 
        err/=(double)n_docs;

        double* tmp=pr_prev; 
        pr_prev=pr_next; 
        pr_next=tmp; 
        if(err<EPS) break;
    }

    free(pr_next); 
    for(int i=0;i<n_docs;i++) free(out_adj[i]);
    free(out_adj); 
    free(outdeg); 
    free(map);
    
    return pr_prev;
}
