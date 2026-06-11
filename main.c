#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int numeroConta;
    char nome[50];
    float saldo;
} Cliente;

void cadastrarCliente(FILE *arquivo)
{
    Cliente cliente;
    int posicao;

    printf("Posicao do registro: ");
    scanf("%d", &posicao);

    printf("Numero da conta: ");
    scanf("%d", &cliente.numeroConta);

    printf("Nome: ");
    scanf(" %[^\n]", cliente.nome);

    printf("Saldo: ");
    scanf("%f", &cliente.saldo);

    fseek(arquivo, posicao * sizeof(Cliente), SEEK_SET);
    fwrite(&cliente, sizeof(Cliente), 1, arquivo);

    printf("Cliente cadastrado com sucesso.\n");
}

void consultarCliente(FILE *arquivo)
{
    Cliente cliente;
    int conta;
    int encontrou = 0;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    rewind(arquivo);

    while (fread(&cliente, sizeof(Cliente), 1, arquivo) == 1)
    {
        if (cliente.numeroConta == conta)
        {
            printf("\nConta: %d\n", cliente.numeroConta);
            printf("Nome: %s\n", cliente.nome);
            printf("Saldo: %.2f\n", cliente.saldo);

            encontrou = 1;
            break;
        }
    }

    if (!encontrou)
    {
        printf("Cliente nao encontrado.\n");
    }
}

void atualizarSaldo(FILE *arquivo)
{
    Cliente cliente;
    int conta;
    float novoSaldo;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    rewind(arquivo);

    while (fread(&cliente, sizeof(Cliente), 1, arquivo) == 1)
    {
        if (cliente.numeroConta == conta)
        {
            printf("Novo saldo: ");
            scanf("%f", &novoSaldo);

            cliente.saldo = novoSaldo;

            fseek(arquivo, -sizeof(Cliente), SEEK_CUR);
            fwrite(&cliente, sizeof(Cliente), 1, arquivo);

            printf("Saldo atualizado com sucesso.\n");
            return;
        }
    }

    printf("Cliente nao encontrado.\n");
}

void encerrarConta(FILE *arquivo)
{
    Cliente cliente;
    Cliente vazio = {0, "", 0};
    int conta;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    rewind(arquivo);

    while (fread(&cliente, sizeof(Cliente), 1, arquivo) == 1)
    {
        if (cliente.numeroConta == conta)
        {
            fseek(arquivo, -sizeof(Cliente), SEEK_CUR);
            fwrite(&vazio, sizeof(Cliente), 1, arquivo);

            printf("Conta encerrada com sucesso.\n");
            return;
        }
    }

    printf("Cliente nao encontrado.\n");
}

void listarClientes(FILE *arquivo)
{
    Cliente cliente;

    rewind(arquivo);

    printf("\n=== CLIENTES CADASTRADOS ===\n");

    while (fread(&cliente, sizeof(Cliente), 1, arquivo) == 1)
    {
        if (cliente.numeroConta != 0)
        {
            printf("\nConta: %d\n", cliente.numeroConta);
            printf("Nome: %s\n", cliente.nome);
            printf("Saldo: %.2f\n", cliente.saldo);
        }
    }
}

void restaurarLeitura(FILE *arquivo)
{
    rewind(arquivo);
    printf("Leitura reposicionada para o inicio do arquivo.\n");
}

int main()
{
    int opcao;

    FILE *arquivo;

    arquivo = fopen("clientes.dat", "rb+");

    if (arquivo == NULL)
    {
        arquivo = fopen("clientes.dat", "wb+");
    }

    do
    {
        printf("\n===== SISTEMA DE CONTAS =====\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Consultar cliente\n");
        printf("3 - Atualizar saldo\n");
        printf("4 - Encerrar conta\n");
        printf("5 - Listar clientes\n");
        printf("6 - Restaurar leitura (rewind)\n");
        printf("7 - Sair\n");
        printf("Opcao: ");

        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                cadastrarCliente(arquivo);
                break;

            case 2:
                consultarCliente(arquivo);
                break;

            case 3:
                atualizarSaldo(arquivo);
                break;

            case 4:
                encerrarConta(arquivo);
                break;

            case 5:
                listarClientes(arquivo);
                break;

            case 6:
                restaurarLeitura(arquivo);
                break;

            case 7:
                printf("Encerrando sistema...\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (opcao != 7);

    fclose(arquivo);

    return 0;
}