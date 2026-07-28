/*
 * Task 3: File System Operations and Security
 * Compile: gcc -Wall task3.c -o task3
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define READ_BIT  04
#define WRITE_BIT 02
#define EXEC_BIT  01

typedef struct {
    char username[32];
    char password[32];
    char group[32];
} User;

typedef struct {
    char filename[64];
    char owner[32];
    char group[32];
    int permissions; // Octal permissions (e.g., 0755)
} FileMetadata;

// Audit Logging
void log_audit(const char* username, const char* action, const char* filename, bool success) {
    FILE* log_file = fopen("audit.log", "a");
    if (!log_file) return;

    time_t now = time(NULL);
    char timestamp[26];
    ctime_r(&now, timestamp);
    timestamp[strlen(timestamp) - 1] = '\0'; // Strip newline

    fprintf(log_file, "[%s] USER: %s | ACTION: %s | FILE: %s | STATUS: %s\n",
            timestamp, username, action, filename, success ? "SUCCESS" : "DENIED");
    fclose(log_file);
}

// Permission Verification System
bool check_permission(const User* user, const FileMetadata* file, int required_bit) {
    int perm = 0;
    if (strcmp(user->username, file->owner) == 0) {
        perm = (file->permissions >> 6) & 7; // Owner bits
    } else if (strcmp(user->group, file->group) == 0) {
        perm = (file->permissions >> 3) & 7; // Group bits
    } else {
        perm = file->permissions & 7;        // Others bits
    }
    return (perm & required_bit) != 0;
}

// Encryption / Decryption Helper (XOR Cipher)
void encrypt_decrypt_file(const char* filepath, char key) {
    FILE* f = fopen(filepath, "rb+");
    if (!f) return;

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char* buffer = malloc(size);
    if (!buffer) {
        fclose(f);
        return;
    }

    fread(buffer, 1, size, f);
    for (long i = 0; i < size; i++) {
        buffer[i] ^= key;
    }

    fseek(f, 0, SEEK_SET);
    fwrite(buffer, 1, size, f);
    free(buffer);
    fclose(f);
}

int main() {
    printf("=== Task 3: Secure File System Manager ===\n");

    // Sample Active User
    User current_user = { .username = "alice", .password = "secret123", .group = "devs" };
    
    // Sample Controlled File Metadata
    FileMetadata sample_file = {
        .filename = "sensitive_data.txt",
        .owner = "alice",
        .group = "devs",
        .permissions = 0640 // Owner: rw-, Group: r--, Others: ---
    };
    // 1. Create File & Write Data
    if (check_permission(&current_user, &sample_file, WRITE_BIT)) {
        FILE* fp = fopen(sample_file.filename, "w");
        if (fp) {
            fputs("Confidential Project Plans - 2026", fp);
            fclose(fp);
            printf("[OK] File '%s' created and written successfully.\n", sample_file.filename);
            log_audit(current_user.username, "CREATE_WRITE", sample_file.filename, true);
        }
    } else {
        printf("[DENIED] Write permission denied.\n");
        log_audit(current_user.username, "CREATE_WRITE", sample_file.filename, false);
    }
    // 2. Encrypt File
    char cipher_key = 'K';
    encrypt_decrypt_file(sample_file.filename, cipher_key);
    printf("[OK] File '%s' encrypted with key '%c'.\n", sample_file.filename, cipher_key);
    log_audit(current_user.username, "ENCRYPT", sample_file.filename, true);
    // 3. Decrypt File
    encrypt_decrypt_file(sample_file.filename, cipher_key);
    printf("[OK] File '%s' decrypted.\n", sample_file.filename);
    log_audit(current_user.username, "DECRYPT", sample_file.filename, true);

    // 4. Test Access Control with Unauthorized User
    User unauthorized_user = { .username = "bob", .password = "pass", .group = "guests" };
    printf("\nTesting Access as Unauthorized User '%s'...\n", unauthorized_user.username);
    
    if (check_permission(&unauthorized_user, &sample_file, READ_BIT)) {
        printf("[OK] Read granted.\n");
        log_audit(unauthorized_user.username, "READ", sample_file.filename, true);
    } else {
        printf("[DENIED] Access Denied: User '%s' lacks permissions for '%s'.\n",
               unauthorized_user.username, sample_file.filename);
        log_audit(unauthorized_user.username, "READ", sample_file.filename, false);
    }

    printf("\nAudit events logged to 'audit.log'.\n");
    return 0;
}
