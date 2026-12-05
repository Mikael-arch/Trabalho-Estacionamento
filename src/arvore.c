#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"
#include "tools.h"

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
void vizinho_esquerdo(struct No *raiz, struct No *nil, int posi, struct No **melhor_encontro)
{
    if (raiz == nil || raiz == NULL)
        return;

    vizinho_esquerdo(raiz->esq, nil, posi, melhor_encontro);

    if (raiz->posi + raiz->tamanho == posi)
    {
        *melhor_encontro = raiz;
    }

    vizinho_esquerdo(raiz->dir, nil, posi, melhor_encontro);
}
struct No *buscar_no_vaga(struct No *raiz, struct No *nil, int tamanho, int posi)
{
    struct No *atual = raiz;
    while (atual != nil && atual != NULL)
    {
        if (atual->tamanho == tamanho && atual->posi == posi)
        {
            return atual;
        }
        if (tamanho < atual->tamanho || (tamanho == atual->tamanho && posi < atual->posi))
        {
            atual = atual->esq;
        }
        else
        {
            atual = atual->dir;
        }
    }
    return NULL;
}
void corrigir_insercao(struct Arvore *a, struct No *z)
{
    while (z->pai->cor == VERMELHO)
    {
        if (z->pai == z->pai->pai->esq)
        {
            struct No *tio = z->pai->pai->dir;
            if (tio->cor == VERMELHO)
            { /* Caso 1 */
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                z = z->pai->pai;
            }
            else
            {
                if (z == z->pai->dir)
                { /* Caso 2 */
                    z = z->pai;
                    rot_esquerda(a, z);
                }
                z->pai->cor = PRETO; /* Caso 3 */
                z->pai->pai->cor = VERMELHO;
                rot_direita(a, z->pai->pai);
            }
        }
        else
        { /* Espelho: z->pai é filho direito do avô */
            struct No *tio = z->pai->pai->esq;
            if (tio->cor == VERMELHO)
            { /* Caso 1 (Espelhado) */
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                z = z->pai->pai;
            }
            else
            {
                if (z == z->pai->esq)
                { /* Caso 2 (Espelhado) */
                    z = z->pai;
                    rot_direita(a, z);
                }
                z->pai->cor = PRETO; /* Caso 3 (Espelhado) */
                z->pai->pai->cor = VERMELHO;
                rot_esquerda(a, z->pai->pai);
            }
        }
    }
    a->raiz->cor = PRETO;
}
int comparar_via(struct No *a, struct No *b)
{
    if (a->posi < b->posi)
        return -1;
    if (a->posi > b->posi)
        return 1;
    return 0;
}
int comparar_vagas(struct No *a, struct No *b)
{

    if (a->tamanho < b->tamanho)
        return -1;
    if (a->tamanho > b->tamanho)
        return 1;

    if (a->posi < b->posi)
        return -1;
    if (a->posi > b->posi)
        return 1;

    return 0;
}
void inserir_no_arvore(struct Arvore *a, struct No *n)
{
    struct No *y = a->nil;
    struct No *x = a->raiz;

    while (x != a->nil)
    {
        y = x;

        if (a->comparar(n, x) < 0)
            x = x->esq;
        else
            x = x->dir;
    }

    n->pai = y;
    if (y == a->nil)
        a->raiz = n;
    else if (a->comparar(n, y) < 0)
        y->esq = n;
    else
        y->dir = n;

    n->esq = a->nil;
    n->dir = a->nil;
    n->cor = VERMELHO;

    corrigir_insercao(a, n);
}
// criador de arvores rubro negras
struct Arvore *inicializar_arvore(int (*comparar)(struct No *a, struct No *b))
{
    struct Arvore *a = (struct Arvore *)malloc(sizeof(struct Arvore));
    if (a == NULL)
    {
        printf("проблема на маллос мемори в inicializar_arvore.");
        return NULL;
    }

    a->nil = (struct No *)malloc(sizeof(struct No));
    if (a->nil == NULL)
    {
        free(a);
        return NULL;
    }

    a->nil->cor = PRETO;
    a->nil->id = -1;
    a->nil->tamanho = 0;
    a->nil->posi = -1;
    a->nil->esq = a->nil;
    a->nil->dir = a->nil;
    a->nil->pai = a->nil;

    a->raiz = a->nil;

    a->comparar = comparar;

    return a;
}
struct No *inicializar_no(int id, int tamanho, int posi)
{
    struct No *novo = (struct No *)malloc(sizeof(struct No));
    if (novo == NULL)
    {
        println("erro ao alocar memoria no inicializador do no");
        return NULL;
    }
    novo->id = id;
    novo->tamanho = tamanho;
    novo->posi = posi;

    return novo;
}
struct No *buscar_vaga(struct Arvore *a, int tamanho)
{
    struct No *x = a->raiz;
    struct No *melhor = a->nil;

    while (x != a->nil)
    {
        if (x->tamanho >= tamanho)
        {

            melhor = x;

            x = x->esq;
        }
        else
        {

            x = x->dir;
        }
    }

    return (melhor == a->nil) ? NULL : melhor;
}

void transplantar(struct Arvore *a, struct No *u, struct No *v)
{
    if (u->pai == a->nil)
    {
        a->raiz = v;
    }
    else if (u == u->pai->esq)
    {
        u->pai->esq = v;
    }
    else
    {
        u->pai->dir = v;
    }
    v->pai = u->pai;
}

struct No *buscar_minimo(struct Arvore *a, struct No *x)
{
    while (x->esq != a->nil)
    {
        x = x->esq;
    }
    return x;
}

void corrigir_remocao(struct Arvore *a, struct No *x)
{
    while (x != a->raiz && x->cor == PRETO)
    {
        if (x == x->pai->esq)
        {
            struct No *w = x->pai->dir; // Irmão de x
            // Caso 1: O irmão w é vermelho
            if (w->cor == VERMELHO)
            {
                w->cor = PRETO;
                x->pai->cor = VERMELHO;
                rot_esquerda(a, x->pai);
                w = x->pai->dir;
            }
            // Caso 2: Os dois filhos de w são pretos
            if (w->esq->cor == PRETO && w->dir->cor == PRETO)
            {
                w->cor = VERMELHO;
                x = x->pai;
            }
            else
            {
                // Caso 3: O filho esquerdo de w é vermelho e o direito é preto
                if (w->dir->cor == PRETO)
                {
                    w->esq->cor = PRETO;
                    w->cor = VERMELHO;
                    rot_direita(a, w);
                    w = x->pai->dir;
                }
                // Caso 4: O filho direito de w é vermelho
                w->cor = x->pai->cor;
                x->pai->cor = PRETO;
                w->dir->cor = PRETO;
                rot_esquerda(a, x->pai);
                x = a->raiz; // Encerra o loop
            }
        }
        else
        {
            // Espelhamento para o lado direito
            struct No *w = x->pai->esq;
            if (w->cor == VERMELHO)
            {
                w->cor = PRETO;
                x->pai->cor = VERMELHO;
                rot_direita(a, x->pai);
                w = x->pai->esq;
            }
            if (w->dir->cor == PRETO && w->esq->cor == PRETO)
            {
                w->cor = VERMELHO;
                x = x->pai;
            }
            else
            {
                if (w->esq->cor == PRETO)
                {
                    w->dir->cor = PRETO;
                    w->cor = VERMELHO;
                    rot_esquerda(a, w);
                    w = x->pai->esq;
                }
                w->cor = x->pai->cor;
                x->pai->cor = PRETO;
                w->esq->cor = PRETO;
                rot_direita(a, x->pai);
                x = a->raiz;
            }
        }
    }
    x->cor = PRETO;
}

void remover_no_arvore(struct Arvore *a, struct No *z)
{
    struct No *y = z;
    struct No *x;
    Cor cor_original_y = y->cor;

    if (z->esq == a->nil)
    {
        x = z->dir;
        transplantar(a, z, z->dir);
    }
    else if (z->dir == a->nil)
    {
        x = z->esq;
        transplantar(a, z, z->esq);
    }
    else
    {
        y = buscar_minimo(a, z->dir);
        cor_original_y = y->cor;
        x = y->dir;
        if (y->pai == z)
        {
            x->pai = y;
        }
        else
        {
            transplantar(a, y, y->dir);
            y->dir = z->dir;
            y->dir->pai = y;
        }
        transplantar(a, z, y);
        y->esq = z->esq;
        y->esq->pai = y;
        y->cor = z->cor;
    }

    if (cor_original_y == PRETO)
    {
        corrigir_remocao(a, x);
    }

    free(z);
}
struct No *buscar_no_via(struct No *raiz, struct No *nil, int posi)
{
    struct No *atual = raiz;

    while (atual != nil)
    {
        if (posi == atual->posi)
        {
            return atual;
        }
        else if (posi < atual->posi)
        {
            atual = atual->esq;
        }
        else
        {
            atual = atual->dir;
        }
    }

    return nil;
}
void liberar_no(struct Arvore *a, struct No *b)
{
    if (b == a->nil)
        return;

    liberar_no(a, b->esq);
    liberar_no(a, b->dir);

    free(b);
}
void liberar_arvore(struct Arvore *a)
{
    if(a == NULL)
       return;

    liberar_no(a, a->raiz);

    free(a->nil);
    free(a);
}

void percurso_ordem(struct Arvore *a, struct No *z)
{

    if (z == a->nil)
        return;

    percurso_ordem(a, z->esq);
    printf("%d [%s] %.2lf", z->id, z->cor == VERMELHO ? "RED" : "BLACK", cm_para_metros(z->tamanho));
    percurso_ordem(a, z->dir);
}