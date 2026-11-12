#ifndef CAR_H
#define CAR_H
#include <stdbool.h>

struct Carro {
    int id;
    int tamanho;
    bool estacionado; // true = Estacionado, false = Na Fila
    int posi_estacionado; // Posição onde parou, ou -1 se estiver na fila
    struct Carro *prox; // Para o encadeamento separado da Hash
};

#endif