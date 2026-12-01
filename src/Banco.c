#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Banco.h"

// Abre a conexão entre o programa e o banco Cinema.
MYSQL *conectarBanco(void) {

    MYSQL *conexao = mysql_init(NULL);

    if (conexao == NULL) {
        printf("Erro ao inicializar a conexao com o MySQL.\n");
        return NULL;
    }

    // Tenta conectar usando as configurações do XAMPP.
    if (mysql_real_connect(
            conexao,
            "localhost",  // Servidor local do XAMPP
            "root",       // Usuario padrão do XAMPP
            "",           // Senha (confira sua configuração)
            "Cinema",     // Nome do banco de dados
            3306,         // Porta padrão do MySQL
            NULL,
            0
        ) == NULL) {

        printf("Erro ao conectar ao banco: %s\n",
               mysql_error(conexao));

        mysql_close(conexao);
        return NULL;
    }

    printf("Conexao com o banco Cinema realizada com sucesso!\n");

    return conexao;
}

// Fecha a conexão quando o programa terminar de usar o banco.
void desconectarBanco(MYSQL *conexao) {

    if (conexao != NULL) {
        mysql_close(conexao);
        printf("Conexao com o banco encerrada.\n");
    }
}

