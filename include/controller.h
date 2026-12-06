#ifndef CONTROLLER_H
#define CONTROLLER_H
#include <stdio.h>
#include "car.h"
#include "arvore.h"
#include "tools.h"
#include "tabela.h"

extern struct Arvore *arvore_via;
extern struct Arvore *arvore_vagas;
extern int comprimento_total_cm;


/**
 * @brief Conduz a interação com o usuário para remover um carro da via ou da fila de espera.
 */
void fluxo_remover_carro();

/**
 * @brief Percorre a tabela hash tentando estacionar veículos da fila de espera em vagas disponíveis.
 */
void verificar_fila_de_espera();

void Mesclar_vaga(int posi_final, int tam_final);

#endif