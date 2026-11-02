#include <stdio.h>
#include "tools.h"
#include "car.h"

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
void println(char *texto)
{
    printf("%s\n", texto);
}