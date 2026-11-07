#include <stdio.h>
#include <stdlib.h>
#include "tabela.h"
#include "tools.h"
#include <stdbool.h>

int h(int k) { return ((k % 11) + 11) % 11; }

bool inserir(struct Carro c)
{
    if (buscar(c.id) != NULL)
    {
        return false; // Carro com esse ID já existe
    }

    struct No *novo = (struct No *)malloc(sizeof(struct No));
    if (novo == NULL)
    {
        println("Falha na alocacao de memória");
        return false; // Falha na alocação de memória
    }

    novo->carro = c;
    novo->prox = tabela[h(c.id)];
    tabela[h(c.id)] = novo;

    return true; // Sucesso
}
struct No *buscar(int k)
{
    struct No *p = tabela[h(k)];
    while (p != NULL && p->carro.id != k)
        p = p->prox;
    return p; /* NULL: nao achou */
}
bool remover(int id)
{
    struct No **pp = &tabela[h(id)];

    while (*pp != NULL)
    {
        if ((*pp)->carro.id == id)
        {
            struct No *morto = *pp;
            *pp = morto->prox;
            free(morto);
            return true; // Removido com sucesso
        }
        pp = &(*pp)->prox;
    }

    return false;
}
