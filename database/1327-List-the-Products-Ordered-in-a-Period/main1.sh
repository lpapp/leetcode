sqlite3 :memory: <<'E'
create table Products (product_id int, product_name varchar(40), product_category varchar(40));
create table Orders (product_id int, order_date date, unit int);
insert into Products values (1, 'Leetcode Solutions', 'Book');
insert into Products values (2, 'Jewels of Stringology', 'Book');
insert into Products values (3, 'HP', 'Laptop');
insert into Products values (4, 'Lenovo', 'Laptop');
insert into Products values (5, 'Leetcode Kit', 'T-shirt');
insert into Orders values (1, '2020-02-05', 60);
insert into Orders values (1, '2020-02-10', 70);
insert into Orders values (2, '2020-01-18', 30);
insert into Orders values (2, '2020-02-11', 80);
insert into Orders values (3, '2020-02-17', 2);
insert into Orders values (3, '2020-02-24', 3);
insert into Orders values (4, '2020-03-01', 20);
insert into Orders values (4, '2020-03-04', 30);
insert into Orders values (4, '2020-03-04', 60);
insert into Orders values (5, '2020-02-25', 50);
insert into Orders values (5, '2020-02-27', 50);
insert into Orders values (5, '2020-03-01', 50);
.headers on
.mode column
SELECT p.product_name, SUM(o.unit) AS unit
FROM Products p
JOIN Orders o ON o.product_id = p.product_id
WHERE o.order_date BETWEEN '2020-02-01' AND '2020-02-29'
GROUP BY p.product_id, p.product_name
HAVING SUM(o.unit) >= 100;

-- boundary check: 01-31 and 03-01 must be excluded, 02-01 and 02-29 included
insert into Orders values (3, '2020-01-31', 500);
insert into Orders values (3, '2020-03-01', 500);
insert into Orders values (4, '2020-02-01', 40);
insert into Orders values (4, '2020-02-29', 60);
SELECT p.product_name, SUM(o.unit) AS unit
FROM Products p
JOIN Orders o ON o.product_id = p.product_id
WHERE o.order_date BETWEEN '2020-02-01' AND '2020-02-29'
GROUP BY p.product_id, p.product_name
HAVING SUM(o.unit) >= 100;
E
