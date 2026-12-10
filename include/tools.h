#ifndef TOOLS_H
#define TOOLS_H
#include "arvore.h"

/**
 * @brief Imprime uma string seguida de uma quebra de linha.
 * @param texto String a ser exibida.
 */
void println(char *texto);

/**
 * @brief Limpa o buffer de entrada padrão.
 */
void limpar_buffer();

/**
 * @brief Converte uma medida em metros para centímetros.
 * @param valor Medida em metros.
 * @return Valor equivalente em centímetros.
 */
int conversor_cm(double valor);

/**
 * @brief Converte uma medida em centímetros para metros.
 * @param cm Medida em centímetros.
 * @return Valor equivalente em metros.
 */
double cm_para_metros(int cm);

/**
 * @brief Calcula o fator de carga da tabela hash.
 * @param quanti Quantidade de elementos armazenados na tabela.
 * @return Fator de carga resultante.
 */
double calcular_fator_carga(int quanti);

/**
 * @brief Percorre a árvore da via desenhando os trechos e acumulando o espaço ocupado.
 * @param raiz Nó raiz da árvore da via.
 * @param nil Nó sentinela da árvore.
 * @param espaco_ocupado Ponteiro para o acumulador de espaço ocupado em centímetros.
 */
void desenhar_trechos_via(struct No *raiz, struct No *nil, int *espaco_ocupado);
/**
 * @brief Gera um valor aleatório no intervalo [min, max].
 *
 * @param min Limite inferior.
 * @param max Limite superior.
 * @return double Valor sorteado entre min e max (inclusive).
 */
double sortear_tamanho(double min, double max);
#endif