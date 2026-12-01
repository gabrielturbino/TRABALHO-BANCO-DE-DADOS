#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#include "filme.h"
#include "sessao.h"
#include "ingresso.h"
#include "Banco.h"

/* =====================================================
   FUNCOES AUXILIARES DE ENTRADA DE DADOS
   ===================================================== */

/* Le um texto do teclado e remove a quebra de linha. */
void lerTexto(char mensagem[], char destino[], int tamanho) {

    printf("%s", mensagem);

    if (fgets(destino, tamanho, stdin) == NULL) {
        printf("\nErro na leitura dos dados.\n");
        exit(1);
    }

    size_t tamanhoTexto = strlen(destino);

    if (tamanhoTexto > 0 && destino[tamanhoTexto - 1] == '\n') {
        destino[tamanhoTexto - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
}

/* Le um numero inteiro e verifica se a entrada e valida. */
int lerInteiro(char mensagem[]) {

    char entrada[100];
    char* fim;
    long valor;

    while (1) {

        lerTexto(mensagem, entrada, sizeof(entrada));

        errno = 0;
        valor = strtol(entrada, &fim, 10);

        if (entrada[0] != '\0' && *fim == '\0' &&
            fim != entrada && errno != ERANGE &&
            valor >= INT_MIN && valor <= INT_MAX) {

            return (int)valor;
        }

        printf("Valor invalido! Digite um numero inteiro.\n");
    }
}

/* Le um valor decimal positivo. */
float lerReal(char mensagem[]) {

    char entrada[100];
    char* fim;
    float valor;

    while (1) {

        lerTexto(mensagem, entrada, sizeof(entrada));

        errno = 0;
        valor = strtof(entrada, &fim);

        if (entrada[0] != '\0' && *fim == '\0' &&
            fim != entrada && errno != ERANGE &&
            valor >= 0.0f && valor <= 100000000.0f) {

            return valor;
        }

        printf("Valor invalido! Digite um numero positivo.\n");
    }
}

/* =====================================================
   FUNCOES DE ENTRADA DAS ENTIDADES
   ===================================================== */

/* Recebe os dados de um filme novo. */
Filme lerDadosFilme() {

    Filme filme;

    printf("\n========== CADASTRO DE FILME ==========\n");

    filme.id = lerInteiro("ID do filme: ");

    lerTexto("Titulo: ", filme.titulo, sizeof(filme.titulo));

    filme.duracao = lerInteiro("Duracao em minutos: ");

    lerTexto("Sinopse: ", filme.sinopse, sizeof(filme.sinopse));

    lerTexto("Classificacao indicativa: ",
             filme.classificacao, sizeof(filme.classificacao));

    filme.anoLanc = lerInteiro("Ano de lancamento: ");

    lerTexto("Situacao do filme: ",
             filme.situacao, sizeof(filme.situacao));

    return filme;
}

/* Recebe os novos dados de um filme sem alterar seu ID. */
Filme lerNovosDadosFilme(int id) {

    Filme filme;

    printf("\n========== ATUALIZACAO DE FILME ==========\n");

    filme.id = id;

    lerTexto("Novo titulo: ", filme.titulo, sizeof(filme.titulo));

    filme.duracao = lerInteiro("Nova duracao em minutos: ");

    lerTexto("Nova sinopse: ", filme.sinopse, sizeof(filme.sinopse));

    lerTexto("Nova classificacao indicativa: ",
             filme.classificacao, sizeof(filme.classificacao));

    filme.anoLanc = lerInteiro("Novo ano de lancamento: ");

    lerTexto("Nova situacao do filme: ",
             filme.situacao, sizeof(filme.situacao));

    return filme;
}

/* Recebe os dados de uma sessao. */
Sessao lerDadosSessao() {

    Sessao sessao;

    printf("\n========== CADASTRO DE SESSAO ==========\n");

    sessao.ident = lerInteiro("Codigo da sessao: ");

    lerTexto("Data (AAAA-MM-DD): ",
             sessao.data, sizeof(sessao.data));

    lerTexto("Horario de inicio (HH:MM:SS): ",
             sessao.horInicio, sizeof(sessao.horInicio));

    lerTexto("Horario de termino (HH:MM:SS): ",
             sessao.horTerm, sizeof(sessao.horTerm));

    lerTexto("Situacao da sessao: ",
             sessao.situacao, sizeof(sessao.situacao));

    sessao.idFilme = lerInteiro("ID do filme: ");

    sessao.cod = lerInteiro("Codigo da sala: ");

    return sessao;
}

/* Recebe os dados de um ingresso. */
Ingresso lerDadosIngresso() {

    Ingresso ingresso;

    printf("\n========== CADASTRO DE INGRESSO ==========\n");

    ingresso.ident = lerInteiro("Codigo da sessao: ");

    lerTexto("Assento (exemplo: A01): ",
             ingresso.assento, sizeof(ingresso.assento));

    lerTexto("Data (AAAA-MM-DD): ",
             ingresso.data, sizeof(ingresso.data));

    ingresso.valor = lerReal("Valor do ingresso: R$ ");

    lerTexto("Situacao do ingresso: ",
             ingresso.situacao, sizeof(ingresso.situacao));

    lerTexto("CPF do cliente (somente numeros): ",
             ingresso.cpf, sizeof(ingresso.cpf));

    return ingresso;
}

/* =====================================================
   FUNCOES AUXILIARES DE RELACIONAMENTO
   ===================================================== */

/* Verifica se um filme possui sessoes cadastradas na memoria. */
int filmePossuiSessao(Sessao* sessoes, int quantidade, int idFilme) {

    for (int i = 0; i < quantidade; i++) {

        if (sessoes[i].idFilme == idFilme) {
            return 1;
        }
    }

    return 0;
}

/* Verifica se uma sessao possui ingressos cadastrados. */
int sessaoPossuiIngresso(Ingresso* ingressos,
                         int quantidade, int ident) {

    for (int i = 0; i < quantidade; i++) {

        if (ingressos[i].ident == ident) {
            return 1;
        }
    }

    return 0;
}

/* =====================================================
   OPERACOES COM FILMES - MYSQL
   ===================================================== */

/* Cadastra um filme diretamente no banco de dados. */
void cadastrarFilme(MYSQL* conexao) {

    Filme novo = lerDadosFilme();

    if (inserirFilmeBD(conexao, novo)) {
        printf("\nFilme cadastrado com sucesso no banco de dados!\n");
    } else {
        printf("\nNao foi possivel cadastrar o filme.\n");
        printf("Verifique os dados ou se o ID ja existe.\n");
    }
}

/* Lista todos os filmes cadastrados no banco. */
void consultarTodosFilmes(MYSQL* conexao) {

    printf("\n========== LISTA DE FILMES ==========\n");

    listarFilmesBD(conexao);
}

/* Busca um filme pelo ID no banco de dados. */
void consultarFilme(MYSQL* conexao) {

    int id = lerInteiro("\nDigite o ID do filme: ");

    Filme filme;

    if (buscarFilmePorIdBD(conexao, id, &filme)) {

        printf("\nFilme encontrado:\n");
        printf("ID: %d\n", filme.id);
        printf("Titulo: %s\n", filme.titulo);
        printf("Duracao: %d minutos\n", filme.duracao);
        printf("Sinopse: %s\n", filme.sinopse);
        printf("Classificacao: %s\n", filme.classificacao);
        printf("Ano de lancamento: %d\n", filme.anoLanc);
        printf("Situacao: %s\n", filme.situacao);

    } else {
        printf("\nFilme nao encontrado.\n");
    }
}

/* Atualiza os dados de um filme no banco. */
void modificarFilme(MYSQL* conexao) {

    int id = lerInteiro(
        "\nDigite o ID do filme que deseja atualizar: "
    );

    Filme filmeAtual;

    if (!buscarFilmePorIdBD(conexao, id, &filmeAtual)) {
        printf("\nFilme nao encontrado.\n");
        return;
    }

    printf("\nFilme encontrado: %s\n", filmeAtual.titulo);

    Filme novosDados = lerNovosDadosFilme(id);

    if (atualizarFilmeBD(conexao, id, novosDados)) {
        printf("\nFilme atualizado com sucesso!\n");
    } else {
        printf("\nNao foi possivel atualizar o filme.\n");
    }
}

/* Remove um filme do banco de dados. */
void excluirFilme(MYSQL* conexao,
                  Sessao* sessoes, int qtdSessoes) {

    int id = lerInteiro(
        "\nDigite o ID do filme que deseja remover: "
    );

    /* Primeiro verifica se o filme existe no banco. */
    if (!filmeExisteBD(conexao, id)) {
        printf("\nFilme nao encontrado.\n");
        return;
    }

    /* Verifica se existe alguma sessao vinculada na memoria. */
    if (filmePossuiSessao(sessoes, qtdSessoes, id)) {
        printf("\nNao e possivel remover este filme.\n");
        printf("Existem sessoes cadastradas para ele.\n");
        return;
    }

    /* O proprio banco tambem verifica as restricoes de chave estrangeira. */
    if (removerFilmeBD(conexao, id)) {
        printf("\nFilme removido com sucesso!\n");
    } else {
        printf("\nNao foi possivel remover o filme.\n");
        printf("Verifique se existem registros vinculados a ele.\n");
    }
}

/* =====================================================
   OPERACOES COM SESSOES - MEMORIA
   ===================================================== */

/* Cadastra uma sessao e verifica se o filme existe no banco. */
void cadastrarSessao(Sessao** sessoes, int* quantidade,
                     int* capacidade, MYSQL* conexao) {

    Sessao nova = lerDadosSessao();

    /* O filme precisa existir no banco para ser usado na sessao. */
    if (!filmeExisteBD(conexao, nova.idFilme)) {
        printf("\nErro: o filme informado nao esta cadastrado.\n");
        return;
    }

    if (inserirSessao(sessoes, quantidade, capacidade, nova)) {
        printf("\nSessao cadastrada com sucesso!\n");
    } else {
        printf("\nNao foi possivel cadastrar a sessao.\n");
        printf("Verifique os dados ou se o codigo ja existe.\n");
    }
}

/* Busca e mostra uma sessao pelo codigo. */
void consultarSessao(Sessao* sessoes, int quantidade) {

    int id = lerInteiro("\nDigite o codigo da sessao: ");

    int posicao = buscarSessaoPorId(sessoes, quantidade, id);

    if (posicao == -1) {
        printf("\nSessao nao encontrada.\n");
    } else {
        printf("\nSessao encontrada:\n");
        listarSessoes(&sessoes[posicao], 1);
    }
}

/* Atualiza uma sessao e verifica se o filme informado existe no banco. */
void modificarSessao(Sessao* sessoes, int quantidade,
                     MYSQL* conexao) {

    int id = lerInteiro(
        "\nDigite o codigo da sessao que deseja atualizar: "
    );

    if (buscarSessaoPorId(sessoes, quantidade, id) == -1) {
        printf("\nSessao nao encontrada.\n");
        return;
    }

    Sessao novosDados = lerDadosSessao();

    /* Mantem o identificador original da sessao. */
    novosDados.ident = id;

    if (!filmeExisteBD(conexao, novosDados.idFilme)) {
        printf("\nErro: o filme informado nao esta cadastrado.\n");
        return;
    }

    if (atualizarSessao(sessoes, quantidade, id, novosDados)) {
        printf("\nSessao atualizada com sucesso!\n");
    } else {
        printf("\nNao foi possivel atualizar a sessao.\n");
    }
}

/* Remove uma sessao da memoria. */
void excluirSessao(Sessao* sessoes, int* quantidade,
                   Ingresso* ingressos, int qtdIngressos) {

    int id = lerInteiro(
        "\nDigite o codigo da sessao que deseja remover: "
    );

    if (buscarSessaoPorId(sessoes, *quantidade, id) == -1) {
        printf("\nSessao nao encontrada.\n");
        return;
    }

    if (sessaoPossuiIngresso(ingressos, qtdIngressos, id)) {
        printf("\nNao e possivel remover esta sessao.\n");
        printf("Existem ingressos vinculados a ela.\n");
        return;
    }

    if (removerSessao(sessoes, quantidade, id)) {
        printf("\nSessao removida com sucesso!\n");
    } else {
        printf("\nErro ao remover a sessao.\n");
    }
}

/* =====================================================
   OPERACOES COM INGRESSOS - MEMORIA
   ===================================================== */

/* Cadastra um ingresso e verifica se a sessao existe. */
void cadastrarIngresso(Ingresso** ingressos, int* quantidade,
                       int* capacidade, Sessao* sessoes, int qtdSessoes) {

    Ingresso novo = lerDadosIngresso();

    if (buscarSessaoPorId(sessoes, qtdSessoes, novo.ident) == -1) {
        printf("\nErro: a sessao informada nao esta cadastrada.\n");
        return;
    }

    if (inserirIngresso(ingressos, quantidade, capacidade, novo)) {
        printf("\nIngresso cadastrado com sucesso!\n");
    } else {
        printf("\nNao foi possivel cadastrar o ingresso.\n");
        printf("Verifique os dados ou se o assento ja esta ocupado.\n");
    }
}

/* Busca um ingresso pela sessao e pelo assento. */
void consultarIngresso(Ingresso* ingressos, int quantidade) {

    int ident = lerInteiro("\nDigite o codigo da sessao: ");

    char assento[11];

    lerTexto("Digite o assento: ", assento, sizeof(assento));

    int posicao = buscarIngresso(
        ingressos, quantidade, ident, assento
    );

    if (posicao == -1) {
        printf("\nIngresso nao encontrado.\n");
    } else {
        printf("\nIngresso encontrado:\n");
        listarIngressos(&ingressos[posicao], 1);
    }
}

/* Atualiza um ingresso. */
void modificarIngresso(Ingresso* ingressos, int quantidade,
                       Sessao* sessoes, int qtdSessoes) {

    int ident = lerInteiro("\nDigite o codigo da sessao: ");

    char assento[11];

    lerTexto("Digite o assento do ingresso que deseja atualizar: ",
             assento, sizeof(assento));

    if (buscarIngresso(ingressos, quantidade, ident, assento) == -1) {
        printf("\nIngresso nao encontrado.\n");
        return;
    }

    Ingresso novosDados = lerDadosIngresso();

    if (buscarSessaoPorId(sessoes, qtdSessoes, novosDados.ident) == -1) {
        printf("\nErro: a sessao informada nao esta cadastrada.\n");
        return;
    }

    if (atualizarIngresso(
        ingressos, quantidade, ident, assento, novosDados)) {

        printf("\nIngresso atualizado com sucesso!\n");

    } else {
        printf("\nNao foi possivel atualizar o ingresso.\n");
        printf("Verifique se o novo assento ja esta ocupado.\n");
    }
}

/* Remove um ingresso. */
void excluirIngresso(Ingresso* ingressos, int* quantidade) {

    int ident = lerInteiro("\nDigite o codigo da sessao: ");

    char assento[11];

    lerTexto("Digite o assento do ingresso que deseja remover: ",
             assento, sizeof(assento));

    if (removerIngresso(ingressos, quantidade, ident, assento)) {
        printf("\nIngresso removido com sucesso!\n");
    } else {
        printf("\nIngresso nao encontrado.\n");
    }
}

/* =====================================================
   MENU PRINCIPAL
   ===================================================== */

void mostrarMenu() {

    printf("\n");
    printf("============================================\n");
    printf("       SISTEMA DE GERENCIAMENTO DE CINEMA   \n");
    printf("============================================\n");

    printf("\n----------- FILMES -----------\n");
    printf(" 1 - Cadastrar filme\n");
    printf(" 2 - Listar filmes\n");
    printf(" 3 - Buscar filme por ID\n");
    printf(" 4 - Atualizar filme\n");
    printf(" 5 - Remover filme\n");

    printf("\n----------- SESSOES ----------\n");
    printf(" 6 - Cadastrar sessao\n");
    printf(" 7 - Listar sessoes\n");
    printf(" 8 - Buscar sessao por ID\n");
    printf(" 9 - Atualizar sessao\n");
    printf("10 - Remover sessao\n");

    printf("\n----------- INGRESSOS --------\n");
    printf("11 - Cadastrar ingresso\n");
    printf("12 - Listar ingressos\n");
    printf("13 - Buscar ingresso\n");
    printf("14 - Atualizar ingresso\n");
    printf("15 - Remover ingresso\n");

    printf("\n 0 - Sair\n");

    printf("============================================\n");
}

/* =====================================================
   FUNCAO PRINCIPAL
   ===================================================== */

int main() {

    /* Primeiro, conecta o programa ao banco Cinema. */
    MYSQL* conexao = conectarBanco();

    if (conexao == NULL) {
        printf("\nNao foi possivel iniciar o sistema sem o banco.\n");
        return 1;
    }

    /* Filmes ficam armazenados no MySQL.
       Apenas sessoes e ingressos usam vetores na memoria. */

    int qtdSessoes = 0;
    int qtdIngressos = 0;

    int capSessoes = 2;
    int capIngressos = 2;

    Sessao* sessoes = criarSessoes(capSessoes);
    Ingresso* ingressos = criarIngressos(capIngressos);

    if (sessoes == NULL || ingressos == NULL) {

        printf("\nErro ao alocar memoria para o sistema.\n");

        liberarSessoes(sessoes);
        liberarIngressos(ingressos);
        desconectarBanco(conexao);

        return 1;
    }

    int opcao;

    do {

        mostrarMenu();

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {

            /* FILMES - OPERACOES NO MYSQL */

            case 1:
                cadastrarFilme(conexao);
                break;

            case 2:
                consultarTodosFilmes(conexao);
                break;

            case 3:
                consultarFilme(conexao);
                break;

            case 4:
                modificarFilme(conexao);
                break;

            case 5:
                excluirFilme(conexao, sessoes, qtdSessoes);
                break;

            /* SESSOES - OPERACOES EM MEMORIA */

            case 6:
                cadastrarSessao(
                    &sessoes, &qtdSessoes, &capSessoes, conexao
                );
                break;

            case 7:
                listarSessoes(sessoes, qtdSessoes);
                break;

            case 8:
                consultarSessao(sessoes, qtdSessoes);
                break;

            case 9:
                modificarSessao(sessoes, qtdSessoes, conexao);
                break;

            case 10:
                excluirSessao(
                    sessoes, &qtdSessoes, ingressos, qtdIngressos
                );
                break;

            /* INGRESSOS - OPERACOES EM MEMORIA */

            case 11:
                cadastrarIngresso(
                    &ingressos, &qtdIngressos, &capIngressos,
                    sessoes, qtdSessoes
                );
                break;

            case 12:
                listarIngressos(ingressos, qtdIngressos);
                break;

            case 13:
                consultarIngresso(ingressos, qtdIngressos);
                break;

            case 14:
                modificarIngresso(
                    ingressos, qtdIngressos, sessoes, qtdSessoes
                );
                break;

            case 15:
                excluirIngresso(ingressos, &qtdIngressos);
                break;

            case 0:
                printf("\nEncerrando o sistema...\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    /* Libera os vetores que foram criados na memoria. */
    liberarSessoes(sessoes);
    liberarIngressos(ingressos);

    /* Encerra a conexao com o banco de dados. */
    desconectarBanco(conexao);

    printf("\nMemoria liberada com sucesso!\n");
    printf("Sistema encerrado. Ate mais!\n");

    return 0;
}
