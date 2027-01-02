sqlite3 :memory: <<'E'
create table Trips (id int, client_id int, driver_id int, city_id int, status varchar(30), request_at varchar(50));
create table Users (users_id int, banned varchar(50), role varchar(10));
insert into Trips values (1, 1, 10, 1, 'completed', '2013-10-01');
insert into Trips values (2, 2, 11, 1, 'cancelled_by_driver', '2013-10-01');
insert into Trips values (3, 3, 12, 6, 'completed', '2013-10-01');
insert into Trips values (4, 4, 13, 6, 'cancelled_by_client', '2013-10-01');
insert into Trips values (5, 1, 10, 1, 'completed', '2013-10-02');
insert into Trips values (6, 2, 11, 6, 'completed', '2013-10-02');
insert into Trips values (7, 3, 12, 6, 'completed', '2013-10-02');
insert into Trips values (8, 2, 12, 12, 'completed', '2013-10-03');
insert into Trips values (9, 3, 10, 12, 'completed', '2013-10-03');
insert into Trips values (10, 4, 13, 12, 'cancelled_by_driver', '2013-10-03');
insert into Users values (1, 'No', 'client');
insert into Users values (2, 'Yes', 'client');
insert into Users values (3, 'No', 'client');
insert into Users values (4, 'No', 'client');
insert into Users values (10, 'No', 'driver');
insert into Users values (11, 'No', 'driver');
insert into Users values (12, 'No', 'driver');
insert into Users values (13, 'No', 'driver');
.headers on
.mode column
-- single join with OR
SELECT t.request_at AS Day, COUNT(*) AS rows_counted,
       ROUND(AVG(CASE WHEN t.status = 'completed' THEN 0.0 ELSE 1.0 END), 2) AS rate
FROM Trips t
JOIN Users u ON (u.users_id = t.client_id OR u.users_id = t.driver_id) AND u.banned = 'No'
WHERE t.request_at BETWEEN '2013-10-01' AND '2013-10-03'
GROUP BY t.request_at;

-- the two-join AND version, for comparison
SELECT t.request_at AS Day, COUNT(*) AS rows_counted,
       ROUND(AVG(CASE WHEN t.status = 'completed' THEN 0.0 ELSE 1.0 END), 2) AS rate
FROM Trips t
JOIN Users c ON c.users_id = t.client_id AND c.banned = 'No'
JOIN Users d ON d.users_id = t.driver_id AND d.banned = 'No'
WHERE t.request_at BETWEEN '2013-10-01' AND '2013-10-03'
GROUP BY t.request_at;
E

