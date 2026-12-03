package edu.fast.sda.service;
import edu.fast.sda.db.Database;
import edu.fast.sda.model.User;
import edu.fast.sda.security.PasswordHasher;
import java.sql.*;

public class AuthenticationService {
    public User login(String username,String password)throws Exception{if(username==null||username.isBlank()||password==null||password.isBlank())throw new IllegalArgumentException("Enter both username and password.");try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("SELECT * FROM users WHERE username=?")){p.setString(1,username.trim());try(ResultSet r=p.executeQuery()){if(!r.next()||!PasswordHasher.verify(password,r.getString("password_hash")))throw new SecurityException("Invalid username or password.");int sid=r.getInt("student_id");Integer student=r.wasNull()?null:sid;int tid=r.getInt("teacher_id");Integer teacher=r.wasNull()?null:tid;return new User(r.getInt("id"),r.getString("username"),r.getString("full_name"),r.getString("role"),student,teacher);}}}
}
