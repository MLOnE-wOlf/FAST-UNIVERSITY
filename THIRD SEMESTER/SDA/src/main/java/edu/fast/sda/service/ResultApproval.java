package edu.fast.sda.service;
import edu.fast.sda.db.Database;
import edu.fast.sda.model.*;
import edu.fast.sda.repository.ResultRepository;
import edu.fast.sda.security.AccessControl;
import java.sql.*;

/** Handles result submission, independent review, approval and rejection (SRP). */
public class ResultApproval {
    private final ResultRepository repository; private final AuditLog audit;
    public ResultApproval(ResultRepository repository,AuditLog audit){this.repository=repository;this.audit=audit;}
    public void submit(User teacher,int id)throws Exception{AccessControl.requireRole(teacher,"TEACHER");MarkRecord r=repository.findById(id);if(r==null)throw new IllegalArgumentException("Result not found.");try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("SELECT COUNT(*) FROM courses WHERE id=? AND teacher_id=?")){p.setInt(1,r.courseId());p.setInt(2,teacher.teacherId()==null?-1:teacher.teacherId());try(ResultSet rs=p.executeQuery()){if(!rs.next()||rs.getInt(1)==0)throw new SecurityException("You can only submit results for your assigned courses.");}}if(!"DRAFT".equals(r.status())&&!"REJECTED".equals(r.status()))throw new IllegalStateException("Only draft or rejected records can be submitted.");repository.changeStatus(id,"PENDING",null,teacher.id());audit.record(r.studentId(),r.courseId(),r.status(),"PENDING",teacher.username(),"SUBMIT","Result submitted for approval");}
    public void approve(User controller,int id)throws Exception{AccessControl.requireRole(controller,"EXAM_CONTROLLER");MarkRecord r=repository.findById(id);if(r==null||!"PENDING".equals(r.status()))throw new IllegalStateException("Only pending results can be approved.");try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("SELECT submitted_by FROM marks WHERE id=?")){p.setInt(1,id);try(ResultSet rs=p.executeQuery()){if(rs.next()&&rs.getInt(1)==controller.id())throw new SecurityException("A user cannot approve their own submission.");}}repository.changeStatus(id,"APPROVED",null,controller.id());audit.record(r.studentId(),r.courseId(),"PENDING","APPROVED",controller.username(),"APPROVE","Result approved");}
    public void reject(User controller,int id,String reason)throws Exception{AccessControl.requireRole(controller,"EXAM_CONTROLLER");if(reason==null||reason.isBlank())throw new IllegalArgumentException("A rejection reason is required.");MarkRecord r=repository.findById(id);if(r==null||!"PENDING".equals(r.status()))throw new IllegalStateException("Only pending results can be rejected.");repository.changeStatus(id,"REJECTED",reason,controller.id());audit.record(r.studentId(),r.courseId(),"PENDING","REJECTED",controller.username(),"REJECT",reason);}
}
