package edu.fast.sda;
import edu.fast.sda.service.GradeCalculator;
import edu.fast.sda.security.PasswordHasher;
import java.util.List;

/** Dependency-free smoke tests for deterministic business/security logic. */
public class LogicSmokeTest {
    public static void main(String[] args) {
        GradeCalculator g=new GradeCalculator();
        check(g.total(8,9,17,51)==85,"total marks");
        check(g.calculate(85).letter().equals("A") && g.calculate(85).points()==4.0,"A grade");
        check(g.calculate(49).letter().equals("F"),"fail grade");
        double gpa=g.semesterGpa(List.of(new GradeCalculator.CourseGrade(4.0,3),new GradeCalculator.CourseGrade(3.0,3)));
        check(Math.abs(gpa-3.5)<0.0001,"weighted semester GPA");
        String hash=PasswordHasher.hash("SamplePass123");
        check(PasswordHasher.verify("SamplePass123",hash),"password verify");
        check(!PasswordHasher.verify("wrong",hash),"wrong password rejected");
        System.out.println("PASS: 6 business/security smoke checks");
    }
    private static void check(boolean condition,String name){if(!condition)throw new AssertionError(name);}
}
