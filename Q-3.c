#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    int joinYear;
};

int main() {
    struct Employee emps[100];
    int count = 0;
    int choice, currentYear;
    int i;

    printf("Enter Current Year: ");
    scanf("%d", &currentYear);

    do {
        printf("\n1. Add Employee\n2. Dept Statistics\n3. Annual Appraisal\n4. Promotion Check\n5. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("ID: "); scanf("%d", &emps[count].id);
            printf("Name: "); scanf("%s", emps[count].name);
            printf("Dept (IT/HR/Finance/Marketing/Operations): "); scanf("%s", emps[count].department);
            printf("Designation (Intern/Junior/Senior/Manager): "); scanf("%s", emps[count].designation);
            printf("Salary: "); scanf("%f", &emps[count].salary);
            printf("Join Year: "); scanf("%d", &emps[count].joinYear);
            count++;
        }
        else if (choice == 2) {
            float itSum = 0, hrSum = 0, finSum = 0;
            for(i=0; i<count; i++) {
                if(strcmp(emps[i].department, "IT") == 0) itSum += emps[i].salary;
                if(strcmp(emps[i].department, "HR") == 0) hrSum += emps[i].salary;
                if(strcmp(emps[i].department, "Finance") == 0) finSum += emps[i].salary;
            }
            printf("Total Salaries -> IT: %.2f, HR: %.2f, Finance: %.2f\n", itSum, hrSum, finSum);
        }
        else if (choice == 3) {
            float percentage;
            printf("Enter increment percentage (5-15): ");
            scanf("%f", &percentage);
            for(i=0; i<count; i++) {
                emps[i].salary += emps[i].salary * (percentage / 100.0);
            }
            printf("Salaries updated.\n");
        }
        else if (choice == 4) {
            printf("Employees Eligible for Promotion (>3 Years):\n");
            for(i=0; i<count; i++) {
                int exp = currentYear - emps[i].joinYear;
                if(exp > 3) {
                    printf("%s (%d years) - %s\n", emps[i].name, exp, emps[i].designation);
                }
            }
        }

    } while (choice != 5);

    return 0;
}