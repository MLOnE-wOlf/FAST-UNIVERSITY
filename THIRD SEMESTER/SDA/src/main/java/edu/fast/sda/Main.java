package edu.fast.sda;
import edu.fast.sda.db.Database;
import edu.fast.sda.ui.LoginFrame;
import edu.fast.sda.ui.ButtonStyler;
import javax.swing.*;

public class Main {
    public static void main(String[] args){try{Database.initialize();UIManager.setLookAndFeel(UIManager.getSystemLookAndFeelClassName());ButtonStyler.configureDefaults();SwingUtilities.invokeLater(()->new LoginFrame().setVisible(true));}catch(Exception e){e.printStackTrace();JOptionPane.showMessageDialog(null,"Application could not start: "+e.getMessage(),"Startup error",JOptionPane.ERROR_MESSAGE);}}
}
