#ifndef PAGERANK_H
#define PAGERANK_H


/**
 * @brief Calcula o PageRank de um conjunto de documentos.
 * 
 * O PageRank é calculado até que a diferença média entre iterações seja menor que EPS.
 * 
 * 
 *  - alpha = 0.85
 *  - PR(0) = 1/n
 *  - parada quando E(k) < 1e-6, onde E(k) = (1/n) * sum_i |PR_k(i)-PR_{k-1}(i)|
 *  - nós sem saída (outdeg==0) recebem contribuição própria: PR_next[j] += alpha*PR_prev[j]
 *
 * 
 * @param dir Diretório onde está o arquivo graph.txt
 * @param docs Vetor de strings com os nomes dos documentos
 * @param n_docs Número de documentos
 * @return Vetor de double com o PageRank de cada documento.
 */
double* compute_pagerank(const char* dir, char** docs, int n_docs);

#endif
