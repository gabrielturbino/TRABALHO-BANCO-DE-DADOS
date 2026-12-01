#ifndef FILME_H
#define FILME_H

#include <mysql.h>

// Estrutura que guarda as informações de um filme.
typedef struct {
    int id;
    char titulo[101];
    int duracao;
    char sinopse[501];
    char classificacao[21];
    int anoLanc;
    char situacao[31];
} Filme;


// ===== FUNÇÕES ORIGINAIS DO TAD =====

Filme* criarFilmes(int capacidade);

int inserirFilme(Filme** filmes, int* quantidade,
                 int* capacidade, Filme novo);

int buscarFilmePorId(Filme* filmes, int quantidade, int id);

int removerFilme(Filme* filmes, int* quantidade, int id);

int atualizarFilme(Filme* filmes, int quantidade,
                   int id, Filme novosDados);

void listarFilmes(Filme* filmes, int quantidade);

void liberarFilmes(Filme* filmes);


// ===== FUNÇÕES DE ACESSO AO BANCO DE DADOS =====

// Cadastra um filme no MySQL.
int inserirFilmeBD(MYSQL *conexao, Filme novo);

// Lista todos os filmes cadastrados no MySQL.
int listarFilmesBD(MYSQL *conexao);

// Busca um filme pelo ID e preenche a estrutura recebida.
int buscarFilmePorIdBD(MYSQL *conexao, int id, Filme *filme);

// Atualiza os dados de um filme no MySQL.
int atualizarFilmeBD(MYSQL *conexao, int id, Filme novosDados);

// Remove um filme do MySQL.
int removerFilmeBD(MYSQL *conexao, int id);

// Verifica se um filme existe no banco.
int filmeExisteBD(MYSQL *conexao, int id);

#endif

