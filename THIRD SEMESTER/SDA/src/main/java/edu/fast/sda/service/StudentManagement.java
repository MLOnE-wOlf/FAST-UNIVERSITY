package edu.fast.sda.service;
import edu.fast.sda.db.Database;
import edu.fast.sda.model.User;
import edu.fast.sda.security.AccessControl;
import java.sql.*;
import java.util.regex.Pattern;

/** Student directory CRUD, separate from marks and grading responsibilities. */
public class StudentManagement {
    private static final Pattern EMAIL=Pattern.compile("^[A-Za-z0-9+_.-]+@[A-Za-z0-9.-]+$");
    public void create(User actor,int id,String name,String email,String department,String program,String semester)throws Exception {
        AccessControl.requireRole(actor,"EXAM_CONTROLLER");validate(name,email,department,program,semester);
        try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("INSERT INTO students(id,full_name,email,department,program,semester) VALUES(?,?,?,?,?,?)")){p.setInt(1,id);p.setString(2,name.trim());p.setString(3,email.trim());p.setString(4,department.trim());p.setString(5,program.trim());p.setString(6,semester.trim());p.executeUpdate();}
    }
    public void update(User actor,int id,String name,String email,String department,String program,String semester)throws Exception {
        AccessControl.requireRole(actor,"EXAM_CONTROLLER");validate(name,email,department,program,semester);
        try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("UPDATE students SET full_name=?,email=?,department=?,program=?,semester=? WHERE id=?")){p.setString(1,name.trim());p.setString(2,email.trim());p.setString(3,department.trim());p.setString(4,program.trim());p.setString(5,semester.trim());p.setInt(6,id);if(p.executeUpdate()==0)throw new IllegalArgumentException("Student not found.");}
    }
    public void delete(User actor,int id)throws Exception {
        AccessControl.requireRole(actor,"EXAM_CONTROLLER");
        try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("DELETE FROM students WHERE id=?")){p.setInt(1,id);if(p.executeUpdate()==0)throw new IllegalArgumentException("Student not found. Students referenced by academic records cannot be deleted.");}
    }
    private void validate(String name,String email,String department,String program,String semester){if(name==null||name.isBlank()||department==null||department.isBlank()||program==null||program.isBlank()||semester==null||semester.isBlank())throw new IllegalArgumentException("All student fields are required.");if(email==null||!EMAIL.matcher(email.trim()).matches())throw new IllegalArgumentException("Enter a valid email address.");}
}
