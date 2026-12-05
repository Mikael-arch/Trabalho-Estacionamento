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
    int (*comparar)(struct No *a, struct No *b);
};
// manipulação da arvore
struct No *buscar_no_vaga(struct No *raiz, struct No *nil, int tamanho, int posi);
int comparar_via(struct No *a, struct No *b);
int comparar_vagas(struct No *a, struct No *b);
struct No *buscar_no_via(struct No *raiz, struct No *nil, int posi);
void liberar_no(struct Arvore *a, struct No *b);
void liberar_arvore(struct Arvore *a);
void percurso_ordem(struct Arvore *a, struct No *z);

//essencial 
void corrigir_insercao(struct Arvore *a, struct No *z);
struct No *buscar(struct Arvore *a, int k);
void inserir_no_arvore(struct Arvore *a, struct No *z);
struct No *buscar_vaga(struct Arvore *a, int tamanho);
void remover_no_arvore(struct Arvore *a, struct No *z);
void corrigir_remocao(struct Arvore *a, struct No *x);
void transplantar(struct Arvore *a, struct No *u, struct No *v);
struct No *buscar_minimo(struct Arvore *a, struct No *x);

// inicialização
struct Arvore *inicializar_arvore(int (*comparar)(struct No *a, struct No *b));
struct No *inicializar_no(int id, int tamanho, int posi);

void vizinho_esquerdo(struct No *raiz, struct No *nil, int posi, struct No **melhor_encontro);
// Rotações
void rot_esquerda(struct Arvore *a, struct No *x);
void rot_direita(struct Arvore *a, struct No *x);

#endif