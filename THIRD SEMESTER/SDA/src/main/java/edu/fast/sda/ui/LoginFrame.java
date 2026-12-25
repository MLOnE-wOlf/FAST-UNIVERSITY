package edu.fast.sda.ui;

import edu.fast.sda.model.User;
import edu.fast.sda.service.AuthenticationService;
import javax.swing.*;
import java.awt.*;

public class LoginFrame extends JFrame {
    private final JTextField username=new JTextField("teacher",18); private final JPasswordField password=new JPasswordField("Teacher@123",18);
    private final AuthenticationService auth=new AuthenticationService();
    public LoginFrame(){setTitle("FAST | Student Result Portal");setDefaultCloseOperation(EXIT_ON_CLOSE);setSize(850,540);setLocationRelativeTo(null);setResizable(false);getContentPane().setBackground(new Color(13,27,42));setLayout(new GridBagLayout());
        JPanel card=new JPanel(new GridBagLayout());card.setBackground(Color.WHITE);card.setBorder(BorderFactory.createEmptyBorder(38,45,38,45));GridBagConstraints g=new GridBagConstraints();g.gridx=0;g.gridy=0;g.gridwidth=2;g.anchor=GridBagConstraints.WEST;g.insets=new Insets(5,0,8,0);
        JLabel brand=new JLabel("FAST  /  ACADEMIC SERVICES");brand.setForeground(new Color(0,125,110));brand.setFont(new Font("SansSerif",Font.BOLD,13));card.add(brand,g);g.gridy++;JLabel title=new JLabel("Student Result Portal");title.setFont(new Font("SansSerif",Font.BOLD,27));title.setForeground(new Color(20,35,50));card.add(title,g);g.gridy++;JLabel sub=new JLabel("Sign in to continue to your academic workspace");sub.setForeground(new Color(100,112,125));card.add(sub,g);
        g.gridwidth=1;g.gridy++;g.insets=new Insets(22,0,5,12);card.add(new JLabel("Username"),g);g.gridx=1;g.insets=new Insets(22,0,5,0);card.add(username,g);g.gridx=0;g.gridy++;g.insets=new Insets(12,0,5,12);card.add(new JLabel("Password"),g);g.gridx=1;g.insets=new Insets(12,0,5,0);card.add(password,g);
        g.gridx=0;g.gridy++;g.gridwidth=2;g.insets=new Insets(24,0,8,0);JButton login=ButtonStyler.style(new JButton("Sign in"));login.setFont(new Font("SansSerif",Font.BOLD,14));login.setPreferredSize(new Dimension(310,42));card.add(login,g);login.addActionListener(e->doLogin());password.addActionListener(e->doLogin());
        g.gridy++;JTextArea hint=new JTextArea("DEMO ACCOUNTS\nTeacher: teacher / Teacher@123\nExam Controller: controller / Controller@123\nStudent: student1001 / Student@123");hint.setEditable(false);hint.setOpaque(false);hint.setForeground(new Color(95,105,115));hint.setFont(new Font("Monospaced",Font.PLAIN,11));card.add(hint,g);add(card);
    }
    private void doLogin(){try{User user=auth.login(username.getText(),new String(password.getPassword()));new DashboardFrame(user).setVisible(true);dispose();}catch(Exception ex){JOptionPane.showMessageDialog(this,ex.getMessage(),"Sign-in failed",JOptionPane.ERROR_MESSAGE);}}
}
