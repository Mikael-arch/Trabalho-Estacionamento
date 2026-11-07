#ifndef ARVORE_H
#define ARVORE_H
enum{VERMELHO, PRETO} Cor;

struct No{
    double chave;
    enum Cor cor;
    struct No *esq, *dir, *pai;
};
struct Arvore{
    struct No *raiz;
    struct No *nil;
};
//manipulação da arvore
struct No *buscar(struct Arvore *a, int k);
void corrigir_insercao(struct Arvore *a, struct No *z);

//rotações
void rot_esquerda(struct Arvore *a, struct No *x);
void rot_direita(struct Arvore *a, struct No *x);
#endif