#include <stdio.h>
#include "tools.h"


void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
void println(char *texto)
{
    printf("%s\n", texto);
}
int conversor_cm(double valor) {
    return (int)(valor * 100.0 + 0.5);
}
double cm_para_metros(int cm) {
    return cm / 100.0;
}