package edu.fast.sda.model;
public record MarkRecord(int id, int studentId, String studentName, int courseId, String courseCode, String courseName,
                         String semester, double assignment, double quiz, double midterm, double finalExam,
                         double total, String letterGrade, double gradePoints, String status, int creditHours) {}
