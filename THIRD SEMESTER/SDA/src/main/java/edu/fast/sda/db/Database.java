package edu.fast.sda.db;

import edu.fast.sda.security.PasswordHasher;
import java.nio.file.Files;
import java.nio.file.Path;
import java.sql.*;

/** SQLite connection factory and schema/bootstrap owner (data-access infrastructure). */
public final class Database {
    private static final String URL = "jdbc:sqlite:student-results.db";
    private Database() {}
    public static Connection connect() throws SQLException {
        Connection c = DriverManager.getConnection(URL);
        try (Statement s = c.createStatement()) { s.execute("PRAGMA foreign_keys = ON"); s.execute("PRAGMA busy_timeout = 5000"); }
        return c;
    }
    public static void initialize() throws Exception {
        try (Connection c = connect(); Statement s = c.createStatement()) {
            s.execute("CREATE TABLE IF NOT EXISTS users(id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT UNIQUE NOT NULL, password_hash TEXT NOT NULL, full_name TEXT NOT NULL, role TEXT NOT NULL CHECK(role IN ('TEACHER','EXAM_CONTROLLER','STUDENT')), student_id INTEGER, teacher_id INTEGER)");
            s.execute("CREATE TABLE IF NOT EXISTS students(id INTEGER PRIMARY KEY, full_name TEXT NOT NULL, email TEXT UNIQUE NOT NULL, department TEXT NOT NULL, program TEXT NOT NULL, semester TEXT NOT NULL)");
            s.execute("CREATE TABLE IF NOT EXISTS teachers(id INTEGER PRIMARY KEY, full_name TEXT NOT NULL, email TEXT UNIQUE NOT NULL, department TEXT NOT NULL)");
            s.execute("CREATE TABLE IF NOT EXISTS courses(id INTEGER PRIMARY KEY AUTOINCREMENT, code TEXT UNIQUE NOT NULL, name TEXT NOT NULL, credit_hours INTEGER NOT NULL CHECK(credit_hours BETWEEN 1 AND 6), teacher_id INTEGER, FOREIGN KEY(teacher_id) REFERENCES teachers(id))");
            s.execute("CREATE TABLE IF NOT EXISTS enrollments(student_id INTEGER NOT NULL, course_id INTEGER NOT NULL, semester TEXT NOT NULL, PRIMARY KEY(student_id,course_id,semester), FOREIGN KEY(student_id) REFERENCES students(id), FOREIGN KEY(course_id) REFERENCES courses(id))");
            s.execute("CREATE TABLE IF NOT EXISTS marks(id INTEGER PRIMARY KEY AUTOINCREMENT, student_id INTEGER NOT NULL, course_id INTEGER NOT NULL, semester TEXT NOT NULL, assignment REAL NOT NULL CHECK(assignment BETWEEN 0 AND 10), quiz REAL NOT NULL CHECK(quiz BETWEEN 0 AND 10), midterm REAL NOT NULL CHECK(midterm BETWEEN 0 AND 20), final_exam REAL NOT NULL CHECK(final_exam BETWEEN 0 AND 60), status TEXT NOT NULL DEFAULT 'DRAFT' CHECK(status IN ('DRAFT','PENDING','APPROVED','REJECTED')), rejection_reason TEXT, submitted_by INTEGER, approved_by INTEGER, updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP, UNIQUE(student_id,course_id,semester), FOREIGN KEY(student_id) REFERENCES students(id), FOREIGN KEY(course_id) REFERENCES courses(id))");
            s.execute("CREATE TABLE IF NOT EXISTS audit_logs(id INTEGER PRIMARY KEY AUTOINCREMENT, student_id INTEGER, course_id INTEGER, previous_marks TEXT, updated_marks TEXT, actor TEXT NOT NULL, action TEXT NOT NULL, details TEXT, created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP)");
            s.execute("CREATE TABLE IF NOT EXISTS recheck_requests(id INTEGER PRIMARY KEY AUTOINCREMENT, student_id INTEGER NOT NULL, course_id INTEGER NOT NULL, semester TEXT NOT NULL, reason TEXT NOT NULL, status TEXT NOT NULL DEFAULT 'PENDING', decision TEXT, created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP, updated_at TEXT, FOREIGN KEY(student_id) REFERENCES students(id), FOREIGN KEY(course_id) REFERENCES courses(id))");
            s.execute("CREATE INDEX IF NOT EXISTS idx_marks_student ON marks(student_id)");
            s.execute("CREATE INDEX IF NOT EXISTS idx_marks_status ON marks(status)");
        }
        seed();
    }
    private static void seed() throws Exception {
        try (Connection c = connect()) {
            if (count(c, "students") == 0) {
                try (PreparedStatement p = c.prepareStatement("INSERT INTO students VALUES(?,?,?,?,?,?)")) {
                    Object[][] rows = {{1001,"Ayesha Khan","ayesha@fast.edu.pk","Computing","BS Computer Science","3"},{1002,"Hamza Ali","hamza@fast.edu.pk","Computing","BS Computer Science","3"},{1003,"Sara Ahmed","sara@fast.edu.pk","Computing","BS Computer Science","3"}};
                    for (Object[] r: rows) { for(int i=0;i<r.length;i++) p.setObject(i+1,r[i]); p.executeUpdate(); }
                }
            }
            if (count(c, "teachers") == 0) try (Statement s=c.createStatement()) { s.executeUpdate("INSERT INTO teachers VALUES(501,'Dr. Ahmed','ahmed@fast.edu.pk','Computing'),(502,'Ms. Fatima','fatima@fast.edu.pk','Computing')"); }
            if (count(c, "courses") == 0) try (Statement s=c.createStatement()) { s.executeUpdate("INSERT INTO courses(code,name,credit_hours,teacher_id) VALUES('CS201','Data Structures',3,501),('CS203','Software Design and Analysis',3,502),('CS205','Computer Organization',3,501)"); }
            if (count(c, "enrollments") == 0) try (Statement s=c.createStatement()) { s.executeUpdate("INSERT INTO enrollments SELECT s.id,c.id,'Fall-2026' FROM students s CROSS JOIN courses c"); }
            if (count(c, "users") == 0) try (PreparedStatement p=c.prepareStatement("INSERT INTO users(username,password_hash,full_name,role,student_id,teacher_id) VALUES(?,?,?,?,?,?)")) {
                addUser(p,"teacher","Teacher@123","Dr. Ahmed","TEACHER",null,501); addUser(p,"controller","Controller@123","Exam Controller","EXAM_CONTROLLER",null,null);
                addUser(p,"student1001","Student@123","Ayesha Khan","STUDENT",1001,null); addUser(p,"student1002","Student@123","Hamza Ali","STUDENT",1002,null); addUser(p,"student1003","Student@123","Sara Ahmed","STUDENT",1003,null);
            }
        }
    }
    private static void addUser(PreparedStatement p,String u,String pw,String n,String role,Integer sid,Integer tid)throws Exception { p.setString(1,u);p.setString(2,PasswordHasher.hash(pw));p.setString(3,n);p.setString(4,role);if(sid==null)p.setNull(5,Types.INTEGER);else p.setInt(5,sid);if(tid==null)p.setNull(6,Types.INTEGER);else p.setInt(6,tid);p.executeUpdate(); }
    private static int count(Connection c,String table)throws SQLException { try(Statement s=c.createStatement();ResultSet r=s.executeQuery("SELECT COUNT(*) FROM "+table)){return r.next()?r.getInt(1):0;} }
    public static Path databasePath(){return Path.of("student-results.db").toAbsolutePath();}
}
