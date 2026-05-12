#include<iostream>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<conio.h>
#include<windows.h>
#include<iomanip>
#include<ctype.h>

#define max 50

using namespace std;

class Employee
{
public:
    char name[30];
    int code;
    char designation[30];
    int experience;
    int age;
    int workingHours;

    int salary;
    int HRA;
    int DA;
    int PF;
    int tax;

    int mealAllowance;
    int medicalAllowance;
    int transportAllowance;

    int loanBalance;
    int loanDebit;
    char anyLoan;

    int grossPay;
};

Employee emp[max];

int num = 0;

void pauseScreen()
{
    cout << "\n\nPress any key to continue...";
    getch();
}

void clearScreen()
{
    system("cls");
}

void title(string text)
{
    cout << "======================================================" << endl;
    cout << "              " << text << endl;
    cout << "======================================================" << endl;
}

void calculateSalary(int i)
{
    int sal = emp[i].workingHours * 300;

    emp[i].salary = sal;
    emp[i].HRA = sal * 0.27;
    emp[i].DA = sal * 1.20;
    emp[i].PF = sal * 0.12;
    emp[i].tax = sal * 0.04;

    emp[i].mealAllowance = 300;
    emp[i].medicalAllowance = 300;
    emp[i].transportAllowance = 300;

    emp[i].loanDebit = sal * 0.09;

    if(emp[i].loanDebit > emp[i].loanBalance)
    {
        emp[i].loanDebit = emp[i].loanBalance;
    }

    emp[i].loanBalance -= emp[i].loanDebit;

    emp[i].grossPay =
    (emp[i].salary +
     emp[i].HRA +
     emp[i].DA +
     emp[i].mealAllowance +
     emp[i].medicalAllowance +
     emp[i].transportAllowance)

     -

    (emp[i].PF +
     emp[i].tax +
     emp[i].loanDebit);
}

void insertEmployee()
{
    clearScreen();
    title("ADD NEW EMPLOYEE");

    int i = num;

    cout << "Employee Name        : ";
    cin >> emp[i].name;

    cout << "Employee Code        : ";
    cin >> emp[i].code;

    cout << "Designation          : ";
    cin >> emp[i].designation;

    cout << "Experience (Years)   : ";
    cin >> emp[i].experience;

    cout << "Age                  : ";
    cin >> emp[i].age;

    cout << "Working Hours        : ";
    cin >> emp[i].workingHours;

    cout << "Any Loan (Y/N)       : ";
    cin >> emp[i].anyLoan;

    if(emp[i].anyLoan == 'Y' || emp[i].anyLoan == 'y')
    {
        cout << "Loan Balance         : ";
        cin >> emp[i].loanBalance;
    }
    else
    {
        emp[i].loanBalance = 0;
    }

    calculateSalary(i);

    num++;

    cout << "\nEmployee Added Successfully!";
    pauseScreen();
}

void listEmployees()
{
    clearScreen();
    title("EMPLOYEE RECORDS");

    if(num == 0)
    {
        cout << "No employee records found.\n";
        pauseScreen();
        return;
    }

    cout << left
         << setw(15) << "Name"
         << setw(10) << "Code"
         << setw(15) << "Designation"
         << setw(10) << "Exp"
         << setw(10) << "Age"
         << setw(12) << "Salary" << endl;

    cout << "--------------------------------------------------------------" << endl;

    for(int i = 0; i < num; i++)
    {
        cout << left
             << setw(15) << emp[i].name
             << setw(10) << emp[i].code
             << setw(15) << emp[i].designation
             << setw(10) << emp[i].experience
             << setw(10) << emp[i].age
             << setw(12) << emp[i].grossPay
             << endl;
    }

    pauseScreen();
}

void searchEmployee()
{
    clearScreen();
    title("SEARCH EMPLOYEE");

    int code;
    bool found = false;

    cout << "Enter Employee Code : ";
    cin >> code;

    for(int i = 0; i < num; i++)
    {
        if(emp[i].code == code)
        {
            found = true;

            cout << "\nEmployee Found\n";
            cout << "---------------------------" << endl;

            cout << "Name          : " << emp[i].name << endl;
            cout << "Code          : " << emp[i].code << endl;
            cout << "Designation   : " << emp[i].designation << endl;
            cout << "Experience    : " << emp[i].experience << " Years" << endl;
            cout << "Age           : " << emp[i].age << endl;
            cout << "Gross Salary  : " << emp[i].grossPay << endl;
        }
    }

    if(!found)
    {
        cout << "\nEmployee Record Not Found!\n";
    }

    pauseScreen();
}

void deleteEmployee()
{
    clearScreen();
    title("DELETE EMPLOYEE");

    int code;
    bool found = false;

    cout << "Enter Employee Code : ";
    cin >> code;

    for(int i = 0; i < num; i++)
    {
        if(emp[i].code == code)
        {
            found = true;

            for(int j = i; j < num - 1; j++)
            {
                emp[j] = emp[j + 1];
            }

            num--;

            cout << "\nEmployee Deleted Successfully!\n";
            break;
        }
    }

    if(!found)
    {
        cout << "\nEmployee Record Not Found!\n";
    }

    pauseScreen();
}

void editEmployee()
{
    clearScreen();
    title("EDIT EMPLOYEE");

    int code;
    bool found = false;

    cout << "Enter Employee Code : ";
    cin >> code;

    for(int i = 0; i < num; i++)
    {
        if(emp[i].code == code)
        {
            found = true;

            cout << "\nEnter New Details\n";
            cout << "---------------------------\n";

            cout << "New Name             : ";
            cin >> emp[i].name;

            cout << "New Designation      : ";
            cin >> emp[i].designation;

            cout << "New Experience       : ";
            cin >> emp[i].experience;

            cout << "New Age              : ";
            cin >> emp[i].age;

            cout << "New Working Hours    : ";
            cin >> emp[i].workingHours;

            calculateSalary(i);

            cout << "\nEmployee Updated Successfully!\n";
        }
    }

    if(!found)
    {
        cout << "\nEmployee Record Not Found!\n";
    }

    pauseScreen();
}

void displayPayslip()
{
    clearScreen();
    title("EMPLOYEE PAYSLIP");

    int code;
    bool found = false;

    cout << "Enter Employee Code : ";
    cin >> code;

    for(int i = 0; i < num; i++)
    {
        if(emp[i].code == code)
        {
            found = true;

            cout << "\nEmployee Name : " << emp[i].name << endl;
            cout << "Working Hours : " << emp[i].workingHours << " Hours\n";

            cout << "\n========== Earnings ==========\n";

            cout << "Basic Salary         : " << emp[i].salary << endl;
            cout << "HRA                  : " << emp[i].HRA << endl;
            cout << "DA                   : " << emp[i].DA << endl;
            cout << "Meal Allowance       : " << emp[i].mealAllowance << endl;
            cout << "Medical Allowance    : " << emp[i].medicalAllowance << endl;
            cout << "Transport Allowance  : " << emp[i].transportAllowance << endl;

            cout << "\n========== Deductions ==========\n";

            cout << "PF                   : " << emp[i].PF << endl;
            cout << "Tax                  : " << emp[i].tax << endl;
            cout << "Loan Debit           : " << emp[i].loanDebit << endl;

            cout << "\n=================================\n";

            cout << "Gross Pay            : " << emp[i].grossPay << endl;
        }
    }

    if(!found)
    {
        cout << "\nEmployee Record Not Found!\n";
    }

    pauseScreen();
}

void login()
{
    char username[20];
    char password[20];

    clearScreen();
    title("LOGIN");

    cout << "Username : ";
    cin >> username;

    cout << "Password : ";
    cin >> password;

    if(strcmp(username, "admin") == 0 &&
       strcmp(password, "password") == 0)
    {
        cout << "\nLogin Successful!";
        Sleep(1000);
    }
    else
    {
        cout << "\nInvalid Username or Password!";
        Sleep(1500);
        login();
    }
}

void menu()
{
    clearScreen();

    title("PAYROLL MANAGEMENT SYSTEM");

    cout << "[1] Add Employee" << endl;
    cout << "[2] List Employees" << endl;
    cout << "[3] Search Employee" << endl;
    cout << "[4] Edit Employee" << endl;
    cout << "[5] Delete Employee" << endl;
    cout << "[6] Generate Payslip" << endl;
    cout << "[7] Exit" << endl;

    cout << "\nEnter Your Choice : ";
}

int main()
{
    login();

    int choice;

    while(true)
    {
        menu();

        cin >> choice;

        switch(choice)
        {
            case 1:
                insertEmployee();
                break;

            case 2:
                listEmployees();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                editEmployee();
                break;

            case 5:
                deleteEmployee();
                break;

            case 6:
                displayPayslip();
                break;

            case 7:
                clearScreen();
                cout << "Thank You For Using Payroll System!\n";
                exit(0);

            default:
                cout << "\nInvalid Choice!";
                pauseScreen();
        }
    }

    return 0;
}
