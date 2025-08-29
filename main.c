#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "entrada.h"
#include "indexador.h"
#include "stopwords.h"
#include "pagerank.h"

//Normalização/Tokenização de consultas
static void normalizar_token(char* s){
    int j=0; for(int i=0;s[i];i++){ if(isalnum((unsigned char)s[i])||s[i]=='-') s[j++]=(char)tolower((unsigned char)s[i]); }
    s[j]='\0';
}

// Lê uma linha de arquivo, remove CR e espaços/tabs finais
static char* read_line_file(FILE* f)
{
    size_t cap=256,n=0; 
    char* s=malloc(cap); 
    if(!s) return NULL; 
    int c;
    while((c=fgetc(f))!=EOF && c!='\n'){
        if(n+1>=cap){ cap*=2; char* t=realloc(s,cap); if(!t){ free(s); return NULL;} s=t; }
        s[n++]=(char)c;
    }
    if(c==EOF && n==0){ free(s); return NULL; }
    while(n>0 && (s[n-1]=='\r' || s[n-1]==' ' || s[n-1]=='\t')) n--;
    s[n]='\0';
    return s;
}

// ============================
// Interseções (3 versões)
// ============================

// 1-pass: simples, com realloc progressivo
static int* intersect_1pass(const int* a,int na,const int* b,int nb,int* out_n){
    int cap = 16, k=0;
    int* out = (int*)malloc(cap*sizeof(int));
    int i=0,j=0;
    while(i<na && j<nb){
        if(a[i]==b[j]){
            if(k>=cap){
                cap*=2;
                out = (int*)realloc(out, cap*sizeof(int));
            }
            out[k++]=a[i];
            i++; j++;
        }
        else if(a[i]<b[j]) i++; else j++;
    }
    *out_n=k;
    if(k==0){ free(out); out=(int*)malloc(sizeof(int)); }
    return out;
}


// Ordenação final por PR desc; empate nome asc
typedef struct { int id; const char* name; double pr; } Res;
static int cmp_res(const void* A,const void* B){
    const Res* a=(const Res*)A; const Res* b=(const Res*)B;
    if (a->pr < b->pr) return 1;   // descendente
    if (a->pr > b->pr) return -1;
    return strcmp(a->name,b->name); // desempate
}

// main
int main(int argc, char* argv[]){
    if (argc != 2){
        fprintf(stderr, "Uso: %s <diretorio>\n", argv[0]);
        return 1;
    }
    const char* dir = argv[1];
    char path[1024];

    // Carrega lista de documentos (index.txt)
    snprintf(path,sizeof(path),"%s/index.txt",dir);
    int n_docs=0; char** docs = ler_arquivo_linhas(path,&n_docs);

    // Carrega stopwords
    snprintf(path,sizeof(path),"%s/stopwords.txt",dir);
    Stopwords* sw = carregar_stopwords(path);

    // Indexação
    HashIndex* idx = criar_indexador(0);
    snprintf(path,sizeof(path),"%s/pages",dir);
    processar_documentos(idx, docs, n_docs, path, sw);

    // PageRank
    double* PR = compute_pagerank(dir, docs, n_docs);

    snprintf(path,sizeof(path),"%s/searches.txt",dir);
    FILE* f = fopen(path,"r");
    if(!f) return 1;

    char* q;
while ((q = read_line_file(f)) != NULL) {   
    char* original = strdup(q);
    if (!original) { free(q); break; }

        // Tokeniza
        NoTermo** termos = NULL; int nt=0, cap=0; int lista_vazia=0;
        char* save=NULL; char* tok=strtok_r(q,"\t ", &save);
        while(tok){
            char buf[1024]; size_t L=strlen(tok); if(L>=sizeof(buf)) L=sizeof(buf)-1; memcpy(buf,tok,L); buf[L]='\0';
            normalizar_token(buf);
            if(buf[0] && !eh_stopword(sw, buf)){
                NoTermo* ntm = buscar_termo(idx, buf);
                if (ntm){ if(nt==cap){ cap=cap?cap*2:4; termos=(NoTermo**)realloc(termos, cap*sizeof(NoTermo)); }
                    termos[nt++]=ntm; }
                else lista_vazia=1;
            }
            tok=strtok_r(NULL,"\t ",&save);
        }

        printf("search:%s\n", original);

        if (nt==0 || lista_vazia){
            printf("pages:\npr:\n\n");
            free(termos); free(original); free(q);
            continue;
        }

        // Ordena listas por tamanho crescente
        for (int i=0;i<nt;i++)
            for (int j=i+1;j<nt;j++)
                if (termos[i]->qtd_docs > termos[j]->qtd_docs){ NoTermo* t=termos[i]; termos[i]=termos[j]; termos[j]=t; }

        // Interseção acumulada (AGORA ADAPTATIVA)
        int rn=termos[0]->qtd_docs; int* res = (int*)malloc((rn?rn:1)*sizeof(int));
        memcpy(res, termos[0]->docs, rn*sizeof(int));
        for (int i=1;i<nt && rn>0;i++){
            int new_n=0; int* tmp = intersect_1pass(res, rn, termos[i]->docs, termos[i]->qtd_docs, &new_n);
            free(res); res=tmp; rn=new_n;
        }

        if (rn>0){
            Res* V = (Res*)malloc(rn*sizeof(Res));
            for (int i=0;i<rn;i++){ V[i].id=res[i]; V[i].name=docs[res[i]]; V[i].pr=PR[res[i]]; }
            qsort(V, rn, sizeof(Res), cmp_res);
            printf("pages:");
            for (int i=0;i<rn;i++) printf("%s%s", i?" ":"", V[i].name);
            printf("\npr:");
            for (int i=0;i<rn;i++) printf("%s%lf", i?" ":"", V[i].pr);
            printf("\n");
            free(V);
        } else {
            printf("pages:\npr:\n");
        }
        free(res); free(termos); free(original); free(q);
    }

    fclose(f);
    free(PR);
    liberar_indexador(idx);
    liberar_stopwords(sw);
    liberar_linhas(docs, n_docs);
    return 0;
}
