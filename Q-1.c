#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int rollNumber;
    float marks[3];
    float total;
    float percentage;
    char grade[3];
};

void calculateGrade(struct Student *s) {
    if (s->percentage >= 90) strcpy(s->grade, "A+");
    else if (s->percentage >= 80) strcpy(s->grade, "A");
    else if (s->percentage >= 70) strcpy(s->grade, "B+");
    else if (s->percentage >= 60) strcpy(s->grade, "B");
    else if (s->percentage >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

int main() {
    struct Student students[100];
    int count = 0;
    int choice;
    int i, j;

    do {
        printf("\n--- Student Menu ---\n");
        printf("1. Add Student\n");
        printf("2. Display All & Rank\n");
        printf("3. Search by Grade\n");
        printf("4. Class Average & Status\n");
        printf("5. Search by Roll Number\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter Name: ");
            scanf("%s", students[count].name);
            printf("Enter Roll Number: ");
            scanf("%d", &students[count].rollNumber);
            
            students[count].total = 0;
            for(i = 0; i < 3; i++) {
                do {
                    printf("Enter marks for Subject %d (0-100): ", i+1);
                    scanf("%f", &students[count].marks[i]);
                } while(students[count].marks[i] < 0 || students[count].marks[i] > 100);
                students[count].total += students[count].marks[i];
            }
            
            students[count].percentage = students[count].total / 3.0;
            calculateGrade(&students[count]);
            count++;
        }
        else if (choice == 2) {
            struct Student temp;
            for (i = 0; i < count - 1; i++) {
                for (j = 0; j < count - i - 1; j++) {
                    if (students[j].percentage < students[j + 1].percentage) {
                        temp = students[j];
                        students[j] = students[j + 1];
                        students[j + 1] = temp;
                    }
                }
            }
            
            printf("Rank\tName\tPercentage\tGrade\n");
            for(i = 0; i < count; i++) {
                printf("%d\t%s\t%.2f\t\t%s\n", i+1, students[i].name, students[i].percentage, students[i].grade);
            }
        }
        else if (choice == 3) {
            char searchGrade[3];
            printf("Enter Grade to search (A+, A, B+, B, C, F): ");
            scanf("%s", searchGrade);
            for(i = 0; i < count; i++) {
                if(strcmp(students[i].grade, searchGrade) == 0) {
                    printf("Found: %s (Roll: %d)\n", students[i].name, students[i].rollNumber);
                }
            }
        }
        else if (choice == 4) {
            float sum = 0, avg;
            for(i = 0; i < count; i++) sum += students[i].percentage;
            avg = sum / count;
            printf("Class Average: %.2f\n", avg);
            
            for(i = 0; i < count; i++) {
                printf("%s is %s average.\n", students[i].name, 
                       (students[i].percentage >= avg) ? "ABOVE" : "BELOW");
            }
        }
        else if (choice == 5) {
            int searchRoll;
            printf("Enter Roll Number: ");
            scanf("%d", &searchRoll);
            for(i = 0; i < count; i++) {
                if(students[i].rollNumber == searchRoll) {
                    printf("Student: %s, Percentage: %.2f\n", students[i].name, students[i].percentage);
                }
            }
        }

    } while (choice != 6);

    return 0;
}