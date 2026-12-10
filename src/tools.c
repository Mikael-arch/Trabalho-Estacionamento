#include <stdio.h>
#include "tools.h"
#include "arvore.h"
#include <time.h>
#include <stdlib.h>

void limpar_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}
void println(char *texto)
{
    printf("%s\n", texto);
}
int conversor_cm(double valor)
{
    return (int)(valor * 100.0 + 0.5);
}
double cm_para_metros(int cm)
{
    return cm / 100.0;
}
double calcular_fator_carga(int quanti)
{
    return (double)quanti / 11;
}
void desenhar_trechos_via(struct No *raiz, struct No *nil, int *espaco_ocupado)
{
    if (raiz == nil)
        return;

    desenhar_trechos_via(raiz->esq, nil, espaco_ocupado);

    if (raiz->id != -1)
    {
        printf("[%d %.2f m]", raiz->id, cm_para_metros(raiz->tamanho));
        *espaco_ocupado += raiz->tamanho;
    }
    else
    {
        printf("[livre %.2f m]", cm_para_metros(raiz->tamanho));
    }

    desenhar_trechos_via(raiz->dir, nil, espaco_ocupado);
}
double sortear_tamanho(double min, double max)
{
    double escala = (double)rand() / (double)RAND_MAX;
    return min + escala * (max - min);
}