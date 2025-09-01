#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    float basicSalary;
    int daysPresent;
};

// Function to calculate net salary
float calculateNetSalary(struct Employee e) {
    float bonus = 0, tax = 0;

    // Bonus based on attendance
    if (e.daysPresent > 25)
        bonus = 0.10 * e.basicSalary;
    else if (e.daysPresent > 20)
        bonus = 0.05 * e.basicSalary;

    // Tax deduction
    if (e.basicSalary > 50000)
        tax = 0.10 * e.basicSalary;

    return (e.basicSalary + bonus - tax);
}

// Add employee
void addEmployee() {
    struct Employee e;
    FILE *fp = fopen("employee.dat", "ab");

    printf("\nEnter Employee ID: ");
    scanf("%d", &e.id);
    getchar(); // clear buffer
    printf("Enter Employee Name: ");
    fgets(e.name, sizeof(e.name), stdin);
    e.name[strcspn(e.name, "\n")] = '\0'; // remove newline
    printf("Enter Basic Salary: ");
    scanf("%f", &e.basicSalary);
    printf("Enter Days Present (out of 30): ");
    scanf("%d", &e.daysPresent);

    fwrite(&e, sizeof(e), 1, fp);
    fclose(fp);

    printf("Employee record saved successfully.\n");
}

// Display all employees
void displayAll() {
    struct Employee e;
    FILE *fp = fopen("employee.dat", "rb");

    if (!fp) {
        printf("No records found!\n");
        return;
    }

    printf("\n--------------------------------------------------------------\n");
    printf("%-10s %-20s %-15s %-12s %-15s\n", 
           "ID", "Name", "Basic Salary", "Present", "Net Salary");
    printf("--------------------------------------------------------------\n");

    while (fread(&e, sizeof(e), 1, fp)) {
        printf("%-10d %-20s %-15.2f %-12d %-15.2f\n", 
               e.id, e.name, e.basicSalary, e.daysPresent, calculateNetSalary(e));
    }

    fclose(fp);
}

// Search employee by ID
void searchEmployee() {
    struct Employee e;
    int id, found = 0;
    FILE *fp = fopen("employee.dat", "rb");

    if (!fp) {
        printf("No records found!\n");
        return;
    }

    printf("Enter Employee ID to search: ");
    scanf("%d", &id);

    while (fread(&e, sizeof(e), 1, fp)) {
        if (e.id == id) {
            printf("\nEmployee Found:\n");
            printf("ID: %d\nName: %s\nBasic Salary: %.2f\nDays Present: %d\nNet Salary: %.2f\n",
                   e.id, e.name, e.basicSalary, e.daysPresent, calculateNetSalary(e));
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Employee not found!\n");
    }

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n==== Employee Payroll System (C) ====");
        printf("\n1. Add Employee");
        printf("\n2. Display All Employees");
        printf("\n3. Search Employee by ID");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayAll(); break;
            case 3: searchEmployee(); break;
            case 4: 
                printf("Exiting program...\n");
                exit(0);
            default: 
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
