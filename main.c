#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <math.h>

#define STUD_FILE "students.txt"
#define LOGIN_FILE "credentials.txt"
#define TEMP_FILE "students.tmp"
#define BACKUP_FILE "students.bak"

static char role[20];

typedef struct {
    int roll;
    char name[50];
    float mark;
} Student;

/* Keep input line-oriented so invalid input never leaves stale tokens in stdin. */
static int readLine(char *buffer, size_t size) {
    if (!fgets(buffer, (int)size, stdin)) return 0;
    size_t len = strlen(buffer);
    if (len && buffer[len - 1] == '\n') {
        buffer[--len] = '\0';
        if (len && buffer[len - 1] == '\r') buffer[len - 1] = '\0';
        return 1;
    }
    if (feof(stdin)) return 1;
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
    return -1;
}

static int readInt(const char *prompt, int *value) {
    char line[100], *end;
    printf("%s", prompt);
    int status = readLine(line, sizeof line);
    if (status == 0) return 0;
    errno = 0;
    long n = status > 0 ? strtol(line, &end, 10) : 0;
    if (status < 0 || errno || end == line || *end || n < INT_MIN || n > INT_MAX) {
        puts("Invalid integer.");
        return -1;
    }
    *value = (int)n;
    return 1;
}

static int readWord(const char *prompt, char *word, size_t size) {
    printf("%s", prompt);
    int status = readLine(word, size);
    if (!status) return 0;
    if (status < 0 || !word[0] || strpbrk(word, " \t\r\n")) {
        puts("Enter one non-empty word within the character limit.");
        return -1;
    }
    return 1;
}

static int readMark(float *mark) {
    char line[100], *end;
    printf("Enter marks: ");
    int status = readLine(line, sizeof line);
    if (!status) return 0;
    errno = 0;
    float n = status > 0 ? strtof(line, &end) : 0;
    if (status < 0 || errno || end == line || *end || !isfinite(n) || n < 0 || n > 100) {
        puts("Enter a finite mark from 0 to 100.");
        return -1;
    }
    *mark = n;
    return 1;
}

/* The plaintext login file is for fictional local classroom data only. */
static int login(void) {
    char user[50], pass[50], fileUser[50], filePass[50], fileRole[20], line[256], extra;
    if (readWord("Enter username: ", user, sizeof user) != 1 ||
        readWord("Enter password: ", pass, sizeof pass) != 1) return 0;
    FILE *fp = fopen(LOGIN_FILE, "r");
    if (!fp) { puts("Login file not found!"); return 0; }
    while (fgets(line, sizeof line, fp)) {
        if (sscanf(line, "%49s %49s %19s %c", fileUser, filePass, fileRole, &extra) != 3)
            continue;
        if (!strcmp(user, fileUser) && !strcmp(pass, filePass) &&
            (!strcmp(fileRole, "admin") || !strcmp(fileRole, "staff") || !strcmp(fileRole, "guest"))) {
            strcpy(role, fileRole);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

static int readStudent(FILE *fp, Student *s) {
    char line[256], extra;
    if (!fgets(line, sizeof line, fp)) return ferror(fp) ? -1 : 0;
    if (sscanf(line, "%d %49s %f %c", &s->roll, s->name, &s->mark, &extra) != 3 ||
        !isfinite(s->mark) || s->roll <= 0 || s->mark < 0 || s->mark > 100)
        return -1;
    return 1;
}

static int writeStudent(FILE *fp, const Student *s) {
    return fprintf(fp, "%d %s %.2f\n", s->roll, s->name, s->mark) >= 0;
}

static int findRoll(int roll, Student *s) {
    FILE *fp = fopen(STUD_FILE, "r");
    if (!fp) {
        if (errno == ENOENT) return 0;
        perror(STUD_FILE);
        return -1;
    }
    int status;
    while ((status = readStudent(fp, s)) == 1) {
        if (s->roll == roll) { fclose(fp); return 1; }
    }
    fclose(fp);
    if (status < 0) puts("Could not read student records.");
    return status;
}

static void addStudent(void) {
    Student s, old;
    if (readInt("Enter roll: ", &s.roll) != 1 || s.roll <= 0) {
        puts("Roll number must be positive."); return;
    }
    int found = findRoll(s.roll, &old);
    if (found != 0) {
        if (found > 0) puts("Roll already exists.");
        return;
    }
    if (readWord("Enter name: ", s.name, sizeof s.name) != 1 || readMark(&s.mark) != 1) return;
    FILE *fp = fopen(STUD_FILE, "a");
    if (!fp) { perror(STUD_FILE); return; }
    int ok = writeStudent(fp, &s);
    if (fclose(fp) != 0) ok = 0;
    puts(ok ? "Student added." : "Write failed.");
}

static void showStudents(void) {
    Student s;
    FILE *fp = fopen(STUD_FILE, "r");
    if (!fp) { puts("No student file found."); return; }
    puts("\nROLL  NAME        MARKS");
    int status;
    while ((status = readStudent(fp, &s)) == 1) printf("%d   %-10s   %.2f\n", s.roll, s.name, s.mark);
    if (status < 0) puts("Could not read student records.");
    fclose(fp);
}

static void searchStudent(void) {
    int roll;
    Student s;
    if (readInt("Enter roll to search: ", &roll) != 1) return;
    int found = findRoll(roll, &s);
    if (found == 1) printf("Found: %d %s %.2f\n", s.roll, s.name, s.mark);
    else if (!found) puts("Student not found.");
}

/* Replace only after a complete, successful write. Restore the original on
   failure on platforms that cannot overwrite via rename (e.g. Windows). */
static int replaceFile(void) {
    if (rename(TEMP_FILE, STUD_FILE) == 0) return 1;
    FILE *backup = fopen(BACKUP_FILE, "r");
    if (backup) { fclose(backup); puts("Existing backup found; no changes made."); return 0; }
    if (rename(STUD_FILE, BACKUP_FILE) != 0) return 0;
    if (rename(TEMP_FILE, STUD_FILE) != 0) {
        if (rename(BACKUP_FILE, STUD_FILE) != 0)
            puts("Restoration failed; original records remain in students.bak.");
        return 0;
    }
    if (remove(BACKUP_FILE) != 0) puts("Changes saved; backup retained.");
    return 1;
}

static void modifyStudent(int deleting) {
    int roll;
    Student s, existing, replacement;
    if (readInt(deleting ? "Enter roll to delete: " : "Enter roll to update: ", &roll) != 1) return;
    int found = findRoll(roll, &existing);
    if (found <= 0) { if (!found) puts("Roll not found."); return; }
    replacement = existing;
    if (!deleting && (readWord("Enter new name: ", replacement.name, sizeof replacement.name) != 1 ||
                      readMark(&replacement.mark) != 1)) return;
    FILE *fp = fopen(STUD_FILE, "r");
    if (!fp) { perror(STUD_FILE); return; }
    FILE *tmp = fopen(TEMP_FILE, "w");
    if (!tmp) { perror(TEMP_FILE); fclose(fp); return; }
    int ok = 1, status;
    while ((status = readStudent(fp, &s)) == 1) {
        if (s.roll == roll) {
            if (deleting) continue;
            s = replacement;
        }
        if (!writeStudent(tmp, &s)) { ok = 0; break; }
    }
    if (status < 0) ok = 0;
    fclose(fp);
    if (fclose(tmp) != 0) ok = 0;
    if (!ok || !replaceFile()) {
        remove(TEMP_FILE);
        puts("Update failed; check the original file or backup.");
        return;
    }
    puts(deleting ? "Student deleted." : "Student updated.");
}

static void menu(void) {
    int admin = strcmp(role, "admin") == 0, staff = strcmp(role, "staff") == 0;
    for (;;) {
        int choice, status;
        printf("\n%s MENU\n", admin ? "ADMIN" : staff ? "STAFF" : "GUEST");
        if (admin || staff) puts("1.Add\n2.Show\n3.Search\n4.Update");
        else puts("1.Show\n2.Search");
        if (admin) puts("5.Delete");
        puts("0.Logout");
        status = readInt("Choice: ", &choice);
        if (!status || (status > 0 && choice == 0)) return;
        if (status < 0) continue;
        if (!admin && !staff) {
            if (choice == 1) showStudents();
            else if (choice == 2) searchStudent();
            else puts("Invalid choice.");
        } else if (choice == 1) addStudent();
        else if (choice == 2) showStudents();
        else if (choice == 3) searchStudent();
        else if (choice == 4) modifyStudent(0);
        else if (choice == 5 && admin) modifyStudent(1);
        else puts("Invalid choice.");
    }
}

int main(void) {
    puts("Student Management System");
    if (!login()) { puts("Wrong login."); return 1; }
    printf("Logged in as: %s\n", role);
    menu();
    return 0;
}
