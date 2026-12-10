#ifndef ESTACIONAR_H
#define ESTACIONAR_H

extern struct Arvore *arvore_via;
extern struct Arvore *arvore_vagas;
extern struct No_Carro *tabela[11];
extern int comprimento_total_cm;

/**
 * @brief Aloca uma vaga disponível e registra o carro no estacionamento.
 * @param id Identificador único do veículo.
 * @param tamanho_carro Comprimento do veículo em centímetros.
 */
void estacionar_carro(int id, int tamanho_carro);

/**
 * @brief Conduz a interação com o usuário para cadastrar e estacionar um carro.
 */
void fluxo_adicionar_carro();

/**
 * @brief Remove todos os veículos e reinicia o estado do estacionamento.
 */
void fluxo_limpar_estacionamento();
/**
 * @brief Exibe mapa do estacionamento.
 */
void fluxo_listar_carros();
/**
 * @brief Exibe um Menu para preencher o estacionamento com uma qunatidade de carros desejada.
 */
void fluxo_popular_carros();
#endif