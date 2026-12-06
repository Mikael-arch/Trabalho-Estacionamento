#ifndef ARVORE_H
#define ARVORE_H

typedef enum {
    VERMELHO,
    PRETO
} Cor;

struct No {     
    int id, tamanho, posi;                
    
    Cor cor;
    struct No *esq, *dir, *pai;
};
struct Arvore
{
    struct No *raiz;
    struct No *nil;
};

/**
 * @brief Busca uma vaga exata pelo tamanho e posição.
 * @param raiz Nó raiz da árvore de vagas.
 * @param nil Nó sentinela da árvore.
 * @param tamanho Tamanho da vaga em centímetros.
 * @param posi Posição inicial da vaga em centímetros.
 * @return Ponteiro para o nó encontrado ou NULL.
 */
struct No *buscar_no_vaga(struct No *raiz, struct No *nil, int tamanho, int posi);

/**
 * @brief Busca um bloco na árvore da via pela posição inicial.
 * @param raiz Nó raiz da árvore da via.
 * @param nil Nó sentinela da árvore.
 * @param posi Posição inicial procurada em centímetros.
 * @return Ponteiro para o nó encontrado ou nil.
 */
struct No *buscar_no_via(struct No *raiz, struct No *nil, int posi);

/**
 * @brief Libera recursivamente os nós da árvore.
 * @param a Árvore rubro-negra (arvore_via ou arvore_vagas).
 * @param b Nó atual a ser liberado.
 */
void liberar_no(struct Arvore *a, struct No *b);

/**
 * @brief Libera toda a memória alocada pela árvore, incluindo o sentinela.
 * @param a Árvore rubro-negra a ser liberada.
 */
void liberar_arvore(struct Arvore *a);

/**
 * @brief Imprime os nós da árvore em percurso em-ordem.
 * @param a Árvore rubro-negra.
 * @param z Nó inicial do percurso.
 */
void percurso_ordem(struct Arvore *a, struct No *z);

/**
 * @brief Função auxiliar recursiva para desenhar o mapa lateral da árvore.
 * @param a Árvore rubro-negra.
 * @param z Nó atual sendo impresso.
 * @param prefixo String de recuo e conectores acumulados.
 * @param eh_esquerdo Indica se o nó é filho esquerdo (1) ou direito (0).
 * @param eh_raiz Indica se o nó atual é a raiz da árvore (1) ou não (0).
 */
void imprimir_mapa_aux(struct Arvore *a, struct No *z, char *prefixo, int eh_esquerdo, int eh_raiz);

/**
 * @brief Exibe o mapa visual lateral da árvore.
 * @param a Árvore rubro-negra.
 */
void imprimir_mapa(struct Arvore *a);


// essencial

/**
 * @brief Restaura as propriedades da árvore rubro-negra após uma inserção.
 * @param a Árvore rubro-negra.
 * @param z Nó recém-inserido.
 */
void corrigir_insercao(struct Arvore *a, struct No *z);

/**
 * @brief Busca um nó na árvore pela chave informada.
 * @param a Árvore rubro-negra.
 * @param k Chave procurada.
 * @return Ponteiro para o nó encontrado ou nil/NULL.
 */
struct No *buscar(struct Arvore *a, int k);

/**
 * @brief Insere um nó na árvore da via ordenado por posição.
 * @param a Árvore da via.
 * @param z Nó a ser inserido.
 */
void inserir_no_via(struct Arvore *a, struct No *z);

/**
 * @brief Insere um nó na árvore de vagas ordenado por tamanho e posição.
 * @param a Árvore de vagas.
 * @param z Nó a ser inserido.
 */
void inserir_no_vaga(struct Arvore *a, struct No *z);

/**
 * @brief Busca a menor vaga livre capaz de comportar o veículo.
 * @param a Árvore de vagas livres.
 * @param tamanho Comprimento do veículo em centímetros.
 * @return Ponteiro para a melhor vaga encontrada ou NULL.
 */
struct No *buscar_vaga(struct Arvore *a, int tamanho);

/**
 * @brief Remove um nó específico da árvore e libera sua memória.
 * @param a Árvore rubro-negra.
 * @param z Nó a ser removido.
 */
void remover_no_arvore(struct Arvore *a, struct No *z);

/**
 * @brief Restaura as propriedades da árvore rubro-negra após uma remoção.
 * @param a Árvore rubro-negra.
 * @param x Nó que substituiu o nó removido.
 */
void corrigir_remocao(struct Arvore *a, struct No *x);

/**
 * @brief Substitui uma subárvore por outra ajustando os ponteiros de pai.
 * @param a Árvore rubro-negra.
 * @param u Nó raiz da subárvore que será substituída.
 * @param v Nó raiz da nova subárvore.
 */
void transplantar(struct Arvore *a, struct No *u, struct No *v);

/**
 * @brief Encontra o nó com a menor chave em uma subárvore (sucessor).
 * @param a Árvore rubro-negra.
 * @param x Nó raiz da subárvore.
 * @return Ponteiro para o nó com menor valor encontrado.
 */
struct No *buscar_minimo(struct Arvore *a, struct No *x);

// inicialização

/**
 * @brief Aloca e inicializa uma árvore rubro-negra vazia com nó sentinela.
 * @return Ponteiro para a árvore criada ou NULL em caso de erro.
 */
struct Arvore *inicializar_arvore();

/**
 * @brief Aloca e inicializa um novo nó para a árvore.
 * @param id Identificador do veículo (-1 para vaga livre).
 * @param tamanho Comprimento do bloco em centímetros.
 * @param posi Posição inicial na via em centímetros.
 * @return Ponteiro para o nó criado ou NULL em caso de erro.
 */
struct No *inicializar_no(int id, int tamanho, int posi);

/**
 * @brief Procura o nó vizinho imediatamente à esquerda de uma posição.
 * @param raiz Nó raiz da árvore.
 * @param nil Nó sentinela da árvore.
 * @param posi Posição inicial de referência.
 */
struct No *vizinho_esquerdo(struct No *raiz, struct No *nil, int posi);

// Rotações

/**
 * @brief Realiza a rotação à esquerda em uma árvore rubro-negra.
 * @param a Árvore rubro-negra.
 * @param x Nó pivô da rotação.
 */
void rot_esquerda(struct Arvore *a, struct No *x);

/**
 * @brief Realiza a rotação à direita em uma árvore rubro-negra.
 * @param a Árvore rubro-negra.
 * @param x Nó pivô da rotação.
 */
void rot_direita(struct Arvore *a, struct No *x);

/**
 * @brief Busca o nó imediatamente posterior (vizinho direito na via) a partir de uma posição.
 * @param a Ponteiro para a árvore rubro-negra da via.
 * @param posi Posição de referência na via (em cm).
 * @return Ponteiro para o nó com a menor posição maior que posi, ou NULL se não existir.
 */
struct No *encontrar_sucessor(struct Arvore *a, int posi);

/**
 * @brief Busca o nó imediatamente anterior (vizinho esquerdo na via) a partir de uma posição.
 * @param a Ponteiro para a árvore rubro-negra da via.
 * @param posi Posição de referência na via (em cm).
 * @return Ponteiro para o nó com a maior posição menor que posi, ou NULL se não existir.
 */
struct No *encontrar_antecessor(struct Arvore *a, int posi);
#endif