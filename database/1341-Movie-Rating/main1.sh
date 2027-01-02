sqlite3 :memory: <<'E'
create table Movies (movie_id int, title varchar(30));
create table Users (user_id int, name varchar(30));
create table MovieRating (movie_id int, user_id int, rating int, created_at date);
insert into Movies values (1, 'Avengers');
insert into Movies values (2, 'Frozen 2');
insert into Movies values (3, 'Joker');
insert into Users values (1, 'Daniel');
insert into Users values (2, 'Monica');
insert into Users values (3, 'Maria');
insert into Users values (4, 'James');
insert into MovieRating values (1, 1, 3, '2020-01-12');
insert into MovieRating values (1, 2, 4, '2020-02-11');
insert into MovieRating values (1, 3, 2, '2020-02-12');
insert into MovieRating values (1, 4, 1, '2020-01-01');
insert into MovieRating values (2, 1, 5, '2020-02-17');
insert into MovieRating values (2, 2, 2, '2020-02-01');
insert into MovieRating values (2, 3, 2, '2020-03-01');
insert into MovieRating values (3, 1, 3, '2020-02-22');
insert into MovieRating values (3, 2, 4, '2020-02-25');
.headers on
.mode column
SELECT name AS results
FROM (
    SELECT u.name
    FROM MovieRating r
    JOIN Users u ON u.user_id = r.user_id
    GROUP BY u.user_id, u.name
    ORDER BY COUNT(*) DESC, u.name
    LIMIT 1
) a
UNION ALL
SELECT title
FROM (
    SELECT m.title
    FROM MovieRating r
    JOIN Movies m ON m.movie_id = r.movie_id
    WHERE r.created_at BETWEEN '2020-02-01' AND '2020-02-29'
    GROUP BY m.movie_id, m.title
    ORDER BY AVG(r.rating) DESC, m.title
    LIMIT 1
) b;
E
