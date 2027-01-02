sqlite3 :memory: <<'E'
create table Students (student_id int, student_name varchar(20));
create table Subjects (subject_name varchar(20));
create table Examinations (student_id int, subject_name varchar(20));
insert into Students values (1, 'Alice');
insert into Students values (2, 'Bob');
insert into Students values (13, 'John');
insert into Students values (6, 'Alex');
insert into Subjects values ('Math');
insert into Subjects values ('Physics');
insert into Subjects values ('Programming');
insert into Examinations values (1, 'Math');
insert into Examinations values (1, 'Physics');
insert into Examinations values (1, 'Programming');
insert into Examinations values (2, 'Programming');
insert into Examinations values (1, 'Physics');
insert into Examinations values (1, 'Math');
insert into Examinations values (13, 'Math');
insert into Examinations values (13, 'Programming');
insert into Examinations values (13, 'Physics');
insert into Examinations values (2, 'Math');
insert into Examinations values (1, 'Math');
.headers on
.mode column
SELECT s.student_id, s.student_name, sub.subject_name, COUNT(e.subject_name) AS attended_exams
FROM Students s
CROSS JOIN Subjects sub
LEFT JOIN Examinations e ON e.student_id = s.student_id AND e.subject_name = sub.subject_name
GROUP BY s.student_id, s.student_name, sub.subject_name
ORDER BY s.student_id, sub.subject_name;
E
