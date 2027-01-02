sqlite3 :memory: <<'E'
create table Tree (id int, p_id int);
insert into Tree values (1, NULL);
insert into Tree values (2, 1);
insert into Tree values (3, 1);
insert into Tree values (4, 2);
insert into Tree values (5, 2);
.headers on
.mode column
SELECT id,
       CASE WHEN p_id IS NULL THEN 'Root'
            WHEN id IN (SELECT p_id FROM Tree WHERE p_id IS NOT NULL) THEN 'Inner'
            ELSE 'Leaf'
       END AS type
FROM Tree;

-- example 2: a single node
delete from Tree;
insert into Tree values (1, NULL);
SELECT id,
       CASE WHEN p_id IS NULL THEN 'Root'
            WHEN id IN (SELECT p_id FROM Tree WHERE p_id IS NOT NULL) THEN 'Inner'
            ELSE 'Leaf'
       END AS type
FROM Tree;
E
