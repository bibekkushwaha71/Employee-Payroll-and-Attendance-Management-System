
#include <stdio.h>
#include <string.h>

// Shared payroll settings (extern)
float bonusRate = 10.0;
float taxRate = 5.0;

// Union for alternative payment details
union Payment {
    char bankAccount[30];
    char upiID[30];
};

// Employee structure
struct Employee {
    int id;
    char name[50];
    float basicSalary;
    union Payment payment;
    int paymentType;
};

// Attendance structure
struct Attendance {
    int present;
    int absent;
    int totalDays;
};

// Salary structure
struct Salary {
    float allowance;
    float deduction;
    float grossSalary;
    float netSalary;
};

// Function declarations
void addEmployee(struct Employee emp[], int n);
void calculateAttendance(struct Attendance *att);
void calculateSalary(struct Employee *emp,
                     struct Salary *sal);
void generatePayslip(struct Employee emp,
                     struct Attendance att,
                     struct Salary sal);

// Main function
int main() {
    struct Employee emp[50];
    struct Attendance att[50];
    struct Salary sal[50];

    static int employeeCount = 0;

    int choice;

    do {
        printf("\n===== EMPLOYEE PAYROLL AND ATTENDANCE SYSTEM =====\n");
        printf("1. Add Employee\n");
        printf("2. Calculate Attendance\n");
        printf("3. Calculate Salary\n");
        printf("4. Generate Payslip\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                if(employeeCount < 50) {
                    addEmployee(emp, employeeCount);
                    employeeCount++;
                }
                else {
                    printf("Employee limit reached!\n");
                }
                break;

            case 2:
                if(employeeCount == 0) {
                    printf("No employees found!\n");
                    break;
                }

                for(int i = 0; i < employeeCount; i++) {
                    printf("\nEmployee: %s\n", emp[i].name);
                    calculateAttendance(&att[i]);
                }
                break;

            case 3:
                if(employeeCount == 0) {
                    printf("No employees found!\n");
                    break;
                }

                for(int i = 0; i < employeeCount; i++) {
                    calculateSalary(&emp[i], &sal[i]);
                }

                printf("\nSalary calculated successfully!\n");
                break;

            case 4:
                if(employeeCount == 0) {
                    printf("No employees found!\n");
                    break;
                }

                for(int i = 0; i < employeeCount; i++) {
                    generatePayslip(emp[i], att[i], sal[i]);
                }
                break;

            case 5:
                printf("Exiting the system...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 5);

    return 0;
}

// Add employee details
void addEmployee(struct Employee emp[], int n) {

    printf("\nEnter Employee ID: ");
    scanf("%d", &emp[n].id);

    printf("Enter Employee Name: ");
    scanf(" %[^\n]", emp[n].name);

    printf("Enter Basic Salary: ");
    scanf("%f", &emp[n].basicSalary);

    printf("Payment Type:\n");
    printf("1. Bank Account\n");
    printf("2. UPI ID\n");
    printf("Enter choice: ");
    scanf("%d", &emp[n].paymentType);

    if(emp[n].paymentType == 1) {
        printf("Enter Bank Account Reference: ");
        scanf("%s", emp[n].payment.bankAccount);
    }
    else {
        printf("Enter UPI ID: ");
        scanf("%s", emp[n].payment.upiID);
    }

    printf("\nEmployee added successfully!\n");
}

// Calculate attendance
void calculateAttendance(struct Attendance *att) {

    register int days;

    printf("Enter total working days: ");
    scanf("%d", &att->totalDays);

    printf("Enter present days: ");
    scanf("%d", &days);

    att->present = days;
    att->absent = att->totalDays - att->present;

    printf("Present Days: %d\n", att->present);
    printf("Absent Days: %d\n", att->absent);
}

// Calculate salary
void calculateSalary(struct Employee *emp,
                     struct Salary *sal) {

    auto float basic = emp->basicSalary;

    sal->allowance = basic * bonusRate / 100;
    sal->grossSalary = basic + sal->allowance;

    sal->deduction = basic * taxRate / 100;

    sal->netSalary = sal->grossSalary - sal->deduction;
}

// Generate payslip
void generatePayslip(struct Employee emp,
                     struct Attendance att,
                     struct Salary sal) {

    printf("\n========== EMPLOYEE PAYSLIP ==========\n");

    printf("Employee ID: %d\n", emp.id);
    printf("Employee Name: %s\n", emp.name);

    printf("\n----- Attendance Details -----\n");
    printf("Total Working Days: %d\n", att.totalDays);
    printf("Present Days: %d\n", att.present);
    printf("Absent Days: %d\n", att.absent);

    printf("\n----- Salary Details -----\n");
    printf("Basic Salary: %.2f\n", emp.basicSalary);
    printf("Allowance: %.2f\n", sal.allowance);
    printf("Gross Salary: %.2f\n", sal.grossSalary);
    printf("Deduction: %.2f\n", sal.deduction);
    printf("Net Salary: %.2f\n", sal.netSalary);

    printf("\n----- Payment Details -----\n");

    if(emp.paymentType == 1) {
        printf("Bank Account: %s\n",
               emp.payment.bankAccount);
    }
    else {
        printf("UPI ID: %s\n",
               emp.payment.upiID);
    }

    printf("======================================\n");
}

