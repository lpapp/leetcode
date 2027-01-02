sqlite3 :memory: <<'E'
create table Insurance (pid int, tiv_2015 float, tiv_2016 float, lat float, lon float);
insert into Insurance values (1, 10, 5, 10, 10);
insert into Insurance values (2, 20, 20, 20, 20);
insert into Insurance values (3, 10, 30, 20, 20);
insert into Insurance values (4, 10, 40, 40, 40);
.headers on
.mode column
SELECT ROUND(SUM(i.tiv_2016), 2) AS tiv_2016
FROM Insurance i
WHERE EXISTS (SELECT 1 FROM Insurance j WHERE j.tiv_2015 = i.tiv_2015 AND j.pid != i.pid)
  AND NOT EXISTS (SELECT 1 FROM Insurance k WHERE k.lat = i.lat AND k.lon = i.lon AND k.pid != i.pid);

-- extra check: same lat but different lon must count as different cities; add a second location-unique match for tiv 10
insert into Insurance values (5, 10, 1.005, 10, 11);
SELECT ROUND(SUM(i.tiv_2016), 2) AS tiv_2016
FROM Insurance i
WHERE EXISTS (SELECT 1 FROM Insurance j WHERE j.tiv_2015 = i.tiv_2015 AND j.pid != i.pid)
  AND NOT EXISTS (SELECT 1 FROM Insurance k WHERE k.lat = i.lat AND k.lon = i.lon AND k.pid != i.pid);

-- extra check: nothing qualifies
delete from Insurance;
insert into Insurance values (1, 10, 5, 10, 10);
insert into Insurance values (2, 20, 20, 20, 20);
SELECT ROUND(SUM(i.tiv_2016), 2) AS tiv_2016
FROM Insurance i
WHERE EXISTS (SELECT 1 FROM Insurance j WHERE j.tiv_2015 = i.tiv_2015 AND j.pid != i.pid)
  AND NOT EXISTS (SELECT 1 FROM Insurance k WHERE k.lat = i.lat AND k.lon = i.lon AND k.pid != i.pid);
E
