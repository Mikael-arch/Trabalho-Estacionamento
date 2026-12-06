#ifndef CAR_H
#define CAR_H
#include <stdbool.h>

struct Carro
{
    int id;
    int tamanho;
    bool estacionado;     // true = Estacionado, false = Na Fila
    int posi_estacionado; // Posição onde parou, ou -1 se estiver na fila
};
/**
 * @brief Inicializa e retorna uma estrutura de veículo com os dados informados.
 * @param id Identificador único do veículo.
 * @param tamanho Comprimento do veículo (em cm).
 * @param estacionado Indica se o veículo está estacionado.
 * @param posi_estacionado Posição inicial do veículo na via (em cm), quando estacionado.
 * @return Estrutura Carro preenchida com os valores fornecidos.
 */
struct Carro inicializar_carro(int id, int tamanho, bool estacionado, int posi_estacionado);
#endif