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
/**
 * @brief Insere um carro na tabela hash.
 * @param c Estrutura contendo os dados do carro a ser inserido.
 * @return true se a inserção for bem-sucedida, false caso contrário.
 */
bool inserir(struct Carro c);

/**
 * @brief Busca um carro na tabela hash pela chave (ID).
 * @param k Chave/identificador do carro procurado.
 * @return Ponteiro para o nó do carro encontrado ou NULL.
 */
struct No_Carro *buscar_carro(int k);

/**
 * @brief Remove um carro da tabela hash pela chave (ID).
 * @param k Chave/identificador do carro a ser removido.
 * @return true se o carro for removido, false se não for encontrado.
 */
bool remover(int k);

/**
 * @brief Função de espalhamento (hash) que calcula o índice na tabela.
 * @param k Chave/identificador do carro.
 * @return Índice correspondente na tabela hash.
 */
int h(int k);

/**
 * @brief Inicializa todas as posições da tabela hash como NULL.
 * @param tabela Vetor de ponteiros que representa a tabela hash.
 */
void inicializar_tabela(struct No_Carro *tabela[]);

/**
 * @brief Verifica se um carro com o ID informado já existe na lista de um índice.
 * @param tabela Ponteiro para o início da lista encadeada.
 * @param id Identificador do carro procurado.
 * @return true se o carro for encontrado, false caso contrário.
 */
bool verificar_carro(struct No_Carro *tabela, int id);

/**
 * @brief Calcula e exibe fator de carga atual da tabela hash.
 */
void imprimir_fator_carga();

/**
 * @brief Lista os carros armazenados em cada posição da tabela hash.
 */
void fluxo_listar_tabela();

/**
 * @brief Libera toda a memória alocada pelos nós da tabela hash.
 */
void liberar_tabela();

#endif