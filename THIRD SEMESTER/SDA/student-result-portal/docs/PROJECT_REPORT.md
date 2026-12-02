# Student Result and Grade Management Portal

**Software Design and Analysis – Assignment 05**  
**Selected Scenario:** Scenario 5 – Student Result and Grade Management Portal  
**Institution:** National University of Computer & Emerging Sciences, Peshawar Campus  
**Semester:** Fall 2026

**Group members:** [Add 2–3 group members and registration numbers]  
**GitHub repository:** [Insert accessible repository URL]  
**Demo video (maximum 3 minutes):** [Insert accessible video URL]

## 1. Introduction

The Student Result and Grade Management Portal is a Java desktop application designed to manage student academic records. It supports teacher mark entry, automatic grading, independent exam-controller review, student result viewing, rechecking requests, audit history, transcript export and database backup. The application uses Java Swing, SQLite and JDBC and follows the design decisions selected in Assignment 4.

## 2. Main users and permissions

- **Teacher:** views assigned courses; creates, views, updates and deletes eligible marks records; submits results for approval. Teachers cannot change submitted/approved results through normal mark operations.
- **Exam Controller:** reviews pending results; approves or rejects with a reason; manages student directory records and rechecking decisions; views audit logs; creates database backups.
- **Student:** views only their own approved results; submits and tracks rechecking requests; exports their academic transcript.

## 3. Main implemented features

1. Login with role-based dashboards and salted PBKDF2-HMAC-SHA256 password hashes.
2. Student directory create, read, update and delete operations for the exam controller.
3. Marks CRUD with field-range checks, enrollment validation, unique student-course-semester constraint and teacher-course assignment checks.
4. Centralized total, percentage, letter-grade, grade-point and credit-weighted GPA calculations.
5. Draft, Pending, Approved and Rejected result workflow.
6. Rechecking requests with Pending, Under Review, Completed and Rejected states.
7. Persistent audit records for marks and result workflow actions.
8. SQLite persistence, indexes and database backup.
9. Student transcript export as PDF.

## 4. Software design decisions

### Single Responsibility Principle

The system separates marks management (`MarksManagement`), grading (`GradeCalculator`), approval (`ResultApproval`), rechecking (`RecheckingService`), audit history (`AuditLog`), authentication, student directory management, transcript generation and backup into separate classes. A change to the grading scale is isolated in `GradeCalculator`.

### Dependency Inversion Principle

`ResultManagement` receives the `ResultRepository` interface through constructor injection. `SQLiteResultRepository` is the current implementation. The service depends on the abstraction, so a different repository implementation can replace SQLite without rewriting the high-level result-management service.

### Three-layer architecture

- **Presentation layer:** Swing UI in the `ui` package.
- **Business logic layer:** services and authorization rules in `service` and `security`.
- **Data access layer:** JDBC repository and database setup in `repository` and `db`.

## 5. Database design

SQLite tables are initialized automatically: `users`, `students`, `teachers`, `courses`, `enrollments`, `marks`, `audit_logs` and `recheck_requests`. Primary keys, foreign keys, unique constraints and checks are used where appropriate. Prepared statements are used for user-provided values. The database enables foreign-key enforcement on each connection.

## 6. Demonstration grading scale

| Marks | Grade | Points |
|---:|---|---:|
| 85–100 | A | 4.0 |
| 80–84.99 | A- | 3.7 |
| 75–79.99 | B+ | 3.3 |
| 70–74.99 | B | 3.0 |
| 65–69.99 | B- | 2.7 |
| 61–64.99 | C+ | 2.3 |
| 58–60.99 | C | 2.0 |
| 55–57.99 | C- | 1.7 |
| 50–54.99 | D | 1.0 |
| 0–49.99 | F | 0.0 |

GPA is calculated as the sum of (grade points × credit hours) divided by total credit hours. Thresholds are centralized in `GradeCalculator`.

## 7. Input validation and security

The application checks required login fields, credential validity, user roles, student enrollment, teacher course ownership, mark maximums, duplicate mark records, student email format, non-empty rechecking reasons and approval status. Students are restricted to their own approved academic results. Audit history is exposed as read-only in the interface.

## 8. Testing

A dependency-free smoke-test class checks mark totals, grade boundaries, weighted GPA and password verification. All production Java files compile successfully with OpenJDK 21, and the six logic/security smoke checks pass. The full SQLite/JDBC runtime could not be executed in the current build environment because Maven is unavailable and network access to retrieve the SQLite JDBC dependency is blocked. Run the Maven build and perform the database-backed scenarios on the submission computer before recording the demo.

### Required manual demonstration checklist

- [ ] Sign in as teacher, create marks, read the record, update it, and delete a draft record.
- [ ] Submit a marks record for approval.
- [ ] Sign in as exam controller, inspect and approve a pending result.
- [ ] Sign in as the corresponding student and verify only approved personal results appear.
- [ ] Submit a rechecking request as student and update its status as controller.
- [ ] Inspect the audit history and create a database backup.
- [ ] Export a student transcript PDF.
- [ ] Restart the application and verify data persistence.
- [ ] Verify invalid marks, duplicate marks and unauthorized role actions are rejected.

## 9. Running the project

Install JDK 17+ and Maven 3.8+. From the project root run `mvn clean package`, followed by `java -jar target/student-result-portal-1.0.0.jar`. The first Maven build needs internet access to download SQLite JDBC. The database `student-results.db` is created in the working directory.

## 10. Demo credentials

- Teacher: `teacher` / `Teacher@123`
- Exam Controller: `controller` / `Controller@123`
- Student 1001: `student1001` / `Student@123`

Change demo passwords and replace all group, repository and video placeholders before final submission.
