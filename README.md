# Sistema de Manutenção de Contas

## Descrição

Este projeto foi desenvolvido em linguagem C como atividade prática para estudo de manipulação de arquivos binários.

O sistema permite cadastrar, consultar, atualizar e remover clientes utilizando um arquivo binário de registros de tamanho fixo. Para o acesso aos registros são utilizadas as funções `fseek()`, `fread()`, `fwrite()` e `rewind()`, conforme solicitado no enunciado da atividade.

## Funcionalidades

* Cadastrar um novo cliente em uma posição específica do arquivo.
* Consultar um cliente pelo número da conta.
* Atualizar o saldo de um cliente.
* Encerrar uma conta (remover cliente).
* Listar todos os clientes cadastrados.
* Restaurar a leitura do arquivo para o início utilizando `rewind()`.
* Encerrar o sistema.

## Estrutura do Registro

Cada cliente possui os seguintes dados:

* Número da conta
* Nome
* Saldo

Os registros são armazenados no arquivo binário `clientes.dat`.

## Funções Utilizadas

### fopen()

Utilizada para abrir ou criar o arquivo binário.

### fseek()

Permite posicionar o ponteiro do arquivo em uma posição específica para leitura ou gravação.

### fread()

Realiza a leitura dos registros armazenados no arquivo.

### fwrite()

Realiza a gravação dos registros no arquivo.

### rewind()

Reposiciona o ponteiro do arquivo para o início.

## Compilação

Para compilar o programa:

```bash
gcc main.c -o sistema.exe
```

## Execução

Para executar o programa:

```bash
./sistema.exe
```

## Autor

Thiago Cardozo
Curso de Análise e Desenvolvimento de Sistemas
