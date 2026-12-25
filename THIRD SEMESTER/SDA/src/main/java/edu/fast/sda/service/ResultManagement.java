package edu.fast.sda.service;
import edu.fast.sda.model.*;
import edu.fast.sda.repository.ResultRepository;
import edu.fast.sda.security.AccessControl;
import java.util.List;

/** High-level result service depends only on the ResultRepository abstraction (DIP). */
public class ResultManagement {
    private final ResultRepository repository;
    public ResultManagement(ResultRepository repository){this.repository=repository;}
    public List<MarkRecord> allResults(User user)throws Exception{AccessControl.requireRole(user,"TEACHER","EXAM_CONTROLLER");return repository.findAll();}
    public List<MarkRecord> studentResults(User user,int studentId)throws Exception{AccessControl.requireRole(user,"STUDENT");if(user.studentId()==null||user.studentId()!=studentId)throw new SecurityException("Students can only access their own results.");return repository.findForStudent(studentId);}
    public MarkRecord find(int id)throws Exception{return repository.findById(id);}
}
