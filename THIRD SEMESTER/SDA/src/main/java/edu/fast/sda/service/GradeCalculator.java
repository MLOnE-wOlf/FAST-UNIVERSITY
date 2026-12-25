package edu.fast.sda.service;
import java.util.List;

/** Owns all grading thresholds and GPA calculations (SRP). */
public class GradeCalculator {
    public record Grade(String letter,double points) {}
    public double total(double assignment,double quiz,double midterm,double finalExam){return assignment+quiz+midterm+finalExam;}
    public double percentage(double obtained,double maximum){if(maximum<=0)throw new IllegalArgumentException("Maximum marks must be greater than zero.");return obtained/maximum*100.0;}
    public Grade calculate(double total){if(total>=85)return new Grade("A",4.0);if(total>=80)return new Grade("A-",3.7);if(total>=75)return new Grade("B+",3.3);if(total>=70)return new Grade("B",3.0);if(total>=65)return new Grade("B-",2.7);if(total>=61)return new Grade("C+",2.3);if(total>=58)return new Grade("C",2.0);if(total>=55)return new Grade("C-",1.7);if(total>=50)return new Grade("D",1.0);return new Grade("F",0.0);}
    public double semesterGpa(List<CourseGrade> grades){double points=0,credits=0;for(CourseGrade g:grades){points+=g.gradePoints*g.creditHours;credits+=g.creditHours;}return credits==0?0:points/credits;}
    public double cumulativeGpa(List<CourseGrade> allSemesters){return semesterGpa(allSemesters);}
    public record CourseGrade(double gradePoints,int creditHours){}
}
