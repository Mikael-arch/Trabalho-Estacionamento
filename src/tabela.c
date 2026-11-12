#include <stdio.h>
#include <stdlib.h>
#include "tabela.h"
#include "tools.h"
#include <stdbool.h>

int h(int k) { return ((k % 11) + 11) % 11; }

bool inserir(struct Carro c)
{
    if (buscar_carro(c.id) != NULL)
    {
        return false; 
    }

    struct No_Carro *novo = (struct No_Carro *)malloc(sizeof(struct No_Carro));
    if (novo == NULL)
    {
        println("Falha na alocacao de memória");
        return false; 
    }

    novo->carro = c;
    novo->prox = tabela[h(c.id)];
    tabela[h(c.id)] = novo;

    return true; 
}
struct No_Carro *tabela[11] = {NULL};
struct No_Carro *buscar_carro(int k)
{
    struct No *p = tabela[h(k)];
    struct No_Carro *p = tabela[h(k)];
    while (p != NULL && p->carro.id != k)
        p = p->prox;
    return p; /* NULL: nao achou */
    return p; 
}
bool remover(int id)
{
    struct No **pp = &tabela[h(id)];
    struct No_Carro **pp = &tabela[h(id)];

    while (*pp != NULL)
    {
        if ((*pp)->carro.id == id)
        {
            struct No_Carro *morto = *pp;
            *pp = morto->prox;
            free(morto);
            return true; 
        }
        pp = &(*pp)->prox;
    }

    return false;
}
