sqlite3 :memory: <<'E'
create table Logs (id int, num int);
insert into Logs values (1, 1);
insert into Logs values (2, 1);
insert into Logs values (3, 1);
insert into Logs values (4, 2);
insert into Logs values (5, 1);
insert into Logs values (6, 2);
insert into Logs values (7, 2);
.headers on
.mode column
SELECT DISTINCT l1.num AS ConsecutiveNums
FROM Logs l1
JOIN Logs l2 ON l2.id = l1.id + 1 AND l2.num = l1.num
JOIN Logs l3 ON l3.id = l1.id + 2 AND l3.num = l1.num;

-- extra check: a run of four 3s (must appear once), a run of exactly three 5s, and a run of only two 7s
delete from Logs;
insert into Logs values (1, 3);
insert into Logs values (2, 3);
insert into Logs values (3, 3);
insert into Logs values (4, 3);
insert into Logs values (5, 5);
insert into Logs values (6, 5);
insert into Logs values (7, 5);
insert into Logs values (8, 7);
insert into Logs values (9, 7);
SELECT DISTINCT l1.num AS ConsecutiveNums
FROM Logs l1
JOIN Logs l2 ON l2.id = l1.id + 1 AND l2.num = l1.num
JOIN Logs l3 ON l3.id = l1.id + 2 AND l3.num = l1.num;
E
