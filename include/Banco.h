#ifndef BANCO_H
#define BANCO_H

#include <mysql.h>

// Abre a conexão com o banco de dados Cinema.
MYSQL *conectarBanco(void);

// Encerra a conexão com o banco de dados.
void desconectarBanco(MYSQL *conexao);

#endif
