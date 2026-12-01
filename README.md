# Sistema de Gerenciamento de Cinema

Projeto desenvolvido em linguagem C para a disciplina de **Programação e Estruturas de Dados (PED)**.

O sistema permite gerenciar filmes, sessões e ingressos. A entidade **Filme** possui integração com o banco de dados MySQL por meio do MariaDB Connector/C, enquanto as operações de Sessão e Ingresso são realizadas em memória.

---

## 1. Tecnologias utilizadas

- Linguagem C (padrão C11).
- MySQL/MariaDB.
- XAMPP para executar o servidor de banco de dados local.
- phpMyAdmin para administrar o banco.
- MariaDB Connector/C para realizar a conexão entre C e MySQL.
- GCC para compilação do programa.
- Visual Studio Code para edição dos arquivos.

## 2. Organização do projeto

```text
PED-trabalho-2/
│
├── include/
│   ├── filme.h
│   ├── sessao.h
│   ├── ingresso.h
│   └── Banco.h
│
├── src/
│   ├── Main.c
│   ├── Filme.c
│   ├── Sessao.c
│   ├── Ingresso.c
│   └── Banco.c
│
├── cinema.sql
├── consultas.sql
└── README.md
```

## 3. Funcionalidades

O sistema possui as seguintes funcionalidades:

### Filmes — CRUD integrado ao MySQL

- **INSERT:** cadastrar um novo filme.
- **SELECT:** listar todos os filmes e consultar um filme pelo ID.
- **UPDATE:** modificar os dados de um filme cadastrado.
- **DELETE:** excluir um filme do banco de dados.

### Sessões

- Cadastrar sessões.
- Listar sessões.
- Consultar sessões.
- Modificar sessões.
- Excluir sessões.

### Ingressos

- Cadastrar ingressos.
- Listar ingressos.
- Consultar ingressos.
- Modificar ingressos.
- Excluir ingressos.

As operações de Sessão e Ingresso são realizadas em memória durante a execução do programa.

## 4. Preparação do banco de dados

Para utilizar o sistema, é necessário ter o XAMPP instalado.

1. Abra o XAMPP Control Panel.
2. Inicie os serviços Apache e MySQL.
3. Acesse o phpMyAdmin pelo endereço:

   http://localhost/phpmyadmin/

4. Clique na opção **Importar**.
5. Selecione o arquivo `cinema.sql`.
6. Execute a importação.

O script cria o banco de dados `Cinema` e suas tabelas:

- Filme
- Genero
- Pertence
- Sala
- Sessao
- Cliente
- Ingresso

Para inserir alguns dados iniciais nas tabelas auxiliares, pode ser executado o seguinte comando na aba SQL do banco:

```sql
INSERT INTO Genero (nome, descricao) VALUES
('Ficção Científica', 'Filmes de ficção científica'),
('Ação', 'Filmes de ação e aventura'),
('Drama', 'Filmes dramáticos');

INSERT INTO Sala (cod, tipo, capacidade) VALUES
(1, '2D', 100),
(2, '3D', 80);

INSERT INTO Cliente (cpf, nome, telefone, email) VALUES
('12345678901', 'João Silva', '31999990000', 'joao@email.com'),
('98765432100', 'Maria Souza', '31988880000', 'maria@email.com');
```

## 5. Configuração da conexão

A conexão com o banco de dados é realizada no arquivo `src/Banco.c`.

A configuração padrão utilizada no projeto é:

| Configuração | Valor |
|---|---|
| Servidor | 127.0.0.1 |
| Usuário | root |
| Senha | Vazia |
| Banco | cinema |
| Porta | 3306 |

Caso o ambiente utilize outras configurações, é necessário ajustar os parâmetros da função `mysql_real_connect()` no arquivo `Banco.c`.

O servidor MySQL precisa estar iniciado antes de executar o programa.

**Observação:** as configurações acima são exemplos para uma instalação local do XAMPP. Em outro computador, o usuário, a senha, a porta e as configurações de segurança podem ser diferentes.

## 6. Instalação das dependências

Para compilar o programa no Windows, é possível utilizar o MSYS2 com o ambiente UCRT64.

Após instalar o MSYS2, abra o terminal **MSYS2 UCRT64** e atualize os pacotes:

```bash
pacman -Syu
```

Depois, instale o compilador e as bibliotecas necessárias:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-libmariadbclient mingw-w64-ucrt-x86_64-pkgconf
```

Verifique a instalação:

```bash
gcc --version
```

```bash
pkg-config --modversion libmariadb
```

## 7. Compilação do programa

Abra o terminal MSYS2 UCRT64 e entre na pasta do projeto.

Exemplo:

```bash
cd /c/Users/SEU_USUARIO/Downloads/PED-trabalho-2
```

Compile os arquivos:

```bash
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src/Main.c src/Filme.c src/Sessao.c src/Ingresso.c src/Banco.c $(pkg-config --cflags --libs libmariadb) -o cinema.exe
```

Se a compilação terminar sem erros, será criado o executável `cinema.exe`.

## 8. Execução

Para iniciar o sistema, execute:

```bash
./cinema.exe
```

O programa tentará estabelecer uma conexão com o banco de dados Cinema.

Com a conexão realizada corretamente, será exibida uma mensagem de sucesso e o menu principal do sistema.

## 9. Exemplos de utilização do CRUD de Filme

Os exemplos abaixo demonstram as operações realizadas pelo programa em C diretamente na tabela `Filme` do MySQL.

Para os testes, será utilizado o ID `900`.

### 9.1 INSERT — Cadastrar filme

A operação INSERT permite adicionar um novo filme ao banco de dados.

No menu principal, escolha a opção de cadastro de filme e informe:

| Campo | Valor |
|---|---|
| ID | 900 |
| Título | Interestelar |
| Duração | 169 |
| Sinopse | Uma equipe viaja pelo espaço em busca de um novo lar para a humanidade. |
| Classificação | 10 anos |
| Ano de lançamento | 2014 |
| Situação | Disponível |

O programa envia os dados para o banco por meio de um comando SQL INSERT.

Exemplo do comando SQL correspondente:

```sql
INSERT INTO Filme
(id, titulo, duracao, sinopse, classificacao, anoLanc, situacao)
VALUES
(900, 'Interestelar', 169,
 'Uma equipe viaja pelo espaço em busca de um novo lar para a humanidade.',
 '10 anos', 2014, 'Disponível');
```

**Resultado esperado:** o filme é cadastrado e passa a fazer parte da tabela `Filme`.

### 9.2 SELECT — Consultar filmes

A operação SELECT permite recuperar informações armazenadas no banco.

**Exemplo 1: listar todos os filmes**

No menu, escolha a opção de listar filmes.

Comando SQL correspondente:

```sql
SELECT * FROM Filme;
```

**Exemplo 2: consultar um filme pelo ID**

Escolha a opção de consulta por ID e informe `900`.

Comando SQL correspondente:

```sql
SELECT * FROM Filme
WHERE id = 900;
```

**Resultado esperado:** o programa apresenta os dados do filme Interestelar.

### 9.3 UPDATE — Atualizar filme

A operação UPDATE permite modificar informações de um filme já cadastrado.

No menu, escolha a opção de modificar filme e informe o ID `900`.

Altere, por exemplo, o título para:

```text
Interestelar - Versão Atualizada
```

Comando SQL correspondente:

```sql
UPDATE Filme
SET titulo = 'Interestelar - Versão Atualizada'
WHERE id = 900;
```

**Resultado esperado:** o título do filme é atualizado no banco de dados, mantendo o mesmo ID.

A alteração pode ser confirmada com:

```sql
SELECT * FROM Filme
WHERE id = 900;
```

### 9.4 DELETE — Excluir filme

A operação DELETE permite remover um filme cadastrado.

No menu, escolha a opção de excluir filme e informe o ID `900`.

Comando SQL correspondente:

```sql
DELETE FROM Filme
WHERE id = 900;
```

**Resultado esperado:** o filme é removido da tabela, desde que não existam registros relacionados que impeçam a exclusão pelas chaves estrangeiras.

Para confirmar a exclusão:

```sql
SELECT * FROM Filme
WHERE id = 900;
```

Se a operação for concluída, a consulta não retornará registros.

## 10. Consultas SQL elaboradas

O arquivo `consultas.sql` contém três consultas que demonstram os relacionamentos entre a entidade Filme e outras entidades do banco.

**Consulta 1 — Filmes, sessões e salas**

Relaciona filmes às suas sessões e às salas em que são exibidos.

**Consulta 2 — Filmes e gêneros**

Relaciona os filmes aos seus respectivos gêneros por meio das tabelas `Pertence` e `Genero`.

**Consulta 3 — Filmes, sessões e ingressos**

Relaciona filmes às sessões e aos ingressos, permitindo calcular a quantidade de ingressos e o valor total arrecadado por sessão.

Para executar as consultas, abra o phpMyAdmin, selecione o banco `Cinema`, entre na aba SQL e execute o conteúdo do arquivo `consultas.sql`.

**Importante:** como Sessão e Ingresso são mantidos em memória pelo programa, as consultas que envolvem essas tabelas precisam de registros previamente inseridos no banco para apresentar resultados.

## 11. Verificação do CRUD no phpMyAdmin

Após realizar as operações pelo programa, é possível verificar diretamente no banco se os dados foram alterados.

Para listar os filmes:

```sql
SELECT * FROM Filme;
```

Para consultar um filme específico:

```sql
SELECT * FROM Filme WHERE id = 900;
```

Essa verificação permite confirmar que as operações realizadas no programa em C foram refletidas na tabela do MySQL.

## 12. Considerações finais

O projeto demonstra a aplicação de conceitos de programação em C, Tipos Abstratos de Dados (TADs), organização modular do código e manipulação de estruturas de dados.

A integração entre C e MySQL permite que as operações CRUD da entidade Filme sejam realizadas diretamente em um banco de dados relacional.

As funcionalidades de Sessão e Ingresso complementam o sistema por meio de operações realizadas em memória, enquanto as consultas SQL demonstram os relacionamentos entre as entidades do modelo de dados.
