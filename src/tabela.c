#include <stdio.h>
#include <stdlib.h>
#include "tabela.h"
#include "tools.h"
#include <stdbool.h>

int h(int k) { return ((k % 11) + 11) % 11; }
int quantidade = 0;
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
    quantidade++;
    return true;
}
struct No_Carro *buscar_carro(int k)
{
    struct No_Carro *p = tabela[h(k)];

    while (p != NULL && p->carro.id != k)
        p = p->prox;
    return p;
}
bool remover(int id)
{
    struct No_Carro **pp = &tabela[h(id)];

    while (*pp != NULL)
    {
        if ((*pp)->carro.id == id)
        {
            struct No_Carro *morto = *pp;
            *pp = morto->prox;
            free(morto);
            quantidade--;
            return true;
        }
        pp = &(*pp)->prox;
    }

    return false;
}
void inicializar_tabela(struct No_Carro *tabela[])
{
    for (int i = 0; i < 11; i++)
    {
        tabela[i] = NULL;
    }
}
bool verificar_carro(struct No_Carro *tabela, int id)
{
    while (tabela != NULL)
    {
        if (tabela->carro.id == id)
        {
            println("Ja existe um veiculo com esse id no sistema.");
            return true;
        }
        tabela = tabela->prox;
    }
    return false;
}
void imprimir_fator_carga()
{
    println("");
    printf("fator de carga: %.2lf\n", calcular_fator_carga(quantidade));
}
void liberar_tabela()
{
    for (int i = 0; i < 11; i++)
    {
        struct No_Carro *atual = tabela[i];

        while (atual != NULL)
        {
            struct No_Carro *aux = atual;

            atual = atual->prox;
            free(aux);
            aux  = NULL;
        }
        tabela[i] = NULL;
    }
    quantidade = 0;
}
void fluxo_listar_tabela()
{
    for (int i = 0; i < 11; i++)
    {
        struct No_Carro *atual = tabela[i];

        if (atual == NULL)
        {
            printf("(vazio)\n");
            continue;
        }

        int listar = 0;
        while (atual != NULL)
        {
            if (listar > 0)
                printf(" -> ");
            printf("[ID:%d pos:%d]", atual->carro.id, atual->carro.posi_estacionado);
            atual = atual->prox;
            listar++;
        }
        if (listar > 1)
        {
            printf("   (%d colisoes)", listar - 1);
        }
        printf("\n");
    }
    imprimir_fator_carga();
}