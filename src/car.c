#include <stdio.h>
#include "car.h"

struct Carro inicializar_carro(int id, int tamanho, bool estacionado, int posi_estacionado)
{
    struct Carro novo_carro;

    novo_carro.id = id;
    novo_carro.tamanho = tamanho;
    novo_carro.estacionado = estacionado;
    novo_carro.posi_estacionado = posi_estacionado;

    return novo_carro;
}