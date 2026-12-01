#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>

#include "filme.h"

/* Verifica se os dados de um filme são válidos. */
static int filmeValido(Filme filme) {

    if (filme.id <= 0 || filme.duracao <= 0 || filme.anoLanc <= 0) {
        return 0;
    }

    /* Verifica se os textos possuem final de string. */
    if (memchr(filme.titulo, '\0', sizeof(filme.titulo)) == NULL ||
        memchr(filme.sinopse, '\0', sizeof(filme.sinopse)) == NULL ||
        memchr(filme.classificacao, '\0', sizeof(filme.classificacao)) == NULL ||
        memchr(filme.situacao, '\0', sizeof(filme.situacao)) == NULL) {
        return 0;
    }

    /* O título não pode estar vazio. */
    if (filme.titulo[0] == '\0') {
        return 0;
    }

    return 1;
}

/* Cria o espaço na memória para armazenar os filmes. */
Filme* criarFilmes(int capacidade) {

    if (capacidade <= 0 ||
        (size_t)capacidade > SIZE_MAX / sizeof(Filme)) {
        return NULL;
    }

    Filme* filmes = malloc(capacidade * sizeof(Filme));

    return filmes;
}

/* Insere um novo filme no cadastro. */
int inserirFilme(Filme** filmes, int* quantidade,
                 int* capacidade, Filme novo) {

    if (filmes == NULL || quantidade == NULL ||
        capacidade == NULL || !filmeValido(novo)) {
        return 0;
    }

    if (*quantidade < 0 || *capacidade < 0 ||
        *quantidade > *capacidade) {
        return 0;
    }

    if (*capacidade > 0 && *filmes == NULL) {
        return 0;
    }

    /* Impede o cadastro de dois filmes com o mesmo ID. */
    if (buscarFilmePorId(*filmes, *quantidade, novo.id) != -1) {
        return 0;
    }

    /* Verifica se o vetor precisa aumentar de tamanho. */
    if (*quantidade == *capacidade) {

        int novaCapacidade;

        if (*capacidade == 0) {
            novaCapacidade = 1;
        } else {
            if (*capacidade > INT_MAX / 2) {
                return 0;
            }

            novaCapacidade = *capacidade * 2;
        }

        if ((size_t)novaCapacidade > SIZE_MAX / sizeof(Filme)) {
            return 0;
        }

        Filme* temporario = realloc(
            *filmes, novaCapacidade * sizeof(Filme)
        );

        /* Verifica se a realocação funcionou. */
        if (temporario == NULL) {
            return 0;
        }

        *filmes = temporario;
        *capacidade = novaCapacidade;
    }

    /* Adiciona o filme na próxima posição livre. */
    (*filmes)[*quantidade] = novo;

    (*quantidade)++;

    return 1;
}

/* Busca um filme pelo seu ID e retorna sua posição. */
int buscarFilmePorId(Filme* filmes, int quantidade, int id) {

    if (filmes == NULL || quantidade <= 0 || id <= 0) {
        return -1;
    }

    /* Percorre o vetor procurando o ID informado. */
    for (int i = 0; i < quantidade; i++) {

        if (filmes[i].id == id) {
            return i;
        }
    }

    return -1;
}

/* Remove um filme do cadastro utilizando seu ID. */
int removerFilme(Filme* filmes, int* quantidade, int id) {

    if (filmes == NULL || quantidade == NULL ||
        *quantidade <= 0 || id <= 0) {
        return 0;
    }

    /* Procura a posição do filme que será removido. */
    int posicao = buscarFilmePorId(filmes, *quantidade, id);

    if (posicao == -1) {
        return 0;
    }

    /* Desloca os elementos seguintes uma posição para a esquerda. */
    for (int i = posicao; i < *quantidade - 1; i++) {
        filmes[i] = filmes[i + 1];
    }

    (*quantidade)--;

    return 1;
}

/* Atualiza as informações de um filme já cadastrado. */
int atualizarFilme(Filme* filmes, int quantidade,
                   int id, Filme novosDados) {

    if (filmes == NULL || quantidade <= 0 ||
        id <= 0 || !filmeValido(novosDados)) {
        return 0;
    }

    /* Procura o filme que será atualizado. */
    int posicao = buscarFilmePorId(filmes, quantidade, id);

    if (posicao == -1) {
        return 0;
    }

    /* Mantém o ID original, pois ele é a chave do filme. */
    novosDados.id = id;

    /* Substitui os dados antigos pelos novos. */
    filmes[posicao] = novosDados;

    return 1;
}

/* Lista todos os filmes cadastrados. */
void listarFilmes(Filme* filmes, int quantidade) {

    if (filmes == NULL || quantidade <= 0) {
        printf("\nNenhum filme cadastrado.\n");
        return;
    }

    printf("\n========== FILMES CADASTRADOS ==========\n");

    for (int i = 0; i < quantidade; i++) {

        printf("\nID: %d\n", filmes[i].id);
        printf("Titulo: %s\n", filmes[i].titulo);
        printf("Duracao: %d minutos\n", filmes[i].duracao);
        printf("Sinopse: %s\n", filmes[i].sinopse);
        printf("Classificacao: %s\n", filmes[i].classificacao);
        printf("Ano de lancamento: %d\n", filmes[i].anoLanc);
        printf("Situacao: %s\n", filmes[i].situacao);

        printf("---------------------------------------\n");
    }
}

/* Libera a memória utilizada pelo vetor de filmes. */
void liberarFilmes(Filme* filmes) {

    free(filmes);
}
    
/* =====================================================
   OPERAÇÕES COM O BANCO DE DADOS MYSQL
   ===================================================== */

/* Cadastra um filme diretamente na tabela Filme. */
int inserirFilmeBD(MYSQL *conexao, Filme novo) {

    if (conexao == NULL || !filmeValido(novo)) {
        return 0;
    }

    char titulo[201];
    char sinopse[1001];
    char classificacao[41];
    char situacao[61];
    char comando[4096];

    // Trata os textos para que caracteres especiais não prejudiquem o SQL.
    mysql_real_escape_string(conexao, titulo,
                             novo.titulo, strlen(novo.titulo));

    mysql_real_escape_string(conexao, sinopse,
                             novo.sinopse, strlen(novo.sinopse));

    mysql_real_escape_string(conexao, classificacao,
                             novo.classificacao,
                             strlen(novo.classificacao));

    mysql_real_escape_string(conexao, situacao,
                             novo.situacao, strlen(novo.situacao));

    snprintf(comando, sizeof(comando),
        "INSERT INTO Filme "
        "(id, titulo, duracao, sinopse, classificacao, anoLanc, situacao) "
        "VALUES (%d, '%s', %d, '%s', '%s', %d, '%s')",
        novo.id, titulo, novo.duracao, sinopse,
        classificacao, novo.anoLanc, situacao);

    if (mysql_query(conexao, comando) != 0) {
        printf("\nErro ao cadastrar filme: %s\n",
               mysql_error(conexao));
        return 0;
    }

    return 1;
}


/* Lista os filmes que estão armazenados no banco. */
int listarFilmesBD(MYSQL *conexao) {

    if (conexao == NULL) {
        return 0;
    }

    if (mysql_query(conexao, "SELECT * FROM Filme ORDER BY id") != 0) {
        printf("\nErro ao consultar filmes: %s\n",
               mysql_error(conexao));
        return 0;
    }

    MYSQL_RES *resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("\nErro ao obter os filmes: %s\n",
               mysql_error(conexao));
        return 0;
    }

    MYSQL_ROW linha;

    if (mysql_num_rows(resultado) == 0) {
        printf("\nNenhum filme cadastrado no banco de dados.\n");
        mysql_free_result(resultado);
        return 1;
    }

    printf("\n========== FILMES CADASTRADOS NO BANCO ==========\n");

    while ((linha = mysql_fetch_row(resultado)) != NULL) {

        printf("\nID: %s\n", linha[0] ? linha[0] : "");
        printf("Titulo: %s\n", linha[1] ? linha[1] : "");
        printf("Duracao: %s minutos\n", linha[2] ? linha[2] : "");
        printf("Sinopse: %s\n", linha[3] ? linha[3] : "");
        printf("Classificacao: %s\n", linha[4] ? linha[4] : "");
        printf("Ano de lancamento: %s\n", linha[5] ? linha[5] : "");
        printf("Situacao: %s\n", linha[6] ? linha[6] : "");

        printf("-----------------------------------------------\n");
    }

    mysql_free_result(resultado);

    return 1;
}


/* Busca um filme no banco usando seu ID. */
int buscarFilmePorIdBD(MYSQL *conexao, int id, Filme *filme) {

    if (conexao == NULL || filme == NULL || id <= 0) {
        return 0;
    }

    char comando[256];

    snprintf(comando, sizeof(comando),
             "SELECT * FROM Filme WHERE id = %d", id);

    if (mysql_query(conexao, comando) != 0) {
        printf("\nErro ao buscar filme: %s\n",
               mysql_error(conexao));
        return 0;
    }

    MYSQL_RES *resultado = mysql_store_result(conexao);

    if (resultado == NULL) {
        printf("\nErro ao obter o resultado: %s\n",
               mysql_error(conexao));
        return 0;
    }

    MYSQL_ROW linha = mysql_fetch_row(resultado);

    if (linha == NULL) {
        mysql_free_result(resultado);
        return 0;
    }

    filme->id = atoi(linha[0] ? linha[0] : "0");
    snprintf(filme->titulo, sizeof(filme->titulo),
             "%s", linha[1] ? linha[1] : "");

    filme->duracao = atoi(linha[2] ? linha[2] : "0");

    snprintf(filme->sinopse, sizeof(filme->sinopse),
             "%s", linha[3] ? linha[3] : "");

    snprintf(filme->classificacao, sizeof(filme->classificacao),
             "%s", linha[4] ? linha[4] : "");

    filme->anoLanc = atoi(linha[5] ? linha[5] : "0");

    snprintf(filme->situacao, sizeof(filme->situacao),
             "%s", linha[6] ? linha[6] : "");

    mysql_free_result(resultado);

    return 1;
}


/* Atualiza os dados de um filme diretamente no banco. */
int atualizarFilmeBD(MYSQL *conexao, int id, Filme novosDados) {

    if (conexao == NULL || id <= 0) {
        return 0;
    }

    // O ID informado na busca é mantido.
    novosDados.id = id;

    if (!filmeValido(novosDados)) {
        return 0;
    }

    char titulo[201];
    char sinopse[1001];
    char classificacao[41];
    char situacao[61];
    char comando[4096];

    mysql_real_escape_string(conexao, titulo,
                             novosDados.titulo,
                             strlen(novosDados.titulo));

    mysql_real_escape_string(conexao, sinopse,
                             novosDados.sinopse,
                             strlen(novosDados.sinopse));

    mysql_real_escape_string(conexao, classificacao,
                             novosDados.classificacao,
                             strlen(novosDados.classificacao));

    mysql_real_escape_string(conexao, situacao,
                             novosDados.situacao,
                             strlen(novosDados.situacao));

    snprintf(comando, sizeof(comando),
        "UPDATE Filme SET "
        "titulo = '%s', duracao = %d, sinopse = '%s', "
        "classificacao = '%s', anoLanc = %d, situacao = '%s' "
        "WHERE id = %d",
        titulo, novosDados.duracao, sinopse,
        classificacao, novosDados.anoLanc, situacao, id);

    if (mysql_query(conexao, comando) != 0) {
        printf("\nErro ao atualizar filme: %s\n",
               mysql_error(conexao));
        return 0;
    }

    if (mysql_affected_rows(conexao) == 0) {
        // Pode significar que o filme não existe ou que os dados
        // enviados são iguais aos que já estavam cadastrados.
        if (!filmeExisteBD(conexao, id)) {
            return 0;
        }
    }

    return 1;
}


/* Exclui um filme da tabela Filme. */
int removerFilmeBD(MYSQL *conexao, int id) {

    if (conexao == NULL || id <= 0) {
        return 0;
    }

    char comando[256];

    snprintf(comando, sizeof(comando),
             "DELETE FROM Filme WHERE id = %d", id);

    if (mysql_query(conexao, comando) != 0) {
        printf("\nErro ao remover filme: %s\n",
               mysql_error(conexao));
        return 0;
    }

    if (mysql_affected_rows(conexao) == 0) {
        return 0;
    }

    return 1;
}


/* Confere se existe um filme com o ID informado no banco. */
int filmeExisteBD(MYSQL *conexao, int id) {

    Filme encontrado;

    return buscarFilmePorIdBD(conexao, id, &encontrado);
}


