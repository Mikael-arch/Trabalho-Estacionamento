#include <stdio.h>
#include "car.h"
#include "arvore.h"
#include "tools.h"
#include "tabela.h"

extern struct Arvore *arvore_via;
extern struct Arvore *arvore_vagas;
extern struct No_Carro *tabela_hash[11];
extern int comprimento_total_cm;

void Mesclar_vaga(struct No *esq, struct No *dir, int posi_final, int tam_final)
{
    if (esq != NULL && esq != arvore_via->nil && esq->id == -1)
    {
        int esq_posi = esq->posi;
        int esq_tam = esq->tamanho;
        struct No *vaga_esq = buscar_no_vaga(arvore_vagas->raiz, arvore_vagas->nil, esq->tamanho, esq->posi);
        if (vaga_esq != NULL && vaga_esq != arvore_vagas->nil)
            remover_no_arvore(arvore_vagas, vaga_esq);

        remover_no_arvore(arvore_via, esq);
        posi_final = esq_posi;
        tam_final += esq_tam;
    }
    if (dir != NULL && dir != arvore_via->nil && dir->id == -1)
    {
        int dir_tam = dir->tamanho;

        struct No *vaga_dir = buscar_no_vaga(arvore_vagas->raiz, arvore_vagas->nil, dir->tamanho, dir->posi);
        if (vaga_dir != NULL && vaga_dir != arvore_vagas->nil)
            remover_no_arvore(arvore_vagas, vaga_dir);

        remover_no_arvore(arvore_via, dir);
        tam_final += dir_tam;
    }
    inserir_no_via(arvore_via, inicializar_no(-1, tam_final, posi_final));
    inserir_no_vaga(arvore_vagas, inicializar_no(-1, tam_final, posi_final));
}

void verificar_fila_de_espera()
{
    for (int i = 0; i < 11; i++)
    {
        struct No_Carro *atual = tabela[i];
        while (atual != NULL)
        {
            if (atual->carro.estacionado == false)
            {
                struct No *vaga_livre = buscar_vaga(arvore_vagas, atual->carro.tamanho);

                if (vaga_livre != NULL && vaga_livre != arvore_vagas->nil)
                {
                    int pos_inicio = vaga_livre->posi;
                    int tam_vaga = vaga_livre->tamanho;

                    struct No *no_livre_via = buscar_no_via(arvore_via->raiz, arvore_via->nil, pos_inicio);
                    if (no_livre_via != NULL && no_livre_via != arvore_via->nil)
                    {
                        no_livre_via->id = atual->carro.id;
                        no_livre_via->tamanho = atual->carro.tamanho;
                    }

                    remover_no_arvore(arvore_vagas, vaga_livre);

                    if (tam_vaga > atual->carro.tamanho)
                    {
                        int tam_sobra = tam_vaga - atual->carro.tamanho;
                        int pos_sobra = pos_inicio + atual->carro.tamanho;

                        inserir_no_via(arvore_via, inicializar_no(-1, tam_sobra, pos_sobra));
                        inserir_no_vaga(arvore_vagas, inicializar_no(-1, tam_sobra, pos_sobra));
                    }
                    atual->carro.estacionado = true;
                    atual->carro.posi_estacionado = pos_inicio;

                    printf("Veiculo %d foi estacionado na posicao %.2f m!\n", atual->carro.id, cm_para_metros(pos_inicio));
                }
            }
            atual = atual->prox;
        }
    }
}
void fluxo_remover_carro()
{
    int id;
    println("===========================================");
    println("                REMOVER VEICULO            ");
    println("===========================================");
    printf("Informe o ID do carro a remover: ");
    if (scanf("%d", &id) != 1)
    {
        limpar_buffer();
        println("Entrada invalida.");
        return;
    }
    limpar_buffer();

    struct No_Carro *buscar = buscar_carro(id);
    if (buscar == NULL)
    {
        printf("Veiculo com ID %d nao encontrado no sistema.\n", id);
        return;
    }

    struct Carro *atual = &(buscar->carro);

    if (atual->estacionado)
    {
        int posi_final = atual->posi_estacionado;
        int tam_final = atual->tamanho;

        struct No *no_carro = buscar_no_via(arvore_via->raiz, arvore_via->nil, posi_final);
        if (no_carro != NULL && no_carro != arvore_via->nil)
        {
            struct No *esq = encontrar_antecessor(arvore_via, no_carro->posi);
            struct No *dir = encontrar_sucessor(arvore_via, no_carro->posi);

            remover_no_arvore(arvore_via, no_carro);

            Mesclar_vaga(esq, dir, posi_final, tam_final);
        }
        printf("Veiculo %d removido da via\n", id);
    }
    else
    {
        printf("Veiculo %d removido da fila de espera.\n", id);
    }

    bool veri = remover(id);
    if (veri == false)
    {
        println("erro na remocao do carro na tabela");
    }

    verificar_fila_de_espera();
}
