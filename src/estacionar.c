#include <stdio.h>
#include "car.h"
#include "arvore.h"
#include "tools.h"
#include "tabela.h"
#include <time.h>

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
    if (scanf("%d", &id) < 1 || id < 1)
    {
        limpar_buffer();
        println("id invalido.");
        return;
    }
    limpar_buffer();

    double tamanho = 0;
    printf("Informe o tamanho do carro em metros: ");
    if (scanf("%lf", &tamanho) < 1 || tamanho < 1)
    {
        limpar_buffer();
        println("Tamanho invalido.");
        return;
    }
    limpar_buffer();

    tamanho_cm = conversor_cm(tamanho);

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
void fluxo_popular_carros()
{
    srand((unsigned int)time(NULL));
    int quanti;
    int max = 100;
    double tam_min = 1;
    double tam_max = 10;
    println("===========================================");
    println("         POPULAR O ESTACIONAMENTO          ");
    println("===========================================");

    println("digite a quantidade de carros para popular:");
    scanf("%d", &quanti);

    if (quanti < 1 && quanti > 10)
    {
        limpar_buffer();
        println("quantidade inferior a 1 e superior a 10");
        return;
    }
    int *sortear_id = calloc(quanti, sizeof(int));
    double *sortear_tam = calloc(quanti, sizeof(double));
    int loop = 0;

    while (loop < quanti)
    {
        int gerado = 1 + rand() % (max);
        double tam_gerado = sortear_tamanho(tam_min, tam_max);
        bool veri = false;
        bool veri_tam = false;

        for (int j = 0; j < loop; j++)
        {
            if (sortear_id[j] == gerado)
            {
                veri = true;
                break;
            }
            if (sortear_tam[j] == tam_gerado)
            {
                veri_tam = true;
                break;
            }
        }
        if (!veri && !veri_tam)
        {
            sortear_id[loop] = gerado;
            sortear_tam[loop] = tam_gerado;

            loop++;
        }
    }
    for (int i = 0; i < quanti; i++)
    {
        estacionar_carro(sortear_id[i], conversor_cm(sortear_tam[i]));
    }
    printf("estacionamento populado com %d carros\n", quanti);
}