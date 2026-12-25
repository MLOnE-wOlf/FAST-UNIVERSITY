package edu.fast.sda.repository;
import edu.fast.sda.model.MarkRecord;
import java.util.List;

/** Abstraction required by DIP: business services depend on this interface, not SQLite. */
public interface ResultRepository {
    int create(int studentId,int courseId,String semester,double assignment,double quiz,double midterm,double finalExam) throws Exception;
    List<MarkRecord> findAll() throws Exception;
    List<MarkRecord> findForStudent(int studentId) throws Exception;
    MarkRecord findById(int id) throws Exception;
    void update(int id,double assignment,double quiz,double midterm,double finalExam) throws Exception;
    void delete(int id) throws Exception;
    void changeStatus(int id,String status,String reason,int actorId) throws Exception;
}
