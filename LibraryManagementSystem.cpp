#include<iostream>
#include<fstream>
#include<string>
#include<sstream>

using namespace std;


void saveData();
void loadData();

void addBook();
void showBooks();

void registerMember();
void showMembers();

void borrowBook();
void returnBook();

void showBorrowHistory();
void showReturnHistory();


const int SIZE = 100;

string bookTitle[SIZE];
string author[SIZE];
string genre[SIZE];
int copies[SIZE];

string memberName[SIZE];
int borrowedBooks[SIZE] = {0};

string borrowHistory[SIZE];
string returnHistory[SIZE];

int totalBooks = 0;
int totalMembers = 0;
int totalBorrow = 0;
int totalReturn = 0;


void saveData()
{
    fstream file("library.csv", ios::out);
    if(!file) {
        cout << "Error opening file for saving!\n";
        return;
    }

    file << "TYPE,DETAIL1,DETAIL2,DETAIL3,DETAIL4,DETAIL5\n";

    for(int i=0; i<totalBooks; i++)
    {
        file << "BOOK," << bookTitle[i] << "," << author[i] << "," << genre[i] << "," << copies[i] << "\n";
    }

    for(int i=0; i<totalMembers; i++)
    {
        file << "MEMBER," << memberName[i] << "," << borrowedBooks[i] << "\n";
    }

    for(int i=0; i<totalBorrow; i++)
    {
        file << "BORROW," << borrowHistory[i] << "\n";
    }

    for(int i=0; i<totalReturn; i++)
    {
        file << "RETURN," << returnHistory[i] << "\n";
    }

    file.close();
}


void loadData()
{
    fstream file("library.csv", ios::in);
    if(!file)
    {
        return; 
    }

    string line;
    getline(file, line); 

    while(getline(file, line))
    {
        if(line.empty()) continue;

        stringstream ss(line);
        string type;
        getline(ss, type, ',');

        if(type == "BOOK" && totalBooks < SIZE)
        {
            getline(ss, bookTitle[totalBooks], ',');
            getline(ss, author[totalBooks], ',');
            getline(ss, genre[totalBooks], ',');
            string tempCopies;
            getline(ss, tempCopies, ',');
            if(!tempCopies.empty()) {
                copies[totalBooks] = stoi(tempCopies);
            }
            totalBooks++;
        }
        else if(type == "MEMBER" && totalMembers < SIZE)
        {
            getline(ss, memberName[totalMembers], ',');
            string tempBorrowed;
            if(getline(ss, tempBorrowed, ',')) {
                borrowedBooks[totalMembers] = stoi(tempBorrowed);
            }
            totalMembers++;
        }
        else if(type == "BORROW" && totalBorrow < SIZE)
        {
            getline(ss, borrowHistory[totalBorrow]);
            totalBorrow++;
        }
        else if(type == "RETURN" && totalReturn < SIZE)
        {
            getline(ss, returnHistory[totalReturn]);
            totalReturn++;
        }
    }

    file.close();
}


void addBook()
{
    if(totalBooks >= SIZE)
    {
        cout << "\nBook Storage Full!\n";
        return;
    }

    cin.ignore(1000, '\n');

    cout << "\nEnter Book Title: ";
    getline(cin, bookTitle[totalBooks]);

    cout << "Enter Author Name: ";
    getline(cin, author[totalBooks]);

    cout << "Enter Genre: ";
    getline(cin, genre[totalBooks]);

    cout << "Enter Number of Copies: ";
    cin >> copies[totalBooks];

    totalBooks++;
    saveData();
    cout << "\nBook Added Successfully!\n";
}


void showBooks()
{
    if(totalBooks == 0)
    {
        cout << "\nNo Books Available!\n";
        return;
    }

    cout << "\n========== BOOK RECORD ==========\n";
    for(int i=0; i<totalBooks; i++)
    {
        cout << "\nBook ID: " << i << "\n"
             << "Title : " << bookTitle[i] << "\n"
             << "Author: " << author[i] << "\n"
             << "Genre : " << genre[i] << "\n"
             << "Copies: " << copies[i] << "\n";
    }
}


void registerMember()
{
    if(totalMembers >= SIZE)
    {
        cout << "\nMember Storage Full!\n";
        return;
    }

    cin.ignore(1000, '\n');

    cout << "\nEnter Member Name: ";
    getline(cin, memberName[totalMembers]);
    borrowedBooks[totalMembers] = 0;

    totalMembers++;
    saveData();
    cout << "\nMember Registered Successfully!\n";
}


void showMembers()
{
    if(totalMembers == 0)
    {
        cout << "\nNo Members Registered!\n";
        return;
    }

    cout << "\n========== MEMBER RECORD ==========\n";
    for(int i=0; i<totalMembers; i++)
    {
        cout << "Member ID " << i << " : " << memberName[i] 
             << " (Currently Borrowed: " << borrowedBooks[i] << "/3)\n";
    }
}


void borrowBook()
{
    if(totalBooks == 0 || totalMembers == 0)
    {
        cout << "\nAdd Books and Members First!\n";
        return;
    }

    showMembers();
    showBooks();

    int memberID, bookID;
    cout << "\nEnter Member ID: ";
    cin >> memberID;
    cout << "Enter Book ID: ";
    cin >> bookID;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid Input Type!\n";
        return;
    }

    if(bookID >= 0 && bookID < totalBooks && memberID >= 0 && memberID < totalMembers)
    {
        if(copies[bookID] > 0 && borrowedBooks[memberID] < 3)
        {
            copies[bookID]--;
            borrowedBooks[memberID]++;

            borrowHistory[totalBorrow] = memberName[memberID] + " borrowed " + bookTitle[bookID];
            totalBorrow++;

            saveData();
            cout << "\nBook Borrowed Successfully!\n";
        }
        else
        {
            cout << "\nBook Not Available OR Member Borrow Limit (3 Books) Reached!\n";
        }
    }
    else
    {
        cout << "\nInvalid IDs Entered!\n";
    }
}


void returnBook()
{
    if(totalBooks == 0 || totalMembers == 0)
    {
        cout << "\nNo Library Records exist!\n";
        return;
    }

    showMembers();
    showBooks();

    int memberID, bookID, lateDays;
    cout << "\nEnter Member ID: ";
    cin >> memberID;
    cout << "Enter Book ID: ";
    cin >> bookID;
    cout << "Enter Late Days: ";
    cin >> lateDays;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\nInvalid Input Type!\n";
        return;
    }

    if(bookID >= 0 && bookID < totalBooks && memberID >= 0 && memberID < totalMembers)
    {
        if(borrowedBooks[memberID] > 0)
        {
            copies[bookID]++;
            borrowedBooks[memberID]--;

            float lateFee = lateDays * 20.0f;

            returnHistory[totalReturn] = memberName[memberID] + " returned " + bookTitle[bookID] + " | Late Fee = " + to_string(lateFee);
            totalReturn++;

            saveData();
            cout << "\nLate Fee Charges = " << lateFee << "\n";
            cout << "Book Returned Successfully!\n";
        }
        else
        {
            cout << "\nThis Member has no record of borrowing books!\n";
        }
    }
    else
    {
        cout << "\nInvalid IDs Entered!\n";
    }
}


void showBorrowHistory()
{
    if(totalBorrow == 0)
    {
        cout << "\nNo Borrow History Found!\n";
        return;
    }

    cout << "\n========== BORROW HISTORY ==========\n";
    for(int i=0; i<totalBorrow; i++)
    {
        cout << borrowHistory[i] << endl;
    }
}


void showReturnHistory()
{
    if(totalReturn == 0)
    {
        cout << "\nNo Return History Found!\n";
        return;
    }

    cout << "\n========== RETURN HISTORY ==========\n";
    for(int i=0; i<totalReturn; i++)
    {
        cout << returnHistory[i] << endl;
    }
}


int main()
{
    loadData();
    int choice;

    do
    {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Book\n2. Show Books\n3. Register Member\n4. Show Members\n";
        cout << "5. Borrow Book\n6. Return Book\n7. Show Borrow History\n8. Show Return History\n9. Exit\n";
        cout << "\nEnter Your Choice: ";
        
        cin >> choice;

        if(cin.fail()) {
            cout << "\nInvalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch(choice)
        {
            case 1: addBook(); break;
            case 2: showBooks(); break;
            case 3: registerMember(); break;
            case 4: showMembers(); break;
            case 5: borrowBook(); break;
            case 6: returnBook(); break;
            case 7: showBorrowHistory(); break;
            case 8: showReturnHistory(); break;
            case 9: cout << "\nProgram Ended!\n"; break;
            default: cout << "\nInvalid Choice Selection!\n";
        }

    } while(choice != 9);

    return 0;
}