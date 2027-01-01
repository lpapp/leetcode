sqlite3 :memory: <<'E'
create table Employees (employee_id int, name varchar(20), manager_id int, salary int);
insert into Employees (employee_id, name, manager_id, salary) values (3, 'Mila', 9, 60301);
insert into Employees (employee_id, name, manager_id, salary) values (12, 'Antonella', NULL, 31000);
insert into Employees (employee_id, name, manager_id, salary) values (13, 'Emery', NULL, 67084);
insert into Employees (employee_id, name, manager_id, salary) values (1, 'Kalel', 11, 21241);
insert into Employees (employee_id, name, manager_id, salary) values (9, 'Mikaela', NULL, 50937);
insert into Employees (employee_id, name, manager_id, salary) values (11, 'Joziah', 6, 28485);
.headers on
.mode column
SELECT e.employee_id
FROM Employees e
LEFT JOIN Employees m ON m.employee_id = e.manager_id
WHERE e.salary < 30000 AND e.manager_id IS NOT NULL AND m.employee_id IS NULL
ORDER BY e.employee_id;

SELECT employee_id
FROM Employees
WHERE salary < 30000 AND manager_id NOT IN (SELECT employee_id FROM Employees)
ORDER BY employee_id;
E
