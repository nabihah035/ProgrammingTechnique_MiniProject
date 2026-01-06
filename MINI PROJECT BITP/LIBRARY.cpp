#include <iostream>
#include <fstream>
#include <cstdlib>
#include <iomanip>
#include <string>
using namespace std;

//function prototype
void staff();
void student();
void addbooks();
void addstud();
void student();
bool checkStudent(const char* matricc, const char* passw);
void registerUser();
void searchBook();
void returnBook();
void borrowBookSet();
void bookduedate();

//data structure for student information
struct StudentData {
    char matric[20];
    char pass[50];
};

int main()
{
    //variables for user type and login
    int sos, pass, count = 3;
    char matricc[20];
    char passw[50];

    //welcome message
    cout << "\n                                  ~~~~~ WELCOME TO HYBS LIBRARY ~~~~~                                       \n";
    cout << "                       MAKE YOUR DEAL WITH HYBS LIBRARY MORE EASY USING OUR SYSTEM                          \n";
    cout << "____________________________________________________________________________________________________________\n";

    //user selection (staff or student)
    cout << "\nENTER 1(STAFF) OR 2(STUDENT) : ";
    cin >> sos;

    //invalid user input
    while (sos != 1 && sos != 2)
    {
        cout << "\nERROR. NO DATA";
        cout << "\nENTER 1(STAFF) OR 2(STUDENT) : ";
        cin >> sos;
    }
    //staff or student login
    if (sos == 1)
    {
        do
        {
            cout << "ENTER PASSWORD : ";
            cin >> pass;
            
            //checl password and provide access to staff functions
            if (pass != 123456 && count > 0 && count <= 3)
                cout << "\nWRONG PASSWORD";
            else
                staff();
            count--;

            //display remaining login attempts
            if (pass != 123456 && count > 0)
                cout << "\nremaining try " << count << "\n";
            else
                exit(0);
        } while (pass != 123456);
    }
    else
    {
        //student logim
        cout << "Enter matric number  : ";
        cin >> matricc;

        cout << "Enter password : ";
        cin >> passw;

        bool studentExists = checkStudent(matricc, passw);

        //check if student exist
        if (studentExists) {
            cout << "WELCOME STUDENT" << endl;
            student();
        }
        else {
            cout << "YOU ARE NOT REGISTERED YET" << endl;
            cout << "WANT TO REGISTER (Y/N) :";
            char apa;
            cin >> apa;
            if (apa == 'Y') {
                cout << "-----------------------------------------------------------------------------------------------------";
                registerUser();
                cout << "\nREGISTRATION IS SUCCESSFUL!" << endl;
                student();
            }
        }
    }

    return 0;
    }


//staff function
void staff()
{
    int bos;

    cout << "\nCHOOSE 1(ADD BOOKS) OR 2(ADD STUDENTS) : ";
    cin >> bos;
    //validate user input
    while (bos != 1 && bos != 2)
    {
        cout << "\nERROR. NO DATA";
        cout << "\nCHOOSE 1(ADD BOOKS) OR 2(ADD STUDENTS) : ";
        cin >> bos;
    }
    //call corresponding staff function
    if (bos == 1)
    {
        addbooks();
    }
    else
    {
        addstud();
    }
}

//function add book
void addbooks()
{
    int i = 1;
    string fiction, bookgenre, booktitle;
    char morebook;

    //open file for appending
    ofstream outputFile("librarybooks.txt", ios::out | ios::app);

    //check if file could be opened
    if (!outputFile)
    {
        cerr << "File could not be opened \n";
        exit(1);
    }

    //loop to add multiple book
    do
    {
        cout << "\nFICTION OR NONFICTION : ";
        cin >> fiction;

        cout << "ENTER GENRE OF THE BOOK : ";
        cin.ignore(); // Ignore the newline character left in the buffer
        getline(cin, bookgenre);

        cout << "ENTER THE TITTLE OF THE BOOK : ";
        getline(cin, booktitle);

        // Write data to the file
        outputFile << i++ << ")";
        outputFile << "\tFICTION : " << fiction << "\n";
        outputFile << "\tGENRE   : " << bookgenre << "\n";
        outputFile << "\tTITTLE  : " << booktitle << "\n\n";

        // Ask the user if they want to continue
        cout << " DO YOU WANT TO ADD ANOTHER BOOK (Y/N): ";
        cin >> morebook;

    } while (morebook == 'y' || morebook == 'Y');

}

void addstud()
{
    int i = 1;
    string matrixnum, passtud;
    char morestud;

    //open file 
    ofstream outputFile("StudentId.txt", ios::out | ios::app);
    if (!outputFile)
    {
        cerr << "File could not be opened \n";
        exit(1);
    }

    do
    {
        cout << "\nMATRIX NUMBER : ";
        cin >> matrixnum;

        cout << "ENTER PASSWORD : ";
        cin >> passtud;

        // Write data to the file
        outputFile << matrixnum << " " << passtud << endl;

        // Ask the user if they want to continue
        cout << "DO YOU WANT TO ADD ANOTHER STUDENT (Y/N) : ";
        cin >> morestud;

    } while (morestud == 'y' || morestud == 'Y');

}

//function to handle student action
void student()
{
    int choice;
    //display student menu
    cout << "1. SEARCH BOOK" << endl << "2. BORROW BOOK" << endl << "3. RETURN BOOK" << endl;
    cout << "ENTER YOUR CHOICE : ";
    cin >> choice;
    
    //validate student choice
    while (choice!=1 && choice!=2 && choice!=3)
    {
        cout << "\nERROR. NO DATA";
        cout << "ENTER YOUR CHOICE : ";
        cin >> choice;
    }

    //perform actions based on student choice
    if (choice == 1)
    {
        searchBook(); //call function to search book
    }
    else if(choice == 2)
    {
        borrowBookSet();  // call function to borrowing book
    }
    else
    {
        returnBook();   //call function for returning book
    }
    // Implement student actions based on choice
}

//function to search book in the library
void searchBook()
{
    //define book genre and their corresponding location 
    string bookGenre;
    string book1Genre = "ROMANCE";
    string book2Genre = "COMIC";
    string book3Genre = "FANTASY";
    string book4Genre = "HUMOR";
    string book5Genre = "HORROR";
    string book6Genre = "BIOGRAPHY";
    string book7Genre = "REFERENCES";
    string book8Genre = "SPEECH/TEXTBOOK";
    string book9Genre = "POETRY";


    string book1Location = "Shelf A";
    string book2Location = "Shelf B";
    string book3Location = "Shelf C";
    string book4Location = "Shelf D";
    string book5Location = "Shelf E";
    string book6Location = "Shelf F";
    string book7Location = "Shelf G";
    string book8Location = "Shelf H";
    string book9Location = "Shelf I";

    //ask user the genre of book they want to find
    cout << "Enter the genre of the book you want to search: ";
    cin >> bookGenre;
    if (bookGenre == book1Genre) {
        cout << "Book found! Location: " << book1Location << endl;
    }
    else if (bookGenre == book2Genre) {
        cout << "Book found! Location: " << book2Location << endl;
    }
    else if (bookGenre == book3Genre) {
        cout << "Book found! Location: " << book3Location << endl;
    }
    else if (bookGenre == book4Genre) {
        cout << "Book found! Location: " << book4Location << endl;
    }
    else if (bookGenre == book5Genre) {
        cout << "Book found! Location: " << book5Location << endl;
    }
    else if (bookGenre == book5Genre) {
        cout << "Book found! Location: " << book5Location << endl;
    }
    else if (bookGenre == book6Genre) {
        cout << "Book found! Location: " << book6Location << endl;
    }
    else if (bookGenre == book7Genre) {
        cout << "Book found! Location: " << book7Location << endl;
    }
    else if (bookGenre == book8Genre) {
        cout << "Book found! Location: " << book8Location << endl;
    }
    else if (bookGenre == book9Genre) {
        cout << "Book found! Location: " << book9Location << endl;
    }
    else {
        cout << "Book not found in the library." << endl;
    }
}

//check if student exist in file
bool checkStudent(const char* matricc, const char* passw) {
    ifstream file("StudentId.txt");

    if (!file.is_open()) {
        cout << "Error: Unable to open the file 'StudentId.txt'." << endl;
        return false;
    }

    char matricFromFile[20];
    char passFromFile[50];
    bool found = false;
    
    //compare data from user input and file
    while (file >> matricFromFile >> passFromFile) {
        if (strcmp(matricFromFile, matricc) == 0 && strcmp(passFromFile, passw) == 0) {
            found = true;
            break;
        }
    }

    file.close();
    return found;
}

//function to register new student
void registerUser() {
    StudentData STUDENT_REGISTER;

    //open file
    ofstream outputFile("StudentId.txt", ios::app);

    if (!outputFile) {
        cout << "Error: Unable to open the file 'StudentId.txt'." << endl;
        return;
    }

    cout << "\nPLEASE ENTER YOUR MATRIC NUMBER ";
    cin >> STUDENT_REGISTER.matric;
    cout << "PASSWORD: ";
    cin >> STUDENT_REGISTER.pass;

    //copy the entered data to the file
    outputFile << STUDENT_REGISTER.matric << " " << STUDENT_REGISTER.pass << endl;
    outputFile.close();
}

//function for student to borrow book
void borrowBookSet()
{
    string booktitle;
    int bookNum;

    cout << "Please enter how many books you want to borrow : ";
    cin >> bookNum;

    //maximum 3 books to borrow
    while (bookNum != 1 && bookNum != 2 && bookNum != 3)
    {
        cout << "\nNumber of books you enter is invalid\n";
        cout << "Please re-enter\n";
        cout << "Please enter how many books you want to borrow : ";
        cin >> bookNum;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    //user input books they want to borrow
    for (int i = 0; i < bookNum; i++)
    {
        cout << "\nENTER THE TITLE OF THE BOOK : ";
        getline(cin, booktitle);
    }

    bookduedate();
}

//function for display the due date of the books can be borrow
void bookduedate()
{
    int bookDate;
    int bookReturn;
    cout << "Enter the date for today : ";
    cin >> bookDate;

    //maximum 7 days of borrowing
    bookReturn = bookDate + 7;
    if (bookReturn >= 1 && bookReturn <= 30)
    {
        cout << "\nPlease return all the books before " << bookReturn << "hb" << endl;
    }
    else
    {
        bookReturn = bookReturn - 30;
        cout << "\nPlease return all the books before " << bookReturn << "hb" << endl;
    }
}

//function for when user want to return the book
void returnBook()
{
    int borrowDate;
    int dueDate;
    int borrowBook;
    int pay;
    double sum;
    double money;
    double total;

    cout << "Please enter the borrowed date : " << endl;
    cin >> borrowDate;

    cout << "Please enter the current date : " << endl;
    cin >> dueDate;

    cout << "Total of books borrowed : " << endl;
    cin >> borrowBook;

    //check if student borrowed more than 7 days
    if (dueDate > (borrowDate + 7))
    {
        cout << "Sorry to say. You did not return books on time. We have to charge you RM 5.00 for each book." << endl;

        //late fee will be charge
        sum = 5.00 * borrowBook;
        cout << "Total is RM " << sum << endl;

        cout << "Enter a payment method." << endl;
        cout << "1. CASH" << endl;
        cout << "2. CARD" << endl;
        cin >> pay;
        while (pay != 1 && pay != 2)
        {
            cout << "Invalid payment method" << endl;
            cout << "Enter a payment method.";
            cin >> pay;
        }

        if (pay == 1)
        {
            cout << "Insert your money : RM ";
            cin >> money;
            while (money < sum)
            {
                cout << "Insufficient amount." << endl;
                cout << "Insert your money : RM ";
                cin >> money;
            }

            total = money - sum;
            cout << "Your balance is RM " << total << endl;

        }
        else
        {
            total = sum;
            cout << "You have paid RM " << total << endl;
        }
    }
    else
    {
        cout << "Thankyou for returning the books to the library. See you again!." << endl;
    }
}
