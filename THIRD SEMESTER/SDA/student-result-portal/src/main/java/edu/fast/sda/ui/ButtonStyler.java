package edu.fast.sda.ui;

import javax.swing.*;
import javax.swing.plaf.basic.BasicButtonUI;
import java.awt.*;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;

/**
 * Consistent, readable button styling across Windows, Linux and macOS.
 * BasicButtonUI prevents native look-and-feel delegates from replacing
 * the explicitly selected foreground/background colors.
 */
public final class ButtonStyler {
    public static final Color NORMAL = new Color(0, 105, 92);
    public static final Color HOVER = new Color(0, 131, 116);
    public static final Color PRESSED = new Color(0, 77, 64);
    public static final Color DISABLED = new Color(190, 201, 199);
    public static final Color TEXT = Color.WHITE;

    private ButtonStyler() { }

    public static void configureDefaults() {
        UIManager.put("Button.background", NORMAL);
        UIManager.put("Button.foreground", TEXT);
        UIManager.put("Button.select", PRESSED);
        UIManager.put("Button.disabledText", new Color(75, 85, 83));
        UIManager.put("Button.focus", new Color(128, 203, 196));
    }

    public static JButton style(JButton button) {
        button.setUI(new BasicButtonUI());
        button.setOpaque(true);
        button.setContentAreaFilled(true);
        button.setBorderPainted(false);
        button.setFocusPainted(false);
        button.setForeground(TEXT);
        button.setBackground(NORMAL);
        button.setFont(button.getFont().deriveFont(Font.BOLD));
        button.setCursor(Cursor.getPredefinedCursor(Cursor.HAND_CURSOR));

        button.getModel().addChangeListener(event -> {
            ButtonModel model = button.getModel();
            if (!button.isEnabled()) {
                button.setBackground(DISABLED);
                button.setForeground(new Color(65, 75, 73));
            } else {
                button.setForeground(TEXT);
                if (model.isPressed()) {
                    button.setBackground(PRESSED);
                } else if (model.isRollover()) {
                    button.setBackground(HOVER);
                } else {
                    button.setBackground(NORMAL);
                }
            }
        });

        // Keep the explicit colors after the pointer leaves the button.
        button.addMouseListener(new MouseAdapter() {
            @Override public void mouseExited(MouseEvent e) {
                if (button.isEnabled() && !button.getModel().isPressed()) {
                    button.setBackground(NORMAL);
                    button.setForeground(TEXT);
                }
            }
        });
        return button;
    }
}
