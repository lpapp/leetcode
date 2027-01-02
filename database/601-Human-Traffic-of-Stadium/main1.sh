sqlite3 :memory: <<'E'
create table Stadium (id int, visit_date date, people int);
insert into Stadium values (1, '2017-01-01', 10);
insert into Stadium values (2, '2017-01-02', 109);
insert into Stadium values (3, '2017-01-03', 150);
insert into Stadium values (4, '2017-01-04', 99);
insert into Stadium values (5, '2017-01-05', 145);
insert into Stadium values (6, '2017-01-06', 1455);
insert into Stadium values (7, '2017-01-07', 199);
insert into Stadium values (8, '2017-01-09', 188);
.headers on
.mode column
SELECT s.id, s.visit_date, s.people
FROM Stadium s
WHERE s.people >= 100
  AND ((SELECT COUNT(*) FROM Stadium t WHERE t.id BETWEEN s.id     AND s.id + 2 AND t.people >= 100) = 3
    OR (SELECT COUNT(*) FROM Stadium t WHERE t.id BETWEEN s.id - 1 AND s.id + 1 AND t.people >= 100) = 3
    OR (SELECT COUNT(*) FROM Stadium t WHERE t.id BETWEEN s.id - 2 AND s.id     AND t.people >= 100) = 3)
ORDER BY s.visit_date;

-- extra check: run of three at the very start (ids 20-22), a run of two (24-25) that must not count, a gap in ids (30, 31, 33)
delete from Stadium;
insert into Stadium values (20, '2018-01-01', 100);
insert into Stadium values (21, '2018-01-02', 101);
insert into Stadium values (22, '2018-01-03', 102);
insert into Stadium values (23, '2018-01-04', 50);
insert into Stadium values (24, '2018-01-05', 200);
insert into Stadium values (25, '2018-01-06', 201);
insert into Stadium values (26, '2018-01-07', 10);
insert into Stadium values (30, '2018-02-01', 300);
insert into Stadium values (31, '2018-02-02', 301);
insert into Stadium values (33, '2018-02-03', 302);
SELECT s.id, s.visit_date, s.people
FROM Stadium s
WHERE s.people >= 100
  AND ((SELECT COUNT(*) FROM Stadium t WHERE t.id BETWEEN s.id     AND s.id + 2 AND t.people >= 100) = 3
    OR (SELECT COUNT(*) FROM Stadium t WHERE t.id BETWEEN s.id - 1 AND s.id + 1 AND t.people >= 100) = 3
    OR (SELECT COUNT(*) FROM Stadium t WHERE t.id BETWEEN s.id - 2 AND s.id     AND t.people >= 100) = 3)
ORDER BY s.visit_date;
E

