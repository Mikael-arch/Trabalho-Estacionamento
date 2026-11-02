#include <stdio.h>
#include "tools.h"
#include "car.h"
#include <stdbool.h>

// this is a simple app to show the program working
int main()
{
    double value = 0;

    do
    {
        printf("digite o tamanho em metros do estacionamento>");
        scanf("%f", &value);

        if (value < 5.0)
        {
            println("o valor é abaixo de um tamanho médio de um carro");
        }
    } while (value < 5.0);
    bool verify = true;
    do
    {
        println("###Menu do estacionamento###");
        println("1*")
        switch (escolha)
        {
        case 1:
            /* code */
            break;
        case 2:

        case 0:
            verify = false;
        default:

            break;
        }
    } while (verify);
}