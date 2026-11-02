#include <stdio.h>
#include <stdbool.h>
#include "tools.h"
#include "car.h"

int main()
{
    double value = 0;

    println("===========================================");
    println("        SISTEMA DE ESTACIONAMENTO          ");
    println("===========================================");

    do
    {
        println("\nDigite a extensao total do estacionamento (em metros):");
        printf("> ");
        
        if (scanf("%lf", &value) != 1) {
            limpar_buffer();
            value = 0;
            println("[!] Entrada invalida. Por favor, digite um numero.");
            continue;
        }

        if (value < 5.0)
        {
            println("[!] O tamanho minimo necessario e de 5.0 metros.");
        }
    } while (value < 5.0);

    bool verify = true;
    do
    {
        int escolha;

        println("\n===========================================");
        println("               MENU PRINCIPAL              ");
        println("===========================================");
        println("  [1] Adicionar carro                      ");
        println("  [2] Popular com carros                   ");
        println("  [3] Listar carros do estacionamento      ");
        println("  [4] Limpar estacionamento                ");
        println("  [5] Remover carro                        ");
        println("  [0] Encerrar programa                    ");
        println("===========================================");
        printf("Opcao desejada > ");

        if (scanf("%d", &escolha) != 1) {
            limpar_buffer();
            println("\n[!] Entrada invalida! Digite um numero referente as opcoes.");
            continue;
        }

        switch (escolha)
        {
        case 1:
            /* Lógica para adicionar carro */
            break;

        case 2:
            /* Lógica para popular com carros */
            break;

        case 3:
            /* Lógica para listar carros */
            break;

        case 4:
            /* Lógica para limpar estacionamento */
            break;

        case 5:
            /* Lógica para remover carro */
            break;

        case 0:
            println("\nEncerrando o sistema...");
            verify = false;
            break;

        default:
            println("\n[!] Opcao invalida! Escolha um valor entre 0 e 5.");
            break;
        }
    } while (verify);

    return 0;
}