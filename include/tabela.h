#ifndef TABELA_H
#define TABELA_H

struct No{
    int chave;
    struct No *prox;
};
struct No *tabela[11]; 
void inserir(int k);
struct No *buscar(int k);
int remover(int k);
#endif