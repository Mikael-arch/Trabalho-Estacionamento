
#include <stdio.h>
#include <stdbool.h>
#include "tools.h"
#include "arvore.h"
#include "controller.h"
#include "tabela.h"
#include "estacionar.h"

struct Arvore *arvore_via = NULL;
struct Arvore *arvore_vagas = NULL;
struct No_Carro *tabela[11];
struct No *trecho_vaga = NULL;
struct No *trecho_via = NULL;
int comprimento_total_cm = 0;

int main()
{
    double value = 0;

    println("===========================================");
    println("        SISTEMA DE ESTACIONAMENTO          ");
    println("===========================================");

    do
    {
        println("Digite a extensao total do estacionamento (em metros):");
        printf("> ");

        if (scanf("%lf", &value) != 1)
        {
            limpar_buffer();
            value = 0;
            println("Entrada invalida. Por favor, digite um numero.");
            continue;
        }

        if (value < 5.0)
        {
            println("O tamanho minimo necessario e de 5.0 metros.");
        }
    } while (value < 5.0);
    comprimento_total_cm = conversor_cm(value);

    // Inicializa a tabela hash
    inicializar_tabela(tabela);

    // Inicializa as arvores de via e vaga
    arvore_via = inicializar_arvore(comparar_via);
    arvore_vagas = inicializar_arvore(comparar_vagas);

    // Cria o trecho inicial para a arvore da Via
    trecho_via = inicializar_no(-1,comprimento_total_cm, 0);

    //Cria o trecho correspondente para a arvore de Vagas livres
    trecho_vaga = inicializar_no(-1,comprimento_total_cm, 0);

    //Inserindo o No na sua devida arvore
    inserir_no_arvore(arvore_via, trecho_via);
    inserir_no_arvore(arvore_vagas, trecho_vaga);
    bool verify = true;
    do
    {
        int escolha;

        println("===========================================");
        println("               MENU PRINCIPAL              ");
        println("===========================================");
        println("  [1] Adicionar carro                      ");
        println("  [2] Popular com carros                   ");
        println("  [3] Listar carros do estacionamento      ");
        println("  [4] Listar tabela Hash                   ");
        println("  [5] Remover carro                        ");
        println("  [0] Encerrar programa                    ");
        println("===========================================");
        printf("Opcao desejada > ");

        if (scanf("%d", &escolha) != 1)
        {
            limpar_buffer();
            println("Entrada invalida! Digite um numero referente as opcoes.");
            continue;
        }

        switch (escolha)
        {
        case 1:
            printf("%d", comprimento_total_cm);
            fluxo_adicionar_carro();
            break;

        case 2:
            //fluxo_popular_carros();
            break;

        case 3:
            fluxo_listar_carros();
            break;

        case 4:
            fluxo_listar_tabela();
            println("");
            percurso_ordem(arvore_via, arvore_via->raiz);
            break;

        case 5:
           fluxo_remover_carro();
            break;

        case 0:
            println("Encerrando o sistema...");
            println("liberando tabela...");
            liberar_tabela();
            println("liberando arvore...");
            liberar_arvore(arvore_vagas);
            liberar_arvore(arvore_via);

            verify = false;
            break;

        default:
            println("Opcao invalida, Escolha um valor entre 0 e 5.");
            break;
        }
    } while (verify);

    return 0;
}
