sqlite3 :memory: <<'E'
create table Employee (id int, name varchar(255), salary int, managerId int);
insert into Employee (id, name, salary, managerId) values (1, 'Joe', 70000, 3);
insert into Employee (id, name, salary, managerId) values (2, 'Henry', 80000, 4);
insert into Employee (id, name, salary, managerId) values (3, 'Sam', 60000, NULL);
insert into Employee (id, name, salary, managerId) values (4, 'Max', 90000, NULL);
.headers on
.mode column
SELECT e.name AS Employee
FROM Employee e
JOIN Employee m ON m.id = e.managerId
WHERE e.salary > m.salary;
E
