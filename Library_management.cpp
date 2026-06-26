#include<iostream>
#include<fstream>
#include<vector>
#include<string>

using namespace std;

class Book
{
public:
    int id;
    string title;
    string author;
    int totalCopies;
    int availableCopies;
};

class Issue
{
public:
    int bookId;
    string studentName;
    string usn;
};

vector<Book> books;
vector<Issue> issues;

void saveBooks()
{
    ofstream fout("books.txt");

    for(int i=0;i<books.size();i++)
    {
        fout << books[i].id << endl;
        fout << books[i].title << endl;
        fout << books[i].author << endl;
        fout << books[i].totalCopies << endl;
        fout << books[i].availableCopies << endl;
    }

    fout.close();
}

void loadBooks()
{
    books.clear();

    ifstream fin("books.txt");

    if(!fin)
        return;

    Book b;

    while(true)
    {
        if(!(fin >> b.id))
            break;

        fin.ignore(1000,'\n');

        getline(fin,b.title);
        getline(fin,b.author);

        if(!(fin >> b.totalCopies))
            break;

        if(!(fin >> b.availableCopies))
            break;

        fin.ignore(1000,'\n');

        if(b.title == "" || b.author == "")
            continue;

        books.push_back(b);
    }

    fin.close();
}

void saveIssues()
{
    ofstream fout("issues.txt");

    for(int i=0;i<issues.size();i++)
    {
        fout << issues[i].bookId << endl;
        fout << issues[i].studentName << endl;
        fout << issues[i].usn << endl;
    }

    fout.close();
}

void loadIssues()
{
    issues.clear();

    ifstream fin("issues.txt");

    if(!fin)
        return;

    Issue in;

    while(true)
    {
        if(!(fin >> in.bookId))
            break;

        fin.ignore(1000,'\n');

        getline(fin,in.studentName);
        getline(fin,in.usn);

        if(in.studentName == "" || in.usn == "")
            continue;

        issues.push_back(in);
    }

    fin.close();
}

void addBook()
{
    Book b;

    cout << "\nEnter Book ID: ";

    if(!(cin >> b.id))
    {
        cout << "\nERROR: Book ID must contain numbers only.\n";
        cin.clear();
        cin.ignore(1000,'\n');
        return;
    }

    for(int i=0;i<books.size();i++)
    {
        if(books[i].id == b.id)
        {
            cout << "\nERROR: Book ID already exists.\n";
            return;
        }
    }

    cin.ignore(1000,'\n');

    cout << "Enter Title: ";
    getline(cin,b.title);

    if(b.title == "")
    {
        cout << "\nERROR: Title cannot be empty.\n";
        return;
    }

    cout << "Enter Author: ";
    getline(cin,b.author);

    if(b.author == "")
    {
        cout << "\nERROR: Author cannot be empty.\n";
        return;
    }

    cout << "Enter Number of Copies: ";

    if(!(cin >> b.totalCopies))
    {
        cout << "\nERROR: Copies must be numeric.\n";
        cin.clear();
        cin.ignore(1000,'\n');
        return;
    }

    if(b.totalCopies <= 0)
    {
        cout << "\nERROR: Copies must be greater than 0.\n";
        return;
    }

    b.availableCopies = b.totalCopies;

    books.push_back(b);

    saveBooks();

    cout << "\nBook Added Successfully.\n";
}

void displayBooks()
{
    if(books.size() == 0)
    {
        cout << "\nNo books available.\n";
        return;
    }

    cout << "\n-------- BOOK LIST --------\n";

    for(int i=0;i<books.size();i++)
    {
        cout << "\nBook ID : " << books[i].id;
        cout << "\nTitle : " << books[i].title;
        cout << "\nAuthor : " << books[i].author;
        cout << "\nAvailable : "
             << books[i].availableCopies
             << "/"
             << books[i].totalCopies;
        cout << "\n---------------------------\n";
    }
}

void searchBook()
{
    int id;

    cout << "\nEnter Book ID: ";

    if(!(cin >> id))
    {
        cout << "\nERROR: Invalid Book ID.\n";
        cin.clear();
        cin.ignore(1000,'\n');
        return;
    }

    for(int i=0;i<books.size();i++)
    {
        if(books[i].id == id)
        {
            cout << "\nBook Found\n";
            cout << "Title : " << books[i].title << endl;
            cout << "Author : " << books[i].author << endl;
            cout << "Available : "
                 << books[i].availableCopies
                 << endl;
            return;
        }
    }

    cout << "\nBook not found.\n";
}

void issueBook()
{
    int id;

    cout << "\nEnter Book ID: ";

    if(!(cin >> id))
    {
        cout << "\nERROR: Invalid Book ID.\n";
        cin.clear();
        cin.ignore(1000,'\n');
        return;
    }

    for(int i=0;i<books.size();i++)
    {
        if(books[i].id == id)
        {
            if(books[i].availableCopies == 0)
            {
                cout << "\nNo copies available.\n";
                return;
            }

            Issue in;

            cin.ignore(1000,'\n');

            cout << "Student Name: ";
            getline(cin,in.studentName);

            if(in.studentName == "")
            {
                cout << "\nERROR: Student name cannot be empty.\n";
                return;
            }

            cout << "USN: ";
            getline(cin,in.usn);

            if(in.usn == "")
            {
                cout << "\nERROR: USN cannot be empty.\n";
                return;
            }

            in.bookId = id;

            issues.push_back(in);

            books[i].availableCopies--;

            saveBooks();
            saveIssues();

            cout << "\nBook Issued Successfully.\n";
            return;
        }
    }

    cout << "\nBook ID not found.\n";
}

void returnBook()
{
    int id;
    string usn;

    cout << "\nEnter Book ID: ";

    if(!(cin >> id))
    {
        cout << "\nERROR: Invalid Book ID.\n";
        cin.clear();
        cin.ignore(1000,'\n');
        return;
    }

    cin.ignore(1000,'\n');

    cout << "Enter USN: ";
    getline(cin,usn);

    for(int i=0;i<issues.size();i++)
    {
        if(issues[i].bookId == id &&
           issues[i].usn == usn)
        {
            for(int j=0;j<books.size();j++)
            {
                if(books[j].id == id)
                {
                    books[j].availableCopies++;
                    break;
                }
            }

            issues.erase(issues.begin()+i);

            saveBooks();
            saveIssues();

            cout << "\nBook Returned Successfully.\n";
            return;
        }
    }

    cout << "\nNo matching issue record found.\n";
}

void displayIssuedBooks()
{
    if(issues.size() == 0)
    {
        cout << "\nNo books issued.\n";
        return;
    }

    cout << "\n------ ISSUED BOOKS ------\n";

    for(int i=0;i<issues.size();i++)
    {
        cout << "\nBook ID : " << issues[i].bookId;
        cout << "\nStudent : " << issues[i].studentName;
        cout << "\nUSN : " << issues[i].usn;
        cout << "\n--------------------------\n";
    }
}

void deleteBook()
{
    int id;

    cout << "\nEnter Book ID: ";

    if(!(cin >> id))
    {
        cout << "\nERROR: Invalid Book ID.\n";
        cin.clear();
        cin.ignore(1000,'\n');
        return;
    }

    for(int i=0;i<books.size();i++)
    {
        if(books[i].id == id)
        {
            books.erase(books.begin()+i);
            saveBooks();

            cout << "\nBook Deleted Successfully.\n";
            return;
        }
    }

    cout << "\nBook not found.\n";
}

int main()
{
    loadBooks();
    loadIssues();

    int choice;

    do
    {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Display Issued Books\n";
        cout << "7. Delete Book\n";
        cout << "8. Exit\n";

        cout << "Enter Choice: ";

        if(!(cin >> choice))
        {
            cout << "\nERROR: Please enter numbers only.\n";
            cin.clear();
            cin.ignore(1000,'\n');
            continue;
        }

        switch(choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                displayIssuedBooks();
                break;

            case 7:
                deleteBook();
                break;

            case 8:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice.\n";
        }

    } while(choice != 8);

    return 0;
}
