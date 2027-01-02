sqlite3 :memory: <<'E'
create table Customer (customer_id int, product_key int);
create table Product (product_key int);
insert into Customer values (1, 5);
insert into Customer values (2, 6);
insert into Customer values (3, 5);
insert into Customer values (3, 6);
insert into Customer values (1, 6);
insert into Product values (5);
insert into Product values (6);
.headers on
.mode column
SELECT customer_id
FROM Customer
GROUP BY customer_id
HAVING COUNT(DISTINCT product_key) = (SELECT COUNT(*) FROM Product);

-- duplicate check: customer 2 buys product 6 three more times; still must not qualify
insert into Customer values (2, 6);
insert into Customer values (2, 6);
insert into Customer values (2, 6);
SELECT customer_id
FROM Customer
GROUP BY customer_id
HAVING COUNT(DISTINCT product_key) = (SELECT COUNT(*) FROM Product);
E
