sqlite3 :memory: <<'E'
create table Person (personId int, firstName varchar(255), lastName varchar(255));
create table Address (addressId int, personId int, city varchar(255), state varchar(255));
insert into Person (personId, lastName, firstName) values (1, 'Wang', 'Allen');
insert into Person (personId, lastName, firstName) values (2, 'Alice', 'Bob');
insert into Address (addressId, personId, city, state) values (1, 2, 'New York City', 'New York');
insert into Address (addressId, personId, city, state) values (2, 3, 'Leetcode', 'California');
.headers on
.mode column
SELECT p.firstName, p.lastName, a.city, a.state
FROM Person p
LEFT JOIN Address a ON a.personId = p.personId;
E
