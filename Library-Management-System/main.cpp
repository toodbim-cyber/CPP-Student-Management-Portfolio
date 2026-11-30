
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

// ==========================================
//                  BOOK CLASS
// ==========================================

class Book
{
private:
    int id;
    string title;
    string author;
    bool borrowed;

public:

    Book()
    {
        id = 0;
        title = "";
        author = "";
        borrowed = false;
    }

    Book(int id, string title, string author, bool borrowed = false)
    {
        this->id = id;
        this->title = title;
        this->author = author;
        this->borrowed = borrowed;
    }

    int getID() const
    {
        return id;
    }

    string getTitle() const
    {
        return title;
    }

    string getAuthor() const
    {
        return author;
    }

    bool isBorrowed() const
    {
        return borrowed;
    }

    void setTitle(string title)
    {
        this->title = title;
    }

    void setAuthor(string author)
    {
        this->author = author;
    }

    void setBorrowed(bool status)
    {
        borrowed = status;
    }

    void display() const
    {
        cout << "\n--------------------------------------\n";
        cout << "Book ID : " << id << endl;
        cout << "Title   : " << title << endl;
        cout << "Author  : " << author << endl;

        cout << "Status  : ";

        if (borrowed)
            cout << "Borrowed\n";
        else
            cout << "Available\n";

        cout << "--------------------------------------\n";
    }
};


// ==========================================
//                LIBRARY CLASS
// ==========================================

class Library
{
private:

    vector<Book> books;

    string filename;

    // Find book by ID
    int findBookIndex(int id) const
    {
        for (int i = 0; i < (int)books.size(); i++)
        {
            if (books[i].getID() == id)
                return i;
        }

        return -1;
    }

    // Save data to file
    void saveToFile() const
    {
        ofstream file(filename);

        if (!file.is_open())
        {
            cout << "\nError: Cannot save data!\n";
            return;
        }

        for (const Book& book : books)
        {
            file << book.getID() << " "
                << quoted(book.getTitle()) << " "
                << quoted(book.getAuthor()) << " "
                << book.isBorrowed() << endl;
        }

        file.close();
    }

    // Load data from file
    void loadFromFile()
    {
        ifstream file(filename);

        if (!file.is_open())
            return;

        books.clear();

        int id;
        string title;
        string author;
        bool borrowed;

        while (file >> id >> quoted(title)
            >> quoted(author) >> borrowed)
        {
            if (id > 0 &&
                !title.empty() &&
                !author.empty() &&
                findBookIndex(id) == -1)
            {
                books.emplace_back(
                    id, title, author, borrowed
                );
            }
        }

        file.close();
    }

    // Validate non-empty text
    bool validText(const string& text) const
    {
        return text.find_first_not_of(" \t\r\n") != string::npos;
    }

    // Read positive integer
    int readID()
    {
        int id;

        if (!(cin >> id))
        {
            cout << "\nInvalid input! Enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            return -1;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (id <= 0)
        {
            cout << "\nID must be greater than zero!\n";
            return -1;
        }

        return id;
    }

    // Convert string to lowercase
    string toLower(string text) const
    {
        transform(
            text.begin(),
            text.end(),
            text.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(tolower(c));
            }
        );

        return text;
    }

public:

    // Constructor
    Library(string filename = "books.txt")
    {
        this->filename = filename;

        loadFromFile();
    }

    // ======================================
    //              ADD BOOK
    // ======================================

    void addBook()
    {
        cout << "\n========== ADD NEW BOOK ==========\n";

        cout << "Enter Book ID: ";

        int id = readID();

        if (id == -1)
            return;

        if (findBookIndex(id) != -1)
        {
            cout << "\nError: ID already exists!\n";
            return;
        }

        string title;
        string author;

        cout << "Enter Book Title: ";
        getline(cin, title);

        if (!validText(title))
        {
            cout << "\nTitle cannot be empty!\n";
            return;
        }

        cout << "Enter Author Name: ";
        getline(cin, author);

        if (!validText(author))
        {
            cout << "\nAuthor cannot be empty!\n";
            return;
        }

        books.emplace_back(id, title, author);

        saveToFile();

        cout << "\nBook added successfully!\n";
    }

    // ======================================
    //              EDIT BOOK
    // ======================================

    void editBook()
    {
        cout << "\n========== EDIT BOOK ==========\n";

        cout << "Enter Book ID: ";

        int id = readID();

        if (id == -1)
            return;

        int index = findBookIndex(id);

        if (index == -1)
        {
            cout << "\nBook not found!\n";
            return;
        }

        books[index].display();

        string title;
        string author;

        cout << "\nEnter New Title: ";
        getline(cin, title);

        if (!validText(title))
        {
            cout << "\nInvalid title!\n";
            return;
        }

        cout << "Enter New Author: ";
        getline(cin, author);

        if (!validText(author))
        {
            cout << "\nInvalid author!\n";
            return;
        }

        books[index].setTitle(title);
        books[index].setAuthor(author);

        saveToFile();

        cout << "\nBook updated successfully!\n";
    }

    // ======================================
    //              DELETE BOOK
    // ======================================

    void deleteBook()
    {
        cout << "\n========== DELETE BOOK ==========\n";

        cout << "Enter Book ID: ";

        int id = readID();

        if (id == -1)
            return;

        int index = findBookIndex(id);

        if (index == -1)
        {
            cout << "\nBook not found!\n";
            return;
        }

        books[index].display();

        char confirm;

        cout << "\nAre you sure? (Y/N): ";
        cin >> confirm;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (confirm == 'Y' || confirm == 'y')
        {
            books.erase(books.begin() + index);

            saveToFile();

            cout << "\nBook deleted successfully!\n";
        }
        else
        {
            cout << "\nDelete cancelled!\n";
        }
    }

    // ======================================
    //           DISPLAY ALL BOOKS
    // ======================================

    void displayAllBooks() const
    {
        cout << "\n========== ALL BOOKS ==========\n";

        if (books.empty())
        {
            cout << "\nNo books found!\n";
            return;
        }

        for (const Book& book : books)
        {
            book.display();
        }

        cout << "\nTotal Books: " << books.size() << endl;
    }

    // ======================================
    //           SEARCH BY ID
    // ======================================

    void searchByID() const
    {
        cout << "\n========== SEARCH BY ID ==========\n";

        int id;

        cout << "Enter Book ID: ";

        if (!(cin >> id))
        {
            cout << "\nInvalid input!\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            return;
        }

        int index = findBookIndex(id);

        if (index == -1)
        {
            cout << "\nBook not found!\n";
        }
        else
        {
            cout << "\nBook found:\n";

            books[index].display();
        }
    }

    // ======================================
    //           SEARCH BY TITLE
    // ======================================

    void searchByTitle() const
    {
        cout << "\n========== SEARCH BY TITLE ==========\n";

        string title;

        cout << "Enter Book Title: ";

        getline(cin >> ws, title);

        if (!validText(title))
        {
            cout << "\nInvalid title!\n";
            return;
        }

        bool found = false;

        string search = toLower(title);

        for (const Book& book : books)
        {
            if (toLower(book.getTitle()).find(search) != string::npos)
            {
                book.display();

                found = true;
            }
        }

        if (!found)
        {
            cout << "\nNo matching books found!\n";
        }
    }

    // ======================================
    //              BORROW BOOK
    // ======================================

    void borrowBook()
    {
        cout << "\n========== BORROW BOOK ==========\n";

        cout << "Enter Book ID: ";

        int id = readID();

        if (id == -1)
            return;

        int index = findBookIndex(id);

        if (index == -1)
        {
            cout << "\nBook not found!\n";
            return;
        }

        if (books[index].isBorrowed())
        {
            cout << "\nThis book is already borrowed!\n";
            return;
        }

        books[index].setBorrowed(true);

        saveToFile();

        cout << "\nBook borrowed successfully!\n";
    }

    // ======================================
    //              RETURN BOOK
    // ======================================

    void returnBook()
    {
        cout << "\n========== RETURN BOOK ==========\n";

        cout << "Enter Book ID: ";

        int id = readID();

        if (id == -1)
            return;

        int index = findBookIndex(id);

        if (index == -1)
        {
            cout << "\nBook not found!\n";
            return;
        }

        if (!books[index].isBorrowed())
        {
            cout << "\nThis book is already available!\n";
            return;
        }

        books[index].setBorrowed(false);

        saveToFile();

        cout << "\nBook returned successfully!\n";
    }

    // ======================================
    //           CHECK BOOK STATUS
    // ======================================

    void checkBookStatus() const
    {
        cout << "\n========== BOOK STATUS ==========\n";

        int id;

        cout << "Enter Book ID: ";

        if (!(cin >> id))
        {
            cout << "\nInvalid input!\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            return;
        }

        int index = findBookIndex(id);

        if (index == -1)
        {
            cout << "\nBook not found!\n";
            return;
        }

        books[index].display();
    }

    // ======================================
    //         AVAILABLE BOOKS REPORT
    // ======================================

    void displayAvailableBooks() const
    {
        cout << "\n========== AVAILABLE BOOKS ==========\n";

        int count = 0;

        for (const Book& book : books)
        {
            if (!book.isBorrowed())
            {
                book.display();
                count++;
            }
        }

        cout << "\nAvailable Books: " << count << endl;
    }

    // ======================================
    //         BORROWED BOOKS REPORT
    // ======================================

    void displayBorrowedBooks() const
    {
        cout << "\n========== BORROWED BOOKS ==========\n";

        int count = 0;

        for (const Book& book : books)
        {
            if (book.isBorrowed())
            {
                book.display();
                count++;
            }
        }

        cout << "\nBorrowed Books: " << count << endl;
    }

    // ======================================
    //           LIBRARY STATISTICS
    // ======================================

    void displayStatistics() const
    {
        int total = books.size();

        int borrowed = 0;

        int available = 0;

        for (const Book& book : books)
        {
            if (book.isBorrowed())
                borrowed++;
            else
                available++;
        }

        cout << "\n";
        cout << "====================================\n";
        cout << "       LIBRARY STATISTICS           \n";
        cout << "====================================\n";

        cout << "Total Books     : " << total << endl;

        cout << "Borrowed Books  : " << borrowed << endl;

        cout << "Available Books : " << available << endl;

        cout << "====================================\n";
    }

    // ======================================
    //            SORT BY TITLE
    // ======================================

    void sortByTitle()
    {
        sort(
            books.begin(),
            books.end(),

            [this](const Book& a, const Book& b)
            {
                return toLower(a.getTitle()) <
                    toLower(b.getTitle());
            }
        );

        saveToFile();

        cout << "\nBooks sorted by title!\n";

        displayAllBooks();
    }

    // ======================================
    //            SORT BY AUTHOR
    // ======================================

    void sortByAuthor()
    {
        sort(
            books.begin(),
            books.end(),

            [this](const Book& a, const Book& b)
            {
                return toLower(a.getAuthor()) <
                    toLower(b.getAuthor());
            }
        );

        saveToFile();

        cout << "\nBooks sorted by author!\n";

        displayAllBooks();
    }

};


// ==========================================
//                MAIN MENU
// ==========================================

void displayMenu()
{
    cout << "\n";
    cout << "============================================\n";
    cout << "       LIBRARY MANAGEMENT SYSTEM            \n";
    cout << "============================================\n";

    cout << " 1. Add New Book\n";
    cout << " 2. Edit Book\n";
    cout << " 3. Delete Book\n";
    cout << " 4. Display All Books\n";

    cout << "--------------------------------------------\n";

    cout << " 5. Search Book By ID\n";
    cout << " 6. Search Book By Title\n";

    cout << "--------------------------------------------\n";

    cout << " 7. Borrow Book\n";
    cout << " 8. Return Book\n";
    cout << " 9. Check Book Status\n";

    cout << "--------------------------------------------\n";

    cout << "10. Display Available Books\n";
    cout << "11. Display Borrowed Books\n";
    cout << "12. Library Statistics\n";

    cout << "--------------------------------------------\n";

    cout << "13. Sort Books By Title\n";
    cout << "14. Sort Books By Author\n";

    cout << "--------------------------------------------\n";

    cout << " 0. Exit\n";

    cout << "============================================\n";

    cout << "Enter Your Choice: ";
}


// ==========================================
//                  MAIN
// ==========================================

int main()
{
    Library library("books.txt");

    int choice;

    cout << "\n";
    cout << "============================================\n";
    cout << "   WELCOME TO LIBRARY MANAGEMENT SYSTEM     \n";
    cout << "============================================\n";

    cout << "\nData loaded successfully!\n";

    do
    {
        displayMenu();

        if (!(cin >> choice))
        {
            cout << "\nInvalid input! Please enter a number.\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            continue;
        }

        switch (choice)
        {
        case 1:
            library.addBook();
            break;

        case 2:
            library.editBook();
            break;

        case 3:
            library.deleteBook();
            break;

        case 4:
            library.displayAllBooks();
            break;

        case 5:
            library.searchByID();
            break;

        case 6:
            library.searchByTitle();
            break;

        case 7:
            library.borrowBook();
            break;

        case 8:
            library.returnBook();
            break;

        case 9:
            library.checkBookStatus();
            break;

        case 10:
            library.displayAvailableBooks();
            break;

        case 11:
            library.displayBorrowedBooks();
            break;

        case 12:
            library.displayStatistics();
            break;

        case 13:
            library.sortByTitle();
            break;

        case 14:
            library.sortByAuthor();
            break;

        case 0:
            cout << "\n============================================\n";
            cout << " Thank you for using our Library System!\n";
            cout << " Goodbye!\n";
            cout << "============================================\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
