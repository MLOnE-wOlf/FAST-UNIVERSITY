package edu.fast.sda.service;
import edu.fast.sda.db.Database;
import java.sql.*;
import java.util.*;

/** Append-only audit service. Application UI exposes read access only. */
public class AuditLog {
    public void record(Integer studentId,Integer courseId,String before,String after,String actor,String action,String details)throws Exception{
        try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("INSERT INTO audit_logs(student_id,course_id,previous_marks,updated_marks,actor,action,details) VALUES(?,?,?,?,?,?,?)")){if(studentId==null)p.setNull(1,Types.INTEGER);else p.setInt(1,studentId);if(courseId==null)p.setNull(2,Types.INTEGER);else p.setInt(2,courseId);p.setString(3,before);p.setString(4,after);p.setString(5,actor);p.setString(6,action);p.setString(7,details);p.executeUpdate();}}
    public List<String[]> all()throws Exception{List<String[]> rows=new ArrayList<>();try(Connection c=Database.connect();Statement s=c.createStatement();ResultSet r=s.executeQuery("SELECT id,student_id,course_id,previous_marks,updated_marks,actor,action,created_at,details FROM audit_logs ORDER BY id DESC")){while(r.next())rows.add(new String[]{r.getString(1),r.getString(2),r.getString(3),r.getString(4),r.getString(5),r.getString(6),r.getString(7),r.getString(8),r.getString(9)});}return rows;}
}
