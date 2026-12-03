#!/bin/bash

# Move to the directory containing this script
cd "$(dirname "$0")"

echo "Starting Student Result and Grade Management Portal..."

# Compile the project
mvn clean compile

# Stop if compilation fails
if [ $? -ne 0 ]; then
    echo "Build failed! Please check the errors."
    exit 1
fi

# Launch the application
mvn org.codehaus.mojo:exec-maven-plugin:3.5.0:java -Dexec.mainClass=edu.fast.sda.Main
