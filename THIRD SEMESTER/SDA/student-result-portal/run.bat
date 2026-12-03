@echo off
mvn clean package
if errorlevel 1 exit /b 1
java -jar target\student-result-portal-1.0.0.jar
