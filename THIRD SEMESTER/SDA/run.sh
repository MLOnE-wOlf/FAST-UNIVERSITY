#!/usr/bin/env sh
set -eu
mvn clean package
exec java -jar target/student-result-portal-1.0.0.jar
