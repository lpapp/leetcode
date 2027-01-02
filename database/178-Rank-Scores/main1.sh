sqlite3 :memory: <<'E'
create table Scores (id int, score decimal(3,2));
insert into Scores values (1, 3.5);
insert into Scores values (2, 3.65);
insert into Scores values (3, 4.0);
insert into Scores values (4, 3.85);
insert into Scores values (5, 4.0);
insert into Scores values (6, 3.65);
.headers on
.mode column
SELECT s.score,
       (SELECT COUNT(DISTINCT t.score) FROM Scores t WHERE t.score >= s.score) AS "rank"
FROM Scores s
ORDER BY s.score DESC;
E
