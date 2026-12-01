USE Cinema;

-- 1. SELECT: consultar todos os filmes
SELECT * FROM Filme;

-- 2. SELECT: consultar um filme pelo ID
SELECT * FROM Filme
WHERE id = 1;

-- 3. SELECT elaborado: filmes, sessões e salas
SELECT
    f.id,
    f.titulo,
    s.ident AS id_sessao,
    s.data,
    s.horInicio,
    s.horTerm,
    sa.cod AS codigo_sala,
    sa.tipo AS tipo_sala
FROM Filme f
INNER JOIN Sessao s ON f.id = s.idFilme
INNER JOIN Sala sa ON s.cod = sa.cod;

-- 4. SELECT elaborado: filmes e gêneros
SELECT
    f.id,
    f.titulo,
    g.nome AS genero,
    g.descricao
FROM Filme f
INNER JOIN Pertence p ON f.id = p.idFilme
INNER JOIN Genero g ON p.nomeGenero = g.nome;

-- 5. SELECT elaborado: ingressos e arrecadação por sessão
SELECT
    f.id,
    f.titulo,
    s.ident AS id_sessao,
    COUNT(i.assento) AS quantidade_ingressos,
    COALESCE(SUM(i.valor), 0) AS total_arrecadado
FROM Filme f
INNER JOIN Sessao s ON f.id = s.idFilme
LEFT JOIN Ingresso i ON s.ident = i.ident
GROUP BY f.id, f.titulo, s.ident;

