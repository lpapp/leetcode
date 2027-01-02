acat > Test.java <<'E'
import java.sql.*;
public class Test {
    public static void main(String[] a) throws Exception {
        Class.forName("org.sqlite.JDBC");
        try (Connection c = DriverManager.getConnection("jdbc:sqlite::memory:"); Statement st = c.createStatement()) {
            try (ResultSet r = st.executeQuery("select sqlite_version()")) { r.next(); System.out.println("sqlite " + r.getString(1)); }
            st.execute("create table Employees (employee_id int, employee_name varchar(100), manager_id int, salary int, department varchar(50))");
            String[] rows = {"(1,'Alice',NULL,12000,'Executive')","(2,'Bob',1,10000,'Sales')","(3,'Charlie',1,10000,'Engineering')","(4,'David',2,7500,'Sales')","(5,'Eva',2,7500,'Sales')","(6,'Frank',3,9000,'Engineering')","(7,'Grace',3,8500,'Engineering')","(8,'Hank',4,6000,'Sales')","(9,'Ivy',6,7000,'Engineering')","(10,'Judy',6,7000,'Engineering')"};
            for (String r : rows) st.execute("insert into Employees values " + r);
            String q = "WITH RECURSIVE lvl AS (" +
                " SELECT employee_id, 1 AS level FROM Employees WHERE manager_id IS NULL" +
                " UNION ALL SELECT e.employee_id, l.level + 1 FROM Employees e JOIN lvl l ON e.manager_id = l.employee_id)," +
                " sub AS (" +
                " SELECT employee_id AS root_id, employee_id AS emp_id, salary FROM Employees" +
                " UNION ALL SELECT s.root_id, e.employee_id, e.salary FROM sub s JOIN Employees e ON e.manager_id = s.emp_id)," +
                " agg AS (SELECT root_id, COUNT(*) - 1 AS team_size, SUM(salary) AS budget FROM sub GROUP BY root_id)" +
                " SELECT e.employee_id, e.employee_name, l.level, a.team_size, a.budget" +
                " FROM Employees e JOIN lvl l ON l.employee_id = e.employee_id JOIN agg a ON a.root_id = e.employee_id" +
                " ORDER BY l.level, a.budget DESC, e.employee_name";
            try (ResultSet r = st.executeQuery(q)) {
                System.out.println("employee_id | employee_name | level | team_size | budget");
                while (r.next()) System.out.println(r.getInt(1) + " | " + r.getString(2) + " | " + r.getInt(3) + " | " + r.getInt(4) + " | " + r.getInt(5));
            }
        }
    }
}
E
java -cp sqlite-jdbc-3.46.1.1.jar Test.java
