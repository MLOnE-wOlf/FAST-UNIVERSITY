package edu.fast.sda.security;

import edu.fast.sda.model.User;

public final class AccessControl {
    private AccessControl() {}
    public static void requireRole(User user, String... allowed) {
        if (user == null) throw new SecurityException("Please log in first.");
        for (String role : allowed) if (role.equalsIgnoreCase(user.role())) return;
        throw new SecurityException("Your role is not permitted to perform this operation.");
    }
    public static boolean hasRole(User user, String role) { return user != null && role.equalsIgnoreCase(user.role()); }
}
