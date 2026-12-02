# Student Result and Grade Management Portal

**Course:** Software Design and Analysis (SDA)  
**Scenario:** 5 – Student Result and Grade Management Portal  
**Technology:** Java 17+, Swing, SQLite, JDBC, Maven

A local desktop application built to implement the Assignment 5 requirements and the SRP/DIP and three-layer architecture decisions from Assignment 4.

## Features

- Three role-based accounts: Teacher, Exam Controller, Student.
- Passwords stored as salted PBKDF2-HMAC-SHA256 hashes (not plain text).
- Marks CRUD with validation (assignment 0–10, quiz 0–10, midterm 0–20, final 0–60), enrollment checks, duplicate prevention, and teacher/course ownership checks.
- Automatic total, percentage helper, letter-grade and grade-point calculation; weighted semester and cumulative GPA methods.
- Draft → Pending → Approved/Rejected result workflow. Students see approved results only.
- Student directory CRUD for the exam controller; course/student directory views.
- Student-only rechecking submission and controller-side status/decision updates.
- Persistent audit history for marks creation, update, deletion, submission, approval and rejection.
- Database backup and student PDF transcript export.
- SQLite schema and demo data are created automatically on first launch.

## Demo accounts

| Role | Username | Password |
|---|---|---|
| Teacher | `teacher` | `Teacher@123` |
| Exam Controller | `controller` | `Controller@123` |
| Student (ID 1001) | `student1001` | `Student@123` |
| Student (ID 1002) | `student1002` | `Student@123` |
| Student (ID 1003) | `student1003` | `Student@123` |

Demo courses: CS201 Data Structures (teacher 501), CS203 Software Design and Analysis (teacher 502), CS205 Computer Organization (teacher 501). The teacher demo account is assigned to teacher 501. Demo students are enrolled in all three courses for `Fall-2026`.

## Requirements

- JDK 17 or newer
- Apache Maven 3.8+
- Internet access on the first Maven build so Maven can download SQLite JDBC and build plugins

## Run on Windows

1. Install JDK 17+ and Maven.
2. Open Command Prompt in the project folder.
3. Run:

```bat
mvn clean package
java -jar target/student-result-portal-1.0.0.jar
```

Or double-click `run.bat` after installing Maven/JDK.

## Run on Linux/macOS

```bash
chmod +x run.sh
./run.sh
```

The database file `student-results.db` is created in the working directory. Keep this file to retain data. Use the Exam Controller dashboard's **Create database backup** control to save a backup copy.

## Project structure

```text
src/main/java/edu/fast/sda/
  Main.java
  db/          Database.java
  model/       User.java, MarkRecord.java
  repository/  ResultRepository.java, SQLiteResultRepository.java
  security/    PasswordHasher.java, AccessControl.java
  service/     AuthenticationService.java
               MarksManagement.java
               GradeCalculator.java
               ResultApproval.java
               ResultManagement.java
               RecheckingService.java
               StudentManagement.java
               AuditLog.java
               BackupService.java
               TranscriptService.java
  ui/          LoginFrame.java, DashboardFrame.java
src/test/java/edu/fast/sda/LogicSmokeTest.java
```

## How Assignment 4 design decisions appear in code

### Single Responsibility Principle (SRP)

- `MarksManagement` validates and coordinates marks CRUD.
- `GradeCalculator` owns grading thresholds, percentage and GPA calculations.
- `ResultApproval` owns the submission/review workflow.
- `RecheckingService` owns rechecking requests.
- `AuditLog` writes and reads the audit history.
- `StudentManagement`, `AuthenticationService`, `BackupService` and `TranscriptService` each own a separate use case.

### Dependency Inversion Principle (DIP)

`ResultManagement` receives a `ResultRepository` through its constructor. The concrete `SQLiteResultRepository` implements that interface. Business logic therefore uses the abstraction and does not instantiate or directly depend on the SQLite implementation.

### Three-layer architecture

- **Presentation:** `ui` package (Swing frames, forms, tables, dialogs and navigation).
- **Business logic:** `service` and `security` packages (validation, grading, authorization, approvals and rechecking).
- **Data access:** `repository` and `db` packages (JDBC statements, SQLite schema and persistence).

## Grading scale used for demonstration

| Total marks | Letter | Grade points |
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

The scale is centralized in `GradeCalculator` and can be changed there. GPA is credit-hour weighted.

## Testing performed in this environment

- All Java production source files compiled successfully with OpenJDK 21 using `javac`.
- The dependency-free logic smoke test passed six checks: total marks, A grade, F grade, weighted GPA, correct password verification and rejection of an incorrect password.
- A full JDBC/SQLite runtime test was **not executable in the build environment** because Maven is not installed and outbound network access is unavailable to download the SQLite JDBC driver. Run `mvn clean package` on a machine with Maven and internet access to complete the database-backed runtime check.

## Important notes before submission

- Change the demonstration passwords and add the actual group members' names/IDs in the report before submitting.
- The provided sample dataset is for demonstration; replace it with your group's approved test data.
- Record your own screen demonstration (maximum 3 minutes), push the project to your group's GitHub repository, and add the accessible GitHub and video URLs to the report. Those external accounts/links cannot be created on your behalf here.
- Understand the code and workflow for the viva, as required by the assignment handout.


## Button visibility update
All application action buttons now use a consistent dark-teal background with white bold text, plus hover/pressed/disabled states. The styling is explicitly applied with Swing BasicButtonUI to keep button text readable across Windows and Linux look-and-feel themes. No application workflows, database schema, business rules, or layout were intentionally changed.
