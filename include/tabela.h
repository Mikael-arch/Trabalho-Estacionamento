#ifndef TABELA_H
#define TABELA_H
#include "car.h"

struct No{
    struct Carro carro;
    struct No *prox;
};
struct No *tabela[11]; 
void inserir(struct Carro c);
struct No *buscar(int k);
int remover(int k);
#endif