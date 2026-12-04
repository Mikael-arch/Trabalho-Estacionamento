#ifndef TOOLS_H
#define TOOLS_H
#include "arvore.h"

void println(char *texto);
void limpar_buffer();
int conversor_cm(double valor);
double cm_para_metros(int cm);
double calcular_fator_carga(int quanti);
void desenhar_trechos_via(struct No *raiz, struct No *nil, int *espaco_ocupado);

#endif