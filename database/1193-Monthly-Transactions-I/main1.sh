sqlite3 :memory: <<'E'
create table Transactions (id int, country varchar(4), state varchar(10), amount int, trans_date date);
insert into Transactions values (121, 'US', 'approved', 1000, '2018-12-18');
insert into Transactions values (122, 'US', 'declined', 2000, '2018-12-19');
insert into Transactions values (123, 'US', 'approved', 2000, '2019-01-01');
insert into Transactions values (124, 'DE', 'approved', 2000, '2019-01-07');
.headers on
.mode column
SELECT SUBSTR(trans_date, 1, 7) AS month,
       country,
       COUNT(*) AS trans_count,
       COUNT(CASE WHEN state = 'approved' THEN 1 END) AS approved_count,
       SUM(amount) AS trans_total_amount,
       SUM(CASE WHEN state = 'approved' THEN amount ELSE 0 END) AS approved_total_amount
FROM Transactions
GROUP BY SUBSTR(trans_date, 1, 7), country;

-- extra check: a month/country with only declined transactions
insert into Transactions values (125, 'FR', 'declined', 500, '2019-02-03');
SELECT SUBSTR(trans_date, 1, 7) AS month, country, COUNT(*) AS trans_count,
       COUNT(CASE WHEN state = 'approved' THEN 1 END) AS approved_count,
       SUM(amount) AS trans_total_amount,
       SUM(CASE WHEN state = 'approved' THEN amount ELSE 0 END) AS approved_total_amount
FROM Transactions WHERE country = 'FR'
GROUP BY SUBSTR(trans_date, 1, 7), country;
E
