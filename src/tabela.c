#include <stdio.h>
#include <stdlib.h>
#include "tabela.h"

int h(int k) { return ((k % 11) + 11) % 11; }
void inserir(int k)
{ /* sem duplicatas */
    if (buscar(k) != NULL)
        return;
    struct No *novo = (struct No*)malloc(sizeof(struct No));
    novo->chave = k;
    novo->prox = tabela[h(k)]; /* entra na frente */
    tabela[h(k)] = novo;
}
struct No *buscar(int k)
{
    struct No *p = tabela[h(k)];
    while (p != NULL && p->chave != k)
        p = p->prox;
    return p; /* NULL: nao achou */
}
int remover(int k)
{
    struct No **pp = &tabela[h(k)]; /* ponteiro para o */
    while (*pp != NULL)
    { /* ponteiro que */
        if ((*pp)->chave == k)
        { /* aponta o no */
            struct No *morto = *pp;
            *pp = morto->prox;
            free(morto);
            return 1;
        }
        pp = &(*pp)->prox;
    }
    return 0;
}
