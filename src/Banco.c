#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

#include "Banco.h"

/* Abre a conexão com o banco de dados Cinema. */
MYSQL *conectarBanco(void) {

    MYSQL *conexao = mysql_init(NULL);

    if (conexao == NULL) {
        printf("Erro ao inicializar a conexao com o banco.\n");
        return NULL;
    }

    /*
       O banco local do XAMPP não exige SSL.
       Esta configuração evita que o cliente force
       uma conexão segura que o servidor não oferece.
    */
    unsigned char ssl_enforce = 0;

    if (mysql_options(conexao, MYSQL_OPT_SSL_ENFORCE,
                      &ssl_enforce) != 0) {
        printf("Erro ao configurar SSL: %s\n",
               mysql_error(conexao));

        mysql_close(conexao);
        return NULL;
    }

    /* Define a codificação para aceitar acentos. */
    const char *charset = "utf8mb4";

    mysql_options(conexao, MYSQL_SET_CHARSET_NAME, charset);

    /* Realiza a conexão com o MySQL do XAMPP. */
    if (mysql_real_connect(
            conexao,
            "127.0.0.1",
            "root",
            "",
            "cinema",
            3306,
            NULL,
            0
        ) == NULL) {

        printf("Erro ao conectar ao banco: %s\n",
               mysql_error(conexao));

        mysql_close(conexao);
        return NULL;
    }

    printf("\nConexao com o banco Cinema realizada com sucesso!\n");

    return conexao;
}

/* Encerra a conexão com o banco de dados. */
void desconectarBanco(MYSQL *conexao) {

    if (conexao != NULL) {
        mysql_close(conexao);
        printf("Conexao com o banco encerrada.\n");
    }
}
