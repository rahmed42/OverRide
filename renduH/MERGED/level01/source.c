#include <stdio.h>
#include <string.h>
#include <stdlib.h> // For exit, though not explicitly used by user code in main path
#include <stdbool.h> // For _BOOL4 if it was bool

// Global variable to store username input
// Its actual size might be 100 or 256 depending on fgets,
// but Hex-Rays might show a fixed size if it's defined elsewhere.
// Let's assume 256 based on fgets usage in main for a_user_name.
char a_user_name[256];

// Function to verify the username
// Returns 0 if username is "dat_wil", non-zero otherwise
int verify_user_name(void) {
    // Hex-Rays showed: puts("verifying username....\n");
    // For clarity, let's assume it was meant to be part of the function's action.
    printf("verifying username....\n"); // Changed to printf for consistency if it takes arguments
    return memcmp(a_user_name, "dat_wil", 7); // "dat_wil" is 7 chars + null
}

// Function to verify the password
// Returns 0 if password is "admin", non-zero otherwise
int verify_user_pass(const char *password_input) {
    // The original Hex-Rays was (const void *a1) and memcmp(a1, "admin", 5u)
    return memcmp(password_input, "admin", 5); // "admin" is 5 chars + null
}

int main(int argc, const char **argv, const char **envp) {
    char password_buffer[64]; // Buffer for password input
    bool login_success_flag; // Corresponds to _BOOL4 v5 in Hex-Rays

    // Initialize password_buffer to prevent garbage data issues
    memset(password_buffer, 0, sizeof(password_buffer));
    login_success_flag = false; // Initialize flag

    puts("********* ADMIN LOGIN PROMPT *********");

    printf("Enter Username: ");
    // fgets reads into the global a_user_name. Max 255 chars + null.
    if (fgets(a_user_name, sizeof(a_user_name), stdin) == NULL) {
        // Handle fgets error
        return 1;
    }
    // Remove newline character if present
    a_user_name[strcspn(a_user_name, "\n")] = 0;

    // Call verify_user_name. It returns 0 on success (names match).
    // So, if it's NOT 0, then the username is incorrect.
    if (verify_user_name() != 0) {
        puts("nope, incorrect username...\n");
    } else {
        // Username was correct, now ask for password
        puts("Enter Password: ");
        // Vulnerability: fgets reads up to 99 characters (+null) into a 64-byte buffer
        if (fgets(password_buffer, 100, stdin) == NULL) {
            // Handle fgets error
            return 1;
        }
        // Note: No newline removal for password_buffer shown in Hex-Rays,
        // but it's good practice if memcmp expects no newline.
        // However, the exploit overflows it anyway.

        // Call verify_user_pass. It returns 0 on success (passwords match).
        // The result of this verification is stored in login_success_flag (or similar logic),
        // but the program ALWAYS prints "nope, incorrect password..." regardless.
        // login_success_flag = (verify_user_pass(password_buffer) == 0); // Original intent perhaps

        // The program unconditionally prints "nope" after password input,
        // indicating the normal path of authentication is broken or a decoy.
        // The exploit relies on the buffer overflow before this point.
        puts("nope, incorrect password...\n");

        // If the exploit takes control, this part of main might not be reached.
        // If login_success_flag was used:
        // if (login_success_flag) {
        //     puts("Authenticated!"); // This path is never reached in the provided logic
        // }
    }

    return 1; // Program exits with 1 if not exploited to get a shell earlier
}