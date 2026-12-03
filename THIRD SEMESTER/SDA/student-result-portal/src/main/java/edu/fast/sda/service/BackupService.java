package edu.fast.sda.service;
import edu.fast.sda.db.Database;
import java.nio.file.*;
import java.sql.*;

public class BackupService {
    public Path backup(Path destination)throws Exception{Path source=Database.databasePath();if(!Files.exists(source))throw new IllegalStateException("Database does not exist yet.");Path target=destination.toAbsolutePath();Files.copy(source,target,StandardCopyOption.REPLACE_EXISTING);return target;}
}
