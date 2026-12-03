#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "students.dat"
#define TEMP_FILE "students.tmp"
#define NAME_LENGTH 100
#define COURSE_LENGTH 100
#define GENDER_LENGTH 20

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int age;
    char gender[GENDER_LENGTH];
    char course[COURSE_LENGTH];
    float gpa;
} Student;

static void readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
}

static int readInt(const char *prompt) {
    char input[100];
    char *end;
    long value;

    for (;;) {
        readLine(prompt, input, sizeof(input));
        value = strtol(input, &end, 10);

        if (input[0] != '\0' && *end == '\0' &&
            value >= -2147483647L && value <= 2147483647L) {
            return (int)value;
        }

        printf("Please enter a valid whole number.\n");
    }
}

static float readGpa(void) {
    char input[100];
    char *end;
    float value;

    for (;;) {
        readLine("GPA (0.0-10.0): ", input, sizeof(input));
        value = strtof(input, &end);

        if (input[0] != '\0' && *end == '\0' &&
            value >= 0.0f && value <= 10.0f) {
            return value;
        }

        printf("Please enter a GPA between 0.0 and 10.0.\n");
    }
}

static int findStudent(int id, Student *student) {
    FILE *file = fopen(DATA_FILE, "rb");
    Student current;

    if (file == NULL) {
        return 0;
    }

    while (fread(&current, sizeof(Student), 1, file) == 1) {
        if (current.id == id) {
            if (student != NULL) {
                *student = current;
            }
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

static void printStudent(const Student *student) {
    printf("\nID: %d\n", student->id);
    printf("Name: %s\n", student->name);
    printf("Age: %d\n", student->age);
    printf("Gender: %s\n", student->gender);
    printf("Course: %s\n", student->course);
    printf("GPA: %.2f\n", student->gpa);
}

static void addStudent(void) {
    Student student;
    FILE *file;

    student.id = readInt("Student ID: ");
    if (findStudent(student.id, NULL)) {
        printf("A student with that ID already exists.\n");
        return;
    }

    readLine("Name: ", student.name, sizeof(student.name));
    student.age = readInt("Age: ");
    readLine("Gender: ", student.gender, sizeof(student.gender));
    readLine("Course: ", student.course, sizeof(student.course));
    student.gpa = readGpa();

    file = fopen(DATA_FILE, "ab");
    if (file == NULL) {
        perror("Could not open student data file");
        return;
    }

    if (fwrite(&student, sizeof(Student), 1, file) != 1) {
        printf("Could not save the student record.\n");
    } else {
        printf("Student record added successfully.\n");
    }

    fclose(file);
}

static void deleteStudent(void) {
    int id = readInt("Enter the ID to delete: ");
    FILE *source = fopen(DATA_FILE, "rb");
    FILE *temporary;
    Student student;
    int found = 0;

    if (source == NULL) {
        printf("No student records found.\n");
        return;
    }

    temporary = fopen(TEMP_FILE, "wb");
    if (temporary == NULL) {
        perror("Could not create temporary file");
        fclose(source);
        return;
    }

    while (fread(&student, sizeof(Student), 1, source) == 1) {
        if (student.id == id) {
            found = 1;
        } else if (fwrite(&student, sizeof(Student), 1, temporary) != 1) {
            printf("Error writing temporary data file.\n");
            fclose(source);
            fclose(temporary);
            remove(TEMP_FILE);
            return;
        }
    }

    fclose(source);
    fclose(temporary);

    if (!found) {
        remove(TEMP_FILE);
        printf("Student ID %d was not found.\n", id);
        return;
    }

    if (remove(DATA_FILE) != 0 || rename(TEMP_FILE, DATA_FILE) != 0) {
        perror("Could not replace student data file");
        printf("The temporary file is named %s.\n", TEMP_FILE);
        return;
    }

    printf("Student record deleted successfully.\n");
}

static void updateStudent(void) {
    int id = readInt("Enter the ID to update: ");
    FILE *file = fopen(DATA_FILE, "r+b");
    Student student;

    if (file == NULL) {
        printf("No student records found.\n");
        return;
    }

    while (fread(&student, sizeof(Student), 1, file) == 1) {
        if (student.id == id) {
            printf("Enter the updated details:\n");
            readLine("Name: ", student.name, sizeof(student.name));
            student.age = readInt("Age: ");
            readLine("Gender: ", student.gender, sizeof(student.gender));
            readLine("Course: ", student.course, sizeof(student.course));
            student.gpa = readGpa();

            if (fseek(file, -(long)sizeof(Student), SEEK_CUR) != 0 ||
                fwrite(&student, sizeof(Student), 1, file) != 1) {
                printf("Could not update the student record.\n");
            } else {
                printf("Student record updated successfully.\n");
            }

            fclose(file);
            return;
        }
    }

    fclose(file);
    printf("Student ID %d was not found.\n", id);
}

static void searchStudent(void) {
    int id = readInt("Enter the ID to search for: ");
    Student student;

    if (findStudent(id, &student)) {
        printStudent(&student);
    } else {
        printf("Student ID %d was not found.\n", id);
    }
}

static void displayStudents(void) {
    FILE *file = fopen(DATA_FILE, "rb");
    Student student;
    int count = 0;

    if (file == NULL) {
        printf("No student records found.\n");
        return;
    }

    while (fread(&student, sizeof(Student), 1, file) == 1) {
        printStudent(&student);
        count++;
    }

    fclose(file);

    if (count == 0) {
        printf("No student records found.\n");
    }
}

int main(void) {
    int choice;

    for (;;) {
        printf("\n=== Student Management System ===\n");
        printf("1. Add student\n");
        printf("2. Delete student\n");
        printf("3. Update student\n");
        printf("4. Search student\n");
        printf("5. Display all students\n");
        printf("0. Exit\n");

        choice = readInt("Choose an option: ");

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                deleteStudent();
                break;
            case 3:
                updateStudent();
                break;
            case 4:
                searchStudent();
                break;
            case 5:
                displayStudents();
                break;
            case 0:
                printf("Goodbye.\n");
                return 0;
            default:
                printf("Invalid option. Choose 0-5.\n");
        }
    }
}
