package edu.fast.sda.service;

import edu.fast.sda.model.*;
import edu.fast.sda.repository.ResultRepository;
import edu.fast.sda.security.AccessControl;
import java.sql.*;
import java.util.List;
import edu.fast.sda.db.Database;

/** Owns teacher mark-entry CRUD and validation (SRP). */
public class MarksManagement {
    private final ResultRepository repository; private final AuditLog audit;
    public MarksManagement(ResultRepository repository,AuditLog audit){this.repository=repository;this.audit=audit;}
    public int create(User actor,int sid,int cid,String sem,double a,double q,double m,double f)throws Exception{AccessControl.requireRole(actor,"TEACHER");validate(actor,sid,cid,sem,a,q,m,f);int id=repository.create(sid,cid,sem,a,q,m,f);audit.record(sid,cid,"—",format(a,q,m,f),actor.username(),"CREATE","New marks record #"+id);return id;}
    public void update(User actor,int id,double a,double q,double m,double f)throws Exception{AccessControl.requireRole(actor,"TEACHER");validateMarks(a,q,m,f);MarkRecord old=repository.findById(id);if(old==null)throw new IllegalArgumentException("Marks record not found.");requireAssignedCourse(actor,old.courseId());if(!"DRAFT".equals(old.status())&&!"REJECTED".equals(old.status()))throw new IllegalStateException("Submitted or approved marks cannot be changed by a teacher.");repository.update(id,a,q,m,f);audit.record(old.studentId(),old.courseId(),format(old.assignment(),old.quiz(),old.midterm(),old.finalExam()),format(a,q,m,f),actor.username(),"UPDATE","Marks record #"+id+" updated");}
    public void delete(User actor,int id)throws Exception{AccessControl.requireRole(actor,"TEACHER");MarkRecord old=repository.findById(id);if(old==null)throw new IllegalArgumentException("Marks record not found.");requireAssignedCourse(actor,old.courseId());if(!"DRAFT".equals(old.status())&&!"REJECTED".equals(old.status()))throw new IllegalStateException("Only draft or rejected marks can be deleted.");audit.record(old.studentId(),old.courseId(),format(old.assignment(),old.quiz(),old.midterm(),old.finalExam()),"—",actor.username(),"DELETE","Marks record #"+id+" deleted");repository.delete(id);}
    public List<MarkRecord> all(User actor)throws Exception{AccessControl.requireRole(actor,"TEACHER","EXAM_CONTROLLER");List<MarkRecord> records=repository.findAll();if("EXAM_CONTROLLER".equals(actor.role()))return records;if(actor.teacherId()==null)throw new SecurityException("Teacher account is not linked to a teacher record.");java.util.Set<Integer> assigned=new java.util.HashSet<>();try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("SELECT id FROM courses WHERE teacher_id=?")){p.setInt(1,actor.teacherId());try(ResultSet r=p.executeQuery()){while(r.next())assigned.add(r.getInt(1));}}return records.stream().filter(r->assigned.contains(r.courseId())).toList();}
    private void validate(User actor,int sid,int cid,String sem,double a,double q,double m,double f)throws Exception{requireAssignedCourse(actor,cid);if(sem==null||sem.isBlank())throw new IllegalArgumentException("Semester is required.");try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("SELECT COUNT(*) FROM enrollments WHERE student_id=? AND course_id=? AND semester=?")){p.setInt(1,sid);p.setInt(2,cid);p.setString(3,sem);try(ResultSet r=p.executeQuery()){if(!r.next()||r.getInt(1)==0)throw new IllegalArgumentException("Student is not enrolled in this course and semester.");}}validateMarks(a,q,m,f);}
    private void requireAssignedCourse(User actor,int courseId)throws Exception{
        if(actor.teacherId()==null)throw new SecurityException("Teacher account is not linked to a teacher record.");
        try(Connection c=Database.connect();PreparedStatement p=c.prepareStatement("SELECT COUNT(*) FROM courses WHERE id=? AND teacher_id=?")){p.setInt(1,courseId);p.setInt(2,actor.teacherId());try(ResultSet r=p.executeQuery()){if(!r.next()||r.getInt(1)==0)throw new SecurityException("You can only manage marks for your assigned courses.");}}
    }
    private void validateMarks(double a,double q,double m,double f){if(a<0||a>10||q<0||q>10||m<0||m>20||f<0||f>60)throw new IllegalArgumentException("Marks out of range. Maximums: assignment 10, quiz 10, midterm 20, final 60.");}
    private String format(double a,double q,double m,double f){return "Assignment="+a+", Quiz="+q+", Midterm="+m+", Final="+f+", Total="+(a+q+m+f);}
}
