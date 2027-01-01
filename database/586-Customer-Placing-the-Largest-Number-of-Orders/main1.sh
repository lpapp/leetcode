sqlite3 :memory: <<'E'
create table orders (order_number int, customer_number int);
insert into orders values (1, 1);
insert into orders values (2, 2);
insert into orders values (3, 3);
insert into orders values (4, 3);
.headers on
.mode column
SELECT customer_number
FROM orders
GROUP BY customer_number
ORDER BY COUNT(*) DESC
LIMIT 1;

-- follow-up: add a tie, customer 2 also gets a second order
insert into orders values (5, 2);
SELECT customer_number
FROM orders
GROUP BY customer_number
HAVING COUNT(*) = (SELECT MAX(cnt) FROM (SELECT COUNT(*) AS cnt FROM orders GROUP BY customer_number));
E
