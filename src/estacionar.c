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

        struct No *trecho_ocupado = (struct No *)malloc(sizeof(struct No));
        trecho_ocupado->id = id;
        trecho_ocupado->tamanho = tamanho;
        trecho_ocupado->posi = pos_inicio;
        inserir_no_via(arvore_via, trecho_ocupado);

        if (tam_vaga > tamanho)
        {
            int tam_sobra = tam_vaga - tamanho;
            int pos_sobra = pos_inicio + tamanho;
            inserir_no_via(arvore_via, inicializar_no(-1, tam_sobra, pos_sobra));
            inserir_no_vaga(arvore_vagas, inicializar_no(-1, tam_sobra, pos_sobra));
        }

        struct Carro novo_c;
        novo_c.id = id;
        novo_c.tamanho = tamanho;
        novo_c.estacionado = true;
        novo_c.posi_estacionado = pos_inicio;

        if (!inserir(novo_c))
        {
            println("Ja existe um veiculo com este ID no sistema.");
            return;
        }

        printf("Veiculo %d estacionado na posicao %.2f metros.\n", id, cm_para_metros(pos_inicio));
    }
    else
    {

        struct Carro carro_fila;
        carro_fila.id = id;
        carro_fila.tamanho = tamanho;
        carro_fila.estacionado = false;
        carro_fila.posi_estacionado = -1;

        if (!inserir(carro_fila))
        {
            println("Erro ao inserir na fila.");
            return;
        }

        printf("Sem vagas, Veiculo id->%d adicionado a fila de espera.\n", id);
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