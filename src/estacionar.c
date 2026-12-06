#include <stdio.h>
#include "car.h"
#include "arvore.h"
#include "tools.h"
#include "tabela.h"

extern struct Arvore *arvore_via;
extern struct Arvore *arvore_vagas;
extern struct No_Carro *tabela[11];
extern int comprimento_total_cm;

void estacionar_carro(int id, int tamanho)
{

    struct No_Carro *atual = tabela[h(id)];

    if (verificar_carro(atual, id))
        return;

    if (tamanho > comprimento_total_cm)
    {
        println("O carro excede o comprimento total da via.");
        return;
    }

    struct No *vaga_livre = buscar_vaga(arvore_vagas, tamanho);

    if (vaga_livre != NULL && vaga_livre != arvore_vagas->nil)
    {
        int pos_inicio = vaga_livre->posi;
        int tam_vaga = vaga_livre->tamanho;

        struct No *no_livre_via = buscar_no_via(arvore_via->raiz, arvore_via->nil, pos_inicio);
        if (no_livre_via != NULL && no_livre_via != arvore_via->nil)
        {
            no_livre_via->id = id;
            no_livre_via->tamanho = tamanho;
        }
        remover_no_arvore(arvore_vagas, vaga_livre);

        if (tam_vaga > tamanho)
        {
            int tam_sobra = tam_vaga - tamanho;
            int pos_sobra = pos_inicio + tamanho;
            inserir_no_via(arvore_via, inicializar_no(-1, tam_sobra, pos_sobra));
            inserir_no_vaga(arvore_vagas, inicializar_no(-1, tam_sobra, pos_sobra));
        }

        if (!inserir(inicializar_carro(id, tamanho, true, pos_inicio)))
        {
            println("Ja existe um veiculo com este ID no sistema.");
            return;
        }

        printf("Veiculo %d estacionado na posicao %.2f metros.\n", id, cm_para_metros(pos_inicio));
    }
    else
    {

        if (!inserir(inicializar_carro(id, tamanho, false, -1)))
        {
            println("Erro ao inserir na fila.");
            return;
        }

        printf("Sem vagas, Veiculo %d adicionado a fila de espera.\n", id);
    }
}

void fluxo_adicionar_carro()
{
    int id, tamanho_cm;

    println("===========================================");
    println("          ADICIONAR NOVO CARRO             ");
    println("===========================================");

    println("Informe o ID do carro (numero inteiro): ");
    fflush(stdout);
    if (scanf("%d", &id) != 1 || id < 0)
    {
        limpar_buffer();
        println("id invalido.");
        return;
    }
    limpar_buffer();

    printf("Informe o tamanho do carro em metros: ");
    fflush(stdout);

    double tamanho_metros;
    if (scanf("%lf", &tamanho_metros) != 1 || tamanho_metros <= 0)
    {
        limpar_buffer();
        println("Tamanho invalido.");
        return;
    }
    limpar_buffer();

    tamanho_cm = conversor_cm(tamanho_metros);

    fflush(stdout);

    if (tamanho_cm > comprimento_total_cm)
    {
        println("O carro excede o comprimento do estacionamento.");
        return;
    }

    estacionar_carro(id, tamanho_cm);
}
void fluxo_limpar_estacionamento()
{
    liberar_tabela();
    liberar_arvore(arvore_via);
    liberar_arvore(arvore_vagas);

    arvore_via = inicializar_arvore();
    arvore_vagas = inicializar_arvore();

    inserir_no_vaga(arvore_vagas, inicializar_no(-1, comprimento_total_cm, 0));
    inserir_no_via(arvore_via, inicializar_no(-1, comprimento_total_cm, 0));
}
void fluxo_listar_carros()
{
    println("===========================================");
    println("          MAPA DO ESTACIONAMENTO           ");
    println("===========================================");

    if (comprimento_total_cm <= 0)
    {
        println("Estacionamento nao inicializado.");
        return;
    }

    int ocupado_cm = 0;

    printf("Via: %.2f m | ", cm_para_metros(comprimento_total_cm));
    desenhar_trechos_via(arvore_via->raiz, arvore_via->nil, &ocupado_cm);
    printf("\n");

    double porcentagem_ocupacao = ((double)ocupado_cm / comprimento_total_cm) * 100.0;
    if (porcentagem_ocupacao > 100.0)
        porcentagem_ocupacao = 100.0;

    printf("Ocupacao: %.2f%%\n", porcentagem_ocupacao);
    println("-------------------------------------------");

    println("Registro:");
    int total = 0;
    for (int i = 0; i < 11; i++)
    {
        struct No_Carro *atual = tabela[i];
        while (atual != NULL)
        {
            total++;
            printf("ID: %d | Tamanho: %.2f m | Status: %s", atual->carro.id, cm_para_metros(atual->carro.tamanho), atual->carro.estacionado == true ? "ESTACIONADO" : "NA FILA DE ESPERA");

            if (atual->carro.estacionado)
            {
                printf(" | Posicao: %.2f m\n", cm_para_metros(atual->carro.posi_estacionado));
            }
            else
            {
                printf("\n");
            }
            atual = atual->prox;
        }
    }
    if (total == 0)
    {
        println("nenhum carro.");
    }
    println("===========================================");
}