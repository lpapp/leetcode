sqlite3 :memory: <<'E'
create table Activity (user_id int, session_id int, activity_date date, activity_type varchar(20));
insert into Activity values (1, 1, '2019-07-20', 'open_session');
insert into Activity values (1, 1, '2019-07-20', 'scroll_down');
insert into Activity values (1, 1, '2019-07-20', 'end_session');
insert into Activity values (2, 4, '2019-07-20', 'open_session');
insert into Activity values (2, 4, '2019-07-21', 'send_message');
insert into Activity values (2, 4, '2019-07-21', 'end_session');
insert into Activity values (3, 2, '2019-07-21', 'open_session');
insert into Activity values (3, 2, '2019-07-21', 'send_message');
insert into Activity values (3, 2, '2019-07-21', 'end_session');
insert into Activity values (4, 3, '2019-06-25', 'open_session');
insert into Activity values (4, 3, '2019-06-25', 'end_session');
.headers on
.mode column
SELECT activity_date AS day, COUNT(DISTINCT user_id) AS active_users
FROM Activity
WHERE activity_date BETWEEN '2019-06-28' AND '2019-07-27'
GROUP BY activity_date;

-- boundary check: 06-27 and 07-28 must be excluded; 06-28 and 07-27 included
insert into Activity values (5, 9, '2019-06-27', 'open_session');
insert into Activity values (5, 9, '2019-06-28', 'open_session');
insert into Activity values (6, 8, '2019-07-27', 'open_session');
insert into Activity values (7, 7, '2019-07-28', 'open_session');
SELECT activity_date AS day, COUNT(DISTINCT user_id) AS active_users
FROM Activity
WHERE activity_date BETWEEN '2019-06-28' AND '2019-07-27'
GROUP BY activity_date;
E
