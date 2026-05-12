# Cleaned UI Improvements for Payroll Management System

Use `system("cls")` before every major screen so the console stays clean and readable.

## Updated `menu()`

```cpp
void menu()
{
    system("cls");

    cout << "==========================================" << endl;
    cout << "        PAYROLL MANAGEMENT SYSTEM         " << endl;
    cout << "==========================================" << endl;

    cout << "\n[ i ] Insert New Employee" << endl;
    cout << "[ e ] Edit Employee Record" << endl;
    cout << "[ d ] Delete Employee Record" << endl;
    cout << "[ s ] Search Employee" << endl;
    cout << "[ l ] List All Employees" << endl;
    cout << "[ p ] Print Payslip" << endl;
    cout << "[ q ] Quit Program" << endl;

    cout << "\n==========================================" << endl;
    cout << "Enter Option : ";
}
```

---

## Updated `insert()`

```cpp
void insert()
{
    system("cls");

    int i=num;
    int sal,PF,TAX,HRA,MealA,MedicalA,TransportA,LoanBal,LoanDeb,h,DA;
    char loan;

    num+=1;

    cout << "==========================================" << endl;
    cout << "          ADD NEW EMPLOYEE                " << endl;
    cout << "==========================================" << endl;

    cout << "Name                : ";
    cin >> emp[i].name;

    cout << "Employee Code       : ";
    cin >> emp[i].code;

    cout << "Designation         : ";
    cin >> emp[i].designation;

    cout << "Experience (Years)  : ";
    cin >> emp[i].exp;

    cout << "Age                 : ";
    cin >> emp[i].age;

    cout << "Working Hours       : ";
    cin >> h;

    sal = h * 300;
    emp[i].workingHours = h;

    do
    {
        cout << "Any Loan (Y/N)      : ";
        loan = getche();
        cout << endl;

        if(loan=='Y'|| loan=='y' || loan=='n' || loan=='N')
            break;

    }while(1);

    if(loan=='y'|| loan=='Y')
    {
        cout << "Loan Balance        : ";
        cin >> LoanBal;
    }
    else
    {
        LoanBal = 0;
    }

    TAX = 0.04 * sal;
    DA = 1.20 * sal;
    PF = 0.12 * sal;
    HRA = sal * 0.27;
    MealA = 300;
    MedicalA = 300;
    TransportA = 300;
    LoanDeb = sal * 0.09;

    if(LoanDeb > LoanBal)
    {
        LoanBal = 0;
        LoanDeb = LoanBal;
    }

    emp[i].salary = sal;
    emp[i].DA = DA;
    emp[i].tax = TAX;
    emp[i].PF = PF;
    emp[i].HRA = HRA;
    emp[i].MealAllowance = MealA;
    emp[i].MedicalAllowance = MedicalA;
    emp[i].TransportAllowance = TransportA;
    emp[i].LoanBalance = LoanBal - LoanDeb;
    emp[i].AnyLoan = loan;
    emp[i].LoanDebit = LoanDeb;

    emp[i].grosspay =
    (sal + MealA + MedicalA + TransportA + HRA + DA)
    - (PF + TAX + LoanDeb);

    cout << "\n==========================================" << endl;
    cout << " Employee Record Added Successfully!" << endl;
    cout << "==========================================" << endl;

    getch();
}
```

---

## Updated `list()`

```cpp
void list()
{
    system("cls");

    cout << "===============================================================" << endl;
    cout << "                     EMPLOYEE RECORDS                          " << endl;
    cout << "===============================================================" << endl;

    cout << left
         << setw(15) << "Name"
         << setw(10) << "Code"
         << setw(15) << "Designation"
         << setw(10) << "Exp"
         << setw(10) << "Age"
         << setw(12) << "Salary" << endl;

    cout << "===============================================================" << endl;

    for(int i=0; i<num; i++)
    {
        cout << left
             << setw(15) << emp[i].name
             << setw(10) << emp[i].code
             << setw(15) << emp[i].designation
             << setw(10) << emp[i].exp
             << setw(10) << emp[i].age
             << setw(12) << emp[i].grosspay << endl;
    }

    cout << "===============================================================" << endl;

    getch();
}
```

---

## Updated `search()`

```cpp
void search()
{
    system("cls");

    int jobcode;
    bool found = false;

    cout << "==========================================" << endl;
    cout << "            SEARCH EMPLOYEE               " << endl;
    cout << "==========================================" << endl;

    cout << "Enter Employee Code : ";
    cin >> jobcode;

    for(int i=0; i<num; i++)
    {
        if(emp[i].code == jobcode)
        {
            found = true;

            cout << "\nEmployee Found!\n" << endl;

            cout << "Name          : " << emp[i].name << endl;
            cout << "Code          : " << emp[i].code << endl;
            cout << "Designation   : " << emp[i].designation << endl;
            cout << "Experience    : " << emp[i].exp << " Years" << endl;
            cout << "Age           : " << emp[i].age << endl;
            cout << "Gross Salary  : " << emp[i].grosspay << endl;
        }
    }

    if(!found)
    {
        cout << "\nEmployee Record Not Found!" << endl;
    }

    getch();
}
```

---

## Updated `displayPayslip()`

```cpp
void displayPayslip()
{
    system("cls");

    int code;

    cout << "==========================================" << endl;
    cout << "              EMPLOYEE PAYSLIP            " << endl;
    cout << "==========================================" << endl;

    cout << "Enter Employee Code : ";
    cin >> code;

    for(int i=0; i<num; i++)
    {
        if(emp[i].code == code)
        {
            cout << "\nEmployee Name : " << emp[i].name << endl;
            cout << "Working Hours : " << emp[i].workingHours << " Hrs" << endl;

            cout << "\n----------- Earnings -----------" << endl;
            cout << "Basic Pay           : " << emp[i].salary << endl;
            cout << "HRA                 : " << emp[i].HRA << endl;
            cout << "DA                  : " << emp[i].DA << endl;
            cout << "Meal Allowance      : " << emp[i].MealAllowance << endl;
            cout << "Medical Allowance   : " << emp[i].MedicalAllowance << endl;
            cout << "Transport Allowance : " << emp[i].TransportAllowance << endl;

            cout << "\n----------- Deductions -----------" << endl;
            cout << "PF                  : " << emp[i].PF << endl;
            cout << "Tax                 : " << emp[i].tax << endl;
            cout << "Loan Debit          : " << emp[i].LoanDebit << endl;

            cout << "\n----------------------------------" << endl;
            cout << "Total Gross Pay     : " << emp[i].grosspay << endl;
            cout << "----------------------------------" << endl;
        }
    }

    getch();
}
```

---

## Recommended Places to Add `system("cls")`

Add `system("cls")` at the beginning of:

```cpp
insert();
edit();
deletes();
search();
list();
displayPayslip();
menu();
```

This keeps the terminal clean after every operation.

"# Payroll-Management-SYS" 
