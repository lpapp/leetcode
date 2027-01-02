sqlite3 :memory: <<'E'
create table Employee (id int, name varchar(255), salary int, departmentId int);
create table Department (id int, name varchar(255));
insert into Employee values (1, 'Joe', 70000, 1);
insert into Employee values (2, 'Jim', 90000, 1);
insert into Employee values (3, 'Henry', 80000, 2);
insert into Employee values (4, 'Sam', 60000, 2);
insert into Employee values (5, 'Max', 90000, 1);
insert into Department values (1, 'IT');
insert into Department values (2, 'Sales');
.headers on
.mode column
SELECT d.name AS Department, e.name AS Employee, e.salary AS Salary
FROM Employee e
JOIN Department d ON d.id = e.departmentId
WHERE e.salary = (SELECT MAX(salary) FROM Employee WHERE departmentId = e.departmentId);

-- extra check: a department with a single employee, and a department that has no employees
insert into Employee values (6, 'Solo', 100, 3);
insert into Department values (3, 'Ops');
insert into Department values (4, 'Empty');
SELECT d.name AS Department, e.name AS Employee, e.salary AS Salary
FROM Employee e
JOIN Department d ON d.id = e.departmentId
WHERE e.salary = (SELECT MAX(salary) FROM Employee WHERE departmentId = e.departmentId);
E
