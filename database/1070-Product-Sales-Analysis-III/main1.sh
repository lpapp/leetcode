sqlite3 :memory: <<'E'
create table Sales (sale_id int, product_id int, year int, quantity int, price int);
insert into Sales values (1, 100, 2008, 10, 5000);
insert into Sales values (2, 100, 2009, 12, 5000);
insert into Sales values (7, 200, 2011, 15, 9000);
.headers on
.mode column
SELECT s.product_id, s.year AS first_year, s.quantity, s.price
FROM Sales s
JOIN (SELECT product_id, MIN(year) AS first_year FROM Sales GROUP BY product_id) f
  ON f.product_id = s.product_id AND f.first_year = s.year;

-- extra check: two sales of product 300 in its first year (both must be returned), one later sale (must not)
insert into Sales values (8, 300, 2010, 1, 10);
insert into Sales values (9, 300, 2010, 2, 20);
insert into Sales values (10, 300, 2012, 3, 30);
SELECT s.product_id, s.year AS first_year, s.quantity, s.price
FROM Sales s
JOIN (SELECT product_id, MIN(year) AS first_year FROM Sales GROUP BY product_id) f
  ON f.product_id = s.product_id AND f.first_year = s.year;
E
