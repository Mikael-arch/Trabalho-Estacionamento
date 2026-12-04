#ifndef TABELA_H
#define TABELA_H
#include <stdlib.h>
#include "car.h"
#include <stdbool.h>

struct No_Carro
{
    struct Carro carro;
    struct No_Carro *prox;
};

extern struct No_Carro *tabela[11];
bool inserir(struct Carro c);
struct No_Carro *buscar_carro(int k);
bool remover(int k);
int h(int k);
void inicializar_tabela(struct No_Carro *tabela[]);
bool verificar_carro(struct No_Carro *tabela, int id);
void imprimir_fator_carga();
void fluxo_listar_tabela();
void liberar_tabela();

#endif