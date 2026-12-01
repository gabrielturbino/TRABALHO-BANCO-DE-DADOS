-- ============================================
-- BANCO DE DADOS: CINEMA
-- Sistema de gerenciamento de cinema
-- ============================================

CREATE DATABASE IF NOT EXISTS Cinema;

USE Cinema;

-- ============================================
-- TABELA: GENERO
-- Armazena os gêneros dos filmes
-- ============================================

CREATE TABLE IF NOT EXISTS Genero (
    nome VARCHAR(50) NOT NULL,
    descricao VARCHAR(200),

    CONSTRAINT pk_genero PRIMARY KEY (nome)
);

-- ============================================
-- TABELA: FILME
-- Armazena os filmes cadastrados no sistema
-- ============================================

CREATE TABLE IF NOT EXISTS Filme (
    id INT NOT NULL,
    titulo VARCHAR(100) NOT NULL,
    duracao INT NOT NULL,
    sinopse TEXT,
    classificacao VARCHAR(20) NOT NULL,
    anoLanc INT NOT NULL,
    situacao VARCHAR(30) NOT NULL,

    CONSTRAINT pk_filme PRIMARY KEY (id)
);

-- ============================================
-- TABELA: PERTENCE
-- Relaciona filmes com seus gêneros
-- ============================================

CREATE TABLE IF NOT EXISTS Pertence (
    idFilme INT NOT NULL,
    nomeGenero VARCHAR(50) NOT NULL,

    CONSTRAINT pk_pertence
        PRIMARY KEY (idFilme, nomeGenero),

    CONSTRAINT fk_pertence_filme
        FOREIGN KEY (idFilme)
        REFERENCES Filme(id)
        ON DELETE RESTRICT,

    CONSTRAINT fk_pertence_genero
        FOREIGN KEY (nomeGenero)
        REFERENCES Genero(nome)
        ON DELETE RESTRICT
);

-- ============================================
-- TABELA: SALA
-- Armazena as salas disponíveis no cinema
-- ============================================

CREATE TABLE IF NOT EXISTS Sala (
    cod INT NOT NULL,
    tipo VARCHAR(30) NOT NULL,
    capacidade INT NOT NULL,

    CONSTRAINT pk_sala PRIMARY KEY (cod)
);

-- ============================================
-- TABELA: SESSAO
-- Armazena as sessões dos filmes
-- ============================================

CREATE TABLE IF NOT EXISTS Sessao (
    ident INT NOT NULL,
    data DATE NOT NULL,
    horInicio TIME NOT NULL,
    horTerm TIME NOT NULL,
    situacao VARCHAR(30) NOT NULL,
    idFilme INT NOT NULL,
    cod INT NOT NULL,

    CONSTRAINT pk_sessao PRIMARY KEY (ident),

    CONSTRAINT fk_sessao_filme
        FOREIGN KEY (idFilme)
        REFERENCES Filme(id)
        ON DELETE RESTRICT,

    CONSTRAINT fk_sessao_sala
        FOREIGN KEY (cod)
        REFERENCES Sala(cod)
        ON DELETE RESTRICT
);

-- ============================================
-- TABELA: CLIENTE
-- Armazena os clientes do cinema
-- ============================================

CREATE TABLE IF NOT EXISTS Cliente (
    cpf VARCHAR(11) NOT NULL,
    nome VARCHAR(100) NOT NULL,
    telefone VARCHAR(20),
    email VARCHAR(100),

    CONSTRAINT pk_cliente PRIMARY KEY (cpf)
);

-- ============================================
-- TABELA: INGRESSO
-- Armazena os ingressos vendidos
-- ============================================

CREATE TABLE IF NOT EXISTS Ingresso (
    ident INT NOT NULL,
    assento VARCHAR(10) NOT NULL,
    data DATE NOT NULL,
    valor DECIMAL(8,2) NOT NULL,
    situacao VARCHAR(30) NOT NULL,
    cpf VARCHAR(11) NOT NULL,

    CONSTRAINT pk_ingresso
        PRIMARY KEY (ident, assento),

    CONSTRAINT fk_ingresso_sessao
        FOREIGN KEY (ident)
        REFERENCES Sessao(ident)
        ON DELETE RESTRICT,

    CONSTRAINT fk_ingresso_cliente
        FOREIGN KEY (cpf)
        REFERENCES Cliente(cpf)
        ON DELETE RESTRICT
);

-- ============================================
-- FIM DA CRIACAO DO BANCO DE DADOS
-- ============================================

-- Conferir as tabelas criadas
SHOW TABLES;

