#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUBJECTS 5
#define NAME_LEN 50
#define THRESHOLD 75.0
#define DATA_FILE "attendance.txt"

typedef struct Student {
    int roll;
    char name[NAME_LEN];
    int held[SUBJECTS];
    int attended[SUBJECTS];
    struct Student *next;
} Student;

typedef int (*Cmp)(const Student *, const Student *);

static const char *subjectNames[SUBJECTS] = {
    "Mathematics", "Physics", "Programming", "Electronics", "English"
};

static Student *listHead = NULL;

static int saveData(void);

static void readLine(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    if (!fgets(buf, (int)size, stdin)) {
        saveData();
        printf("\nInput closed. Data saved. Exiting.\n");
        exit(0);
    }
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[n - 1] = '\0';
    }
}

static int readInt(const char *prompt, int min, int max)
{
    char buf[64];
    char *end;
    long v;
    for (;;) {
        readLine(prompt, buf, sizeof buf);
        v = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && v >= min && v <= max) {
            return (int)v;
        }
        printf("Please enter a number between %d and %d.\n", min, max);
    }
}

static char readChoiceChar(const char *prompt, const char *allowed)
{
    char buf[16];
    for (;;) {
        readLine(prompt, buf, sizeof buf);
        if (buf[0] != '\0' && buf[1] == '\0') {
            char c = (char)tolower((unsigned char)buf[0]);
            if (strchr(allowed, c)) {
                return c;
            }
        }
        printf("Valid options: %s\n", allowed);
    }
}

static int totalHeld(const Student *s)
{
    int t = 0;
    for (int i = 0; i < SUBJECTS; i++) {
        t += s->held[i];
    }
    return t;
}

static int totalAttended(const Student *s)
{
    int t = 0;
    for (int i = 0; i < SUBJECTS; i++) {
        t += s->attended[i];
    }
    return t;
}

static double subjectPercent(const Student *s, int i)
{
    if (s->held[i] == 0) {
        return 0.0;
    }
    return 100.0 * s->attended[i] / s->held[i];
}

static double overallPercent(const Student *s)
{
    int h = totalHeld(s);
    if (h == 0) {
        return 0.0;
    }
    return 100.0 * totalAttended(s) / h;
}

static const char *statusText(const Student *s)
{
    if (totalHeld(s) == 0) {
        return "No Data";
    }
    return overallPercent(s) < THRESHOLD ? "Shortage" : "OK";
}

static Student *findStudent(int roll)
{
    Student *cur = listHead;
    while (cur && cur->roll != roll) {
        cur = cur->next;
    }
    return cur;
}

static void appendNode(Student *node)
{
    node->next = NULL;
    if (!listHead) {
        listHead = node;
        return;
    }
    Student *cur = listHead;
    while (cur->next) {
        cur = cur->next;
    }
    cur->next = node;
}

static int countStudents(void)
{
    int n = 0;
    for (Student *cur = listHead; cur; cur = cur->next) {
        n++;
    }
    return n;
}

static void freeAll(void)
{
    Student *cur = listHead;
    while (cur) {
        Student *next = cur->next;
        free(cur);
        cur = next;
    }
    listHead = NULL;
}

static void printHeader(void)
{
    printf("\n%-6s %-20s", "Roll", "Name");
    for (int i = 0; i < SUBJECTS; i++) {
        printf(" %6.5s", subjectNames[i]);
    }
    printf(" %8s %-9s\n", "Overall", "Status");
    for (int i = 0; i < 6 + 1 + 20 + SUBJECTS * 7 + 9 + 10; i++) {
        putchar('-');
    }
    putchar('\n');
}

static void printRow(const Student *s)
{
    printf("%-6d %-20.20s", s->roll, s->name);
    for (int i = 0; i < SUBJECTS; i++) {
        if (s->held[i] == 0) {
            printf(" %6s", "-");
        } else {
            printf(" %5.1f%%", subjectPercent(s, i));
        }
    }
    printf(" %7.1f%% %-9s\n", overallPercent(s), statusText(s));
}

static int cmpRoll(const Student *a, const Student *b)
{
    return (a->roll > b->roll) - (a->roll < b->roll);
}

static int cmpName(const Student *a, const Student *b)
{
    const char *x = a->name;
    const char *y = b->name;
    while (*x && *y) {
        int cx = tolower((unsigned char)*x);
        int cy = tolower((unsigned char)*y);
        if (cx != cy) {
            return cx - cy;
        }
        x++;
        y++;
    }
    int r = tolower((unsigned char)*x) - tolower((unsigned char)*y);
    return r != 0 ? r : cmpRoll(a, b);
}

static int cmpPercentDesc(const Student *a, const Student *b)
{
    double pa = overallPercent(a);
    double pb = overallPercent(b);
    if (pa > pb) {
        return -1;
    }
    if (pa < pb) {
        return 1;
    }
    return cmpRoll(a, b);
}

static int cmpPercentAsc(const Student *a, const Student *b)
{
    double pa = overallPercent(a);
    double pb = overallPercent(b);
    if (pa < pb) {
        return -1;
    }
    if (pa > pb) {
        return 1;
    }
    return cmpRoll(a, b);
}

static void bubbleSort(Student **a, int n, Cmp cmp)
{
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (cmp(a[j], a[j + 1]) > 0) {
                Student *t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

static void insertionSort(Student **a, int n, Cmp cmp)
{
    for (int i = 1; i < n; i++) {
        Student *key = a[i];
        int j = i - 1;
        while (j >= 0 && cmp(a[j], key) > 0) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

static void selectionSort(Student **a, int n, Cmp cmp)
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (cmp(a[j], a[min]) < 0) {
                min = j;
            }
        }
        if (min != i) {
            Student *t = a[i];
            a[i] = a[min];
            a[min] = t;
        }
    }
}

static Student **buildArray(int *count)
{
    int n = countStudents();
    *count = n;
    if (n == 0) {
        return NULL;
    }
    Student **arr = malloc((size_t)n * sizeof *arr);
    if (!arr) {
        *count = 0;
        return NULL;
    }
    int i = 0;
    for (Student *cur = listHead; cur; cur = cur->next) {
        arr[i++] = cur;
    }
    return arr;
}

static void addStudent(void)
{
    int roll = readInt("Roll number (1-999999): ", 1, 999999);
    if (findStudent(roll)) {
        printf("A student with roll %d already exists.\n", roll);
        return;
    }
    char name[NAME_LEN];
    for (;;) {
        readLine("Student name: ", name, sizeof name);
        if (name[0] != '\0') {
            break;
        }
        printf("Name cannot be empty.\n");
    }
    for (char *p = name; *p; p++) {
        if (*p == ',') {
            *p = ' ';
        }
    }
    Student *s = calloc(1, sizeof *s);
    if (!s) {
        printf("Out of memory.\n");
        return;
    }
    s->roll = roll;
    strcpy(s->name, name);
    appendNode(s);
    printf("Student added.\n");
}

static void removeStudent(void)
{
    int roll = readInt("Roll number to remove: ", 1, 999999);
    Student *prev = NULL;
    Student *cur = listHead;
    while (cur && cur->roll != roll) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) {
        printf("Student not found.\n");
        return;
    }
    if (prev) {
        prev->next = cur->next;
    } else {
        listHead = cur->next;
    }
    free(cur);
    printf("Student removed.\n");
}

static void showReport(void)
{
    int roll = readInt("Roll number: ", 1, 999999);
    Student *s = findStudent(roll);
    if (!s) {
        printf("Student not found.\n");
        return;
    }
    printf("\nRoll: %d\nName: %s\n\n", s->roll, s->name);
    printf("%-14s %7s %9s %9s\n", "Subject", "Held", "Attended", "Percent");
    printf("----------------------------------------\n");
    for (int i = 0; i < SUBJECTS; i++) {
        printf("%-14s %7d %9d %8.1f%%\n", subjectNames[i], s->held[i],
               s->attended[i], subjectPercent(s, i));
    }
    printf("----------------------------------------\n");
    int h = totalHeld(s);
    int a = totalAttended(s);
    printf("%-14s %7d %9d %8.1f%%\n", "Overall", h, a, overallPercent(s));
    printf("Status: %s\n", statusText(s));
    if (h > 0) {
        if (overallPercent(s) < THRESHOLD) {
            int need = 3 * h - 4 * a;
            printf("Must attend the next %d class(es) in a row to reach %.0f%%.\n",
                   need, THRESHOLD);
        } else {
            int canMiss = (4 * a - 3 * h) / 3;
            printf("Can miss up to %d more class(es) and stay at or above %.0f%%.\n",
                   canMiss, THRESHOLD);
        }
    }
}

static void markAttendance(void)
{
    if (!listHead) {
        printf("No students available.\n");
        return;
    }
    printf("\nSubjects:\n");
    for (int i = 0; i < SUBJECTS; i++) {
        printf("  %d. %s\n", i + 1, subjectNames[i]);
    }
    int sub = readInt("Select subject: ", 1, SUBJECTS) - 1;
    printf("Enter p = present, a = absent, q = stop marking.\n");
    int marked = 0;
    for (Student *cur = listHead; cur; cur = cur->next) {
        char prompt[96];
        snprintf(prompt, sizeof prompt, "%d  %-20.20s : ", cur->roll, cur->name);
        char c = readChoiceChar(prompt, "paq");
        if (c == 'q') {
            break;
        }
        cur->held[sub]++;
        if (c == 'p') {
            cur->attended[sub]++;
        }
        marked++;
    }
    printf("Attendance recorded for %d student(s) in %s.\n", marked,
           subjectNames[sub]);
}

static void displayAll(void)
{
    if (!listHead) {
        printf("No student records.\n");
        return;
    }
    printHeader();
    for (Student *cur = listHead; cur; cur = cur->next) {
        printRow(cur);
    }
    printf("\nTotal students: %d\n", countStudents());
}

static void sortAndDisplay(void)
{
    int n;
    Student **arr = buildArray(&n);
    if (!arr) {
        printf("No student records.\n");
        return;
    }
    printf("\nSort by:\n  1. Roll number\n  2. Name\n  3. Overall percentage (high to low)\n");
    int key = readInt("Choose key: ", 1, 3);
    printf("\nAlgorithm:\n  1. Bubble sort\n  2. Insertion sort\n  3. Selection sort\n");
    int algo = readInt("Choose algorithm: ", 1, 3);

    Cmp cmp = cmpRoll;
    if (key == 2) {
        cmp = cmpName;
    } else if (key == 3) {
        cmp = cmpPercentDesc;
    }

    if (algo == 1) {
        bubbleSort(arr, n, cmp);
    } else if (algo == 2) {
        insertionSort(arr, n, cmp);
    } else {
        selectionSort(arr, n, cmp);
    }

    printHeader();
    for (int i = 0; i < n; i++) {
        printRow(arr[i]);
    }
    free(arr);
}

static void showDefaulters(void)
{
    int n;
    Student **arr = buildArray(&n);
    if (!arr) {
        printf("No student records.\n");
        return;
    }
    insertionSort(arr, n, cmpPercentAsc);
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (totalHeld(arr[i]) > 0 && overallPercent(arr[i]) < THRESHOLD) {
            if (!found) {
                printf("\nStudents below %.0f%% attendance (lowest first):\n", THRESHOLD);
                printHeader();
            }
            printRow(arr[i]);
            found++;
        }
    }
    if (!found) {
        printf("No students are below %.0f%% attendance.\n", THRESHOLD);
    } else {
        printf("\nTotal defaulters: %d\n", found);
    }
    free(arr);
}

static int saveData(void)
{
    FILE *f = fopen(DATA_FILE, "w");
    if (!f) {
        return 0;
    }
    for (Student *cur = listHead; cur; cur = cur->next) {
        fprintf(f, "%d,%s", cur->roll, cur->name);
        for (int i = 0; i < SUBJECTS; i++) {
            fprintf(f, ",%d,%d", cur->held[i], cur->attended[i]);
        }
        fputc('\n', f);
    }
    fclose(f);
    return 1;
}

static int loadData(void)
{
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) {
        return 0;
    }
    char line[512];
    int count = 0;
    while (fgets(line, sizeof line, f)) {
        Student *s = calloc(1, sizeof *s);
        if (!s) {
            break;
        }
        int pos = 0;
        if (sscanf(line, "%d,%49[^,],%n", &s->roll, s->name, &pos) != 2) {
            free(s);
            continue;
        }
        int ok = 1;
        for (int i = 0; i < SUBJECTS; i++) {
            int used = 0;
            if (sscanf(line + pos, "%d,%d%n", &s->held[i], &s->attended[i], &used) != 2
                || s->held[i] < 0 || s->attended[i] < 0 || s->attended[i] > s->held[i]) {
                ok = 0;
                break;
            }
            pos += used;
            if (line[pos] == ',') {
                pos++;
            }
        }
        if (!ok || findStudent(s->roll)) {
            free(s);
            continue;
        }
        appendNode(s);
        count++;
    }
    fclose(f);
    return count;
}

static void printMenu(void)
{
    printf("\n=========================================\n");
    printf("   COLLEGE ATTENDANCE MANAGEMENT SYSTEM\n");
    printf("=========================================\n");
    printf(" 1. Add student\n");
    printf(" 2. Remove student\n");
    printf(" 3. View student report\n");
    printf(" 4. Mark attendance for a subject\n");
    printf(" 5. Display all students\n");
    printf(" 6. Sort and display\n");
    printf(" 7. Defaulters list\n");
    printf(" 8. Save data\n");
    printf(" 0. Save and exit\n");
}

int main(void)
{
    int loaded = loadData();
    if (loaded > 0) {
        printf("Loaded %d student record(s) from %s.\n", loaded, DATA_FILE);
    }

    int choice;
    do {
        printMenu();
        choice = readInt("Enter choice: ", 0, 8);
        switch (choice) {
        case 1:
            addStudent();
            break;
        case 2:
            removeStudent();
            break;
        case 3:
            showReport();
            break;
        case 4:
            markAttendance();
            break;
        case 5:
            displayAll();
            break;
        case 6:
            sortAndDisplay();
            break;
        case 7:
            showDefaulters();
            break;
        case 8:
            printf(saveData() ? "Data saved to %s.\n" : "Could not write %s.\n", DATA_FILE);
            break;
        default:
            break;
        }
    } while (choice != 0);

    if (!saveData()) {
        printf("Warning: could not write %s.\n", DATA_FILE);
    } else {
        printf("Data saved. Goodbye!\n");
    }
    freeAll();
    return 0;
}
