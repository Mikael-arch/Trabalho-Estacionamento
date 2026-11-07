#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"

struct No *buscar(struct Arvore *a, double k)
{
    struct No *x = a->raiz;
    while (x != a->nil && x->chave != k)
        x = (k < x->chave) ? x->esq : x->dir;
    return (x == a->nil) ? NULL : x;
}
void rot_esquerda(struct Arvore *a, struct No *x)
{
    struct No *y = x->dir;
    x->dir = y->esq;
    if (y->esq != a->nil)
        y->esq->pai = x;
    y->pai = x->pai;
    if (x->pai == a->nil)
        a->raiz = y;
    else if (x == x->pai->esq)
        x->pai->esq = y;
    else
        x->pai->dir = y;
    y->esq = x;
    x->pai = y;
}
void rot_direita(struct Arvore *a, struct No *x)
{
    struct No *y = x->esq;
    x->esq = y->dir;
    if (y->dir != a->nil)
        y->dir->pai = x;
    y->pai = x->pai;
    if (x->pai == a->nil)
        a->raiz = y;
    else if (x == x->pai->dir)
        x->pai->dir = y;
    else
        x->pai->esq = y;
    y->dir = x;
    x->pai = y;
}
void corrigir_insercao(struct Arvore *a, struct No *z)
{
    while (z->pai->cor == VERMELHO)
    {
        if (z->pai == z->pai->pai->esq)
        {
            struct No *tio = z->pai->pai->dir;
            if (tio->cor == VERMELHO)
            { /* caso 1 */
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                z = z->pai->pai;
            }
            else
            {
                if (z == z->pai->dir)
                { /* caso 2 */
                    z = z->pai;
                    rot_esquerda(a, z);
                }
                z->pai->cor = PRETO; /* caso 3 */
                z->pai->pai->cor = VERMELHO;
                rot_direita(a, z->pai->pai);
            }
        }
        else
        { /* espelho: esq <-> dir */
        }
    }
    a->raiz->cor = PRETO;
}
