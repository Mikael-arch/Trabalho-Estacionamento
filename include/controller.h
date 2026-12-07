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

/**
 * @brief Funde o espaço liberado por um veículo com as vagas livres adjacentes e insere o bloco unificado nas árvores da via e de vagas.
 * @param esq Ponteiro para o nó vizinho à esquerda na árvore da via (pode ser NULL ou nil).
 * @param dir Ponteiro para o nó vizinho à direita na árvore da via (pode ser NULL ou nil).
 * @param posi Posição inicial do espaço liberado na via (em cm).
 * @param tam Comprimento inicial do espaço liberado (em cm).
 */
void Mesclar_vaga(struct No *esq, struct No *dir, int posi, int tam);
#endif