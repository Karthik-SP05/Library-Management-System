#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <ctime>
#include "Book.cpp"
#include <unordered_map>
using namespace std;

// ===== Forward Declaration (Fixes Circular Dependency) ===== //
class Library;  // Now `Library` can be used in `Student`

// ===== BookRecord Structure ===== //
struct BookRecord {
    string bookID;
    int daysBorrowed;
    time_t borrowTimestamp;
};

struct ReservedBook {
    string bookID;       // ISBN of the reserved book
    string userid;       // User who reserved the book
    string userType;     // "Student" or "Faculty"
    time_t timeReserved; // imestamp of when the book was reserved

    // Constructor for easy initialization
    ReservedBook(string bID, string uID, string uType, time_t tReserved)
        : bookID(bID), userid(uID), userType(uType), timeReserved(tReserved) {}
};

// ===== Account Class ===== //
class Account {
public:
    vector<BookRecord> borrowedBooks;
    vector<BookRecord> overdueBooks;
    vector<BookRecord> reservedBooks;
    vector<string> booksHistory;
    bool overdue;
    int numBorrowedBooks;
    int numReservedBooks;

    Account(vector<pair<string, time_t>> borrowedData,vector<pair<string, time_t>> reservedData, vector<string> historyBooks, time_t currentTime, string userType);
    void updateOverdueStatusAndFine(time_t currentTime, int& fine); //used by stdent class to ensure that the account database of a student is
    //as up to date as possible while the borrow or return operation is performed

    void updateOverdueStatus(time_t currentTime); // used by faculty class to ensure that the account database of a faculty is
    //as up to date as possible while the borrow or return operation is performed

};

// ===== User Base Class ===== //
class User {
protected:
    string userid;
    string password;

public:
    User(string id, string pass) : userid(id), password(pass) {}

    string getUserID() { return userid; }
    string getPassword() { return password; }
    virtual void borrowBook(string bookTitle, Library& library, time_t borrowTime) = 0;
    virtual void returnBook(string bookISBN, Library& library, time_t returnTime) = 0;
    virtual void reserveBook(string bookTitle, Library& library, time_t reserveTime) = 0; //books can be reserved by users to read within library premises
    virtual void viewBorrowedBooks(time_t currentTime, Library& library) = 0;
    virtual void showBooksHistory(time_t currentTime, Library& library) = 0;
};
// ===== Librarian Class ===== //
class Librarian : public User {
    
    public:
        Librarian(string id, string pass);

        //library and currentTime are passed as input to run the functions
        //that keep the database up to date, this can be achieved in the main code also
    
        void borrowBook(string, Library&, time_t) override {}
        void returnBook(string, Library&, time_t) override {}
        void reserveBook(string, Library&, time_t) override {}
        void viewBorrowedBooks(time_t currentTime, Library& library) override{}
        void showBooksHistory(time_t currentTime, Library& library) override{}
        void removeBook(string bookid, Library& library, time_t currentTime);
        void removeUser(string userid, Library& library, time_t currentTime);
        void addBook(Library& library, time_t currentTime);
        void addUser(Library& library, time_t currentTime);
        void viewUserBorrowedBooks(string userid, Library& library, time_t currentTime);
        void viewUserOverdueBooks(string userid, Library& library, time_t currentTime);
        void checkBookStatusByBookID(string bookid, Library& library, time_t currentTime); 
    };

// ===== Student Class ===== //

class Student : public User {
private:
    Account account;

public:
    int fine;
    Student(string id, string pass, vector<pair<string, time_t>> borrowedData, vector<pair<string, time_t>> reservedData, vector<string> historyBooks, time_t currentTime);

    Account& getAccount();

    //library and currentTime are passed as input to run the functions
    //that keep the database up to date, this can be achieved in the main code also

    void borrowBook(string bookTitle, Library& library, time_t borrowTime)override;
    void returnBook(string bookid, Library& library, time_t returnTime) override;
    void reserveBook(string bookTitle, Library& library, time_t reserveTime)override;
    void viewBorrowedBooks(time_t currentTime, Library& library) override;
    void showOverdueBooksWithFine(time_t currentTime, Library& library);
    void showBooksHistory(time_t currentTime, Library& library) override;
    void showFine(time_t currentTime, Library& library);
};

// ===== Faculty Class ===== //

class Faculty : public User {
    private:
        Account account;  // Stores borrowed books

    //library and currentTime are passed as input to run the functions
    //that keep the database up to date, this can be achieved in the main code also

    public:
        Faculty(string id, string pass, vector<pair<string, time_t>> borrowedData, vector<pair<string, time_t>> reservedData, vector<string> historyBooks, time_t currentTime);
    
        Account& getAccount();
    
        void borrowBook(string bookTitle, Library& library, time_t borrowTime)override;
        void returnBook(string bookid, Library& library, time_t returnTime) override;
        void reserveBook(string bookTitle, Library& library, time_t reserveTime)override;
        void viewBorrowedBooks(time_t currentTime, Library& library) override;
        void showOverdueBooks(time_t currentTime, Library& library);
        void showBooksHistory(time_t currentTime, Library& library) override;
    };
// ===== Library Class ===== //

class Library {
public:
    vector<Book> books;
    vector<Student> students;
    vector<Faculty> facultyMembers;
    vector<Librarian> librarians;
    vector<ReservedBook> reserved; 

    Library(const string& booksFile, const string& studentsFile, const string& facultyFile, const string& librarianFile, const string&studentHistoryFile, const string& facultyHistoryFile);
    void loadBooksFromCSV(const string& booksFile);
    void loadStudentsFromCSV(const string& studentFile, const string& studentHistoryFile);
    void loadFacultyFromCSV(const string& facultyFile, const string& facultyHistoryFile);
    void loadLibrarianFromCSV(const string& librarianFile);
    void updateReservedBooks(time_t currentTime); // to automatically change the status of reserved books to vaialbale if reserve for more than 10 days

    Student* findStudentByID(string userid);
    Faculty* findFacultyByID(string userid);
    Librarian* findLibrarianByID(string userid);
};

// ===== Function Definitions for Account Class ===== //

Account::Account(vector<pair<string, time_t>> borrowedData, vector<pair<string, time_t>> reservedData, vector<string> historyBooks, time_t currentTime, string userType) {
    overdue = false;
    numBorrowedBooks = 0;
    numReservedBooks = 0;

    for (auto& data : borrowedData) {
        string bookID = data.first;
        time_t borrowedTime = data.second;
        int daysBorrowed = (currentTime - borrowedTime) / (60 * 60 * 24);

        borrowedBooks.push_back({bookID, daysBorrowed, borrowedTime});
        numBorrowedBooks++;
        if(userType == "Student"){
            if (daysBorrowed > 15) {
                overdueBooks.push_back({bookID, daysBorrowed - 15, borrowedTime});
                overdue = true;
            }
        }
        else if(userType == "faculty"){
            if (daysBorrowed > 30) {
                overdueBooks.push_back({bookID, daysBorrowed - 30, borrowedTime});
                if(daysBorrowed > 60)overdue = true;
            }
            
        }
    }
    for (auto& data : reservedData) {
        string bookID = data.first;
        time_t reservedTime = data.second;
        int daysReserved = (currentTime - reservedTime) / (60 * 60 * 24);
        numReservedBooks++;
        reservedBooks.push_back({bookID, daysReserved, reservedTime});
    }
    for (auto& data : historyBooks) {
        string bookID = data;
        booksHistory.push_back(bookID);
    }
}

void Account::updateOverdueStatusAndFine(time_t currentTime, int& fine) {
    overdueBooks.clear();
    fine = 0;
    overdue = false;

    for (auto& record : borrowedBooks) {
        int daysBorrowed = (currentTime - record.borrowTimestamp) / (60 * 60 * 24);
        record.daysBorrowed = daysBorrowed;

        if (daysBorrowed > 15) {
            int overdueDays = daysBorrowed - 15;
            overdueBooks.push_back({record.bookID, overdueDays, record.borrowTimestamp});
            fine += overdueDays * 10; // ₹10 per overdue day
            overdue = true;
        }
    }
}

void Account::updateOverdueStatus(time_t currentTime) {
    overdueBooks.clear();
    overdue = false;  

    for (auto& record : borrowedBooks) {
        int daysBorrowed = (currentTime - record.borrowTimestamp) / (60 * 60 * 24);
        record.daysBorrowed = daysBorrowed;  //  Update borrow duration

        if (daysBorrowed > 30) {
            overdueBooks.push_back({record.bookID, daysBorrowed - 30, record.borrowTimestamp});
            if(daysBorrowed > 60) overdue = true;
        }
    }
}
// ===== Function Definitions for Librarian Class ===== //

Librarian::Librarian(string id, string pass) : User(id, pass) {}

void Librarian::removeBook(string bookid, Library& library, time_t currentTime) {
    library.updateReservedBooks(currentTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up
    for (auto it = library.books.begin(); it != library.books.end(); ++it) {
        if (it->getbookid() == bookid) {
            string status = it->getStatus();
            if (status == "Available") {
                library.books.erase(it);
                cout << "✅ Book with Book ID " << bookid << " has been removed from the library.\n";
                return;
            } else {
                cout << "❌ Cannot remove book. The book is currently " << status << ".\n";
                return;
            }
        }
    }

    cout << "❌ Book with Book ID " << bookid << " not found in the library.\n";
}

void Librarian::removeUser(string userid, Library& library, time_t currentTime) {
    // ✅ Search for the user in students
    // makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up
    for (auto it = library.students.begin(); it != library.students.end(); ++it) {
        if (it->getUserID() == userid) {
            // ✅ Release borrowed and reserved books
            library.updateReservedBooks(currentTime);
            it->getAccount().updateOverdueStatusAndFine(currentTime, it->fine);
            for (const auto& bookRecord : it->getAccount().borrowedBooks) {
                for (auto& book : library.books) {
                    if (book.getbookid() == bookRecord.bookID) {
                        book.setStatus("Available");
                    }
                }
            }
            for (const auto& resBook : it->getAccount().reservedBooks) {
                for (auto& book : library.books) {
                    if (book.getbookid() == resBook.bookID) {
                        book.setStatus("Available");
                    }
                }
            }

            //  Clear user records before removal
            it->getAccount().borrowedBooks.clear();
            it->getAccount().overdueBooks.clear();
            it->getAccount().reservedBooks.clear();

            //  Remove user from library
            library.students.erase(it);
            cout << "✅ Student with ID " << userid << " has been removed.\n";
            return;
        }
    }

    //  Search for the user in faculty
    for (auto it = library.facultyMembers.begin(); it != library.facultyMembers.end(); ++it) {
        if (it->getUserID() == userid) {
            // ✅ Release borrowed and reserved books
            library.updateReservedBooks(currentTime);
            it->getAccount().updateOverdueStatus(currentTime);
            for (const auto& bookRecord : it->getAccount().borrowedBooks) {
                for (auto& book : library.books) {
                    if (book.getbookid() == bookRecord.bookID) {
                        book.setStatus("Available");
                    }
                }
            }
            for (const auto& resBook : it->getAccount().reservedBooks) {
                for (auto& book : library.books) {
                    if (book.getbookid() == resBook.bookID) {
                        book.setStatus("Available");
                    }
                }
            }

            //  Clear user records before removal
            it->getAccount().borrowedBooks.clear();
            it->getAccount().overdueBooks.clear();
            it->getAccount().reservedBooks.clear();

            // Remove user from library
            library.facultyMembers.erase(it);
            cout << "✅ Faculty with ID " << userid << " has been removed.\n";
            return;
        }
    }

    // ❌ User ID not found
    cout << "❌ No user found with ID: " << userid << "\n";
}

void Librarian::addBook(Library& library, time_t currentTime) {
    library.updateReservedBooks(currentTime);
    string title, author, publisher,year, isbn, BOOKID, status = "Available";
    cout << "\n📌 Enter Book Details\n";
    cout << "Title: ";
    cin.ignore();
    getline(cin, title);
    cout << "Author: ";
    getline(cin, author);
    cout << "Publisher: ";
    getline(cin, publisher);
    cout << "Year of Publication: ";
    cin >> year;
    cout << "ISBN: ";
    cin >> isbn;
    cout << "Book ID: ";
    cin >> BOOKID;

    // ✅ Check if Book ID already exists
    for (auto& book : library.books) {
        if (book.getbookid() == BOOKID) {
            cout << "❌ Error: A book with this Book ID already exists.\n";
            return;
        }
    }

    // ✅ Add new book to the library
    library.books.push_back(Book(title, author, publisher, year, isbn, BOOKID, status));
    cout << "✅ Book added successfully!\n";
}

void Librarian::addUser(Library& library, time_t currentTime) {
    library.updateReservedBooks(currentTime);
    int userType;
    string userID, password;
    cout << "\n📌 Select User Type:\n";
    cout << "1. Student\n";
    cout << "2. Faculty\n";
    cout << "Enter choice: ";
    cin >> userType;

    if (userType != 1 && userType != 2) {
        cout << "❌ Invalid choice. Please select 1 for Student or 2 for Faculty.\n";
        return;
    }

    cout << "Enter New User ID: ";
    cin >> userID;

    // ✅ Check if User ID is already taken
    for (auto& student : library.students) {
        if (student.getUserID() == userID) {
            cout << "❌ Error: User ID already exists as a Student.\n";
            return;
        }
    }
    for (auto& faculty : library.facultyMembers) {
        if (faculty.getUserID() == userID) {
            cout << "❌ Error: User ID already exists as a Faculty.\n";
            return;
        }
    }

    cout << "Enter Password: ";
    cin >> password;

    if (userType == 1) {
        // ✅ Create a new Student and add to the vector
        library.students.push_back(Student(userID, password, {}, {}, {}, time(0)));
        cout << "✅ Student added successfully!\n";
    } 
    else if (userType == 2) {
        // ✅ Create a new Faculty and add to the vector
        library.facultyMembers.push_back(Faculty(userID, password, {}, {}, {}, time(0)));
        cout << "✅ Faculty added successfully!\n";
    }
}


void Librarian::viewUserBorrowedBooks(string userid, Library& library, time_t currentTime) {
    library.updateReservedBooks(currentTime);
    // ✅ Search for the user in students
    for (auto& student : library.students) {
        if (student.getUserID() == userid) {
            student.getAccount().updateOverdueStatusAndFine(currentTime, student.fine);
            cout << "\n📚 Borrowed Books for Student ID: " << userid << "\n";
            if (student.getAccount().borrowedBooks.empty()) {
                cout << "✅ No books borrowed.\n";
                return;
            }
            for (const auto& bookRecord : student.getAccount().borrowedBooks) {
                cout<<bookRecord.bookID <<"borrowed for" << bookRecord.daysBorrowed<<"\n";
            }
            return;
        }
    }

    // ✅ Search for the user in faculty
    for (auto& faculty : library.facultyMembers) {
        if (faculty.getUserID() == userid) {
            faculty.getAccount().updateOverdueStatus(currentTime);
            cout << "\n📚 Borrowed Books for Faculty ID: " << userid << "\n";
            if (faculty.getAccount().borrowedBooks.empty()) {
                cout << "✅ No books borrowed.\n";
                return;
            }
            for (const auto& bookRecord : faculty.getAccount().borrowedBooks) {
                cout<<bookRecord.bookID <<"borrowed for" << bookRecord.daysBorrowed<<"\n";
            }
            return;
        }
    }

    // ❌ User ID not found
    cout << "❌ No user found with ID: " << userid << "\n";
}

void Librarian::viewUserOverdueBooks(string userid, Library& library, time_t currentTime) {
    library.updateReservedBooks(currentTime);
    // ✅ Search for the user in students
    for (auto& student : library.students) {
        if (student.getUserID() == userid) {
            student.getAccount().updateOverdueStatusAndFine(currentTime, student.fine);
            cout << "\n📚 Overdue Books for Student ID: " << userid << "\n";
            if (student.getAccount().overdueBooks.empty()) {
                cout << "✅ No books overdue.\n";
                return;
            }
            for (const auto& bookRecord : student.getAccount().overdueBooks) {
                cout<<bookRecord.bookID <<"overdue by" << bookRecord.daysBorrowed<<"\n";
            }
            return;
        }
    }

    // ✅ Search for the user in faculty
    for (auto& faculty : library.facultyMembers) {
        if (faculty.getUserID() == userid) {
            faculty.getAccount().updateOverdueStatus(currentTime);
            cout << "\n📚 Overdue Books for Faculty ID: " << userid << "\n";
            if (faculty.getAccount().overdueBooks.empty()) {
                cout << "✅ No books overdue.\n";
                return;
            }
            for (const auto& bookRecord : faculty.getAccount().overdueBooks) {
                cout<<bookRecord.bookID <<"overdue by" << bookRecord.daysBorrowed<<"\n";
            }
            return;
        }
    }

    // ❌ User ID not found
    cout << "❌ No user found with ID: " << userid << "\n";
}

void Librarian::checkBookStatusByBookID(string bookID, Library& library, time_t currentTime) {
    library.updateReservedBooks(currentTime);
    // ✅ Search for the book in the library's books collection
    for (auto& book : library.books) {
        if (book.getbookid() == bookID) {
            string status = book.getStatus();
            cout << "\n📖 Book Status for Book ID: " << bookID << "\n";
            cout << "🔹 Title: " << book.getTitle() << "\n";
            cout << "📌 Status: " << status << "\n";

            // ✅ If the book is available, return immediately
            if (status == "Available") {
                cout << "✅ The book is currently available.\n";
                return;
            }

            // ✅ If the book is borrowed, search for the borrower
            if (status == "Borrowed") {
                for (auto& student : library.students) {
                    for (auto& record : student.getAccount().borrowedBooks) {
                        if (record.bookID == bookID) {
                            cout << "👤 Borrowed by Student ID: " << student.getUserID() <<"\n";
                            return;
                        }
                    }
                }

                for (auto& faculty : library.facultyMembers) {
                    for (auto& record : faculty.getAccount().borrowedBooks) {
                        if (record.bookID == bookID) {
                            cout << "👤 Borrowed by Faculty ID: " << faculty.getUserID() <<"\n";
                            return;
                        }
                    }
                }
            }

            // ✅ If the book is reserved, search for the reserver
            if (status == "Reserved") {
                for (auto& student : library.students) {
                    for (auto& record : student.getAccount().reservedBooks) {
                        if (record.bookID == bookID) {
                            cout << "👤 reserved by Student ID: " << student.getUserID() <<"\n";
                            return;
                        }
                    }
                }

                for (auto& faculty : library.facultyMembers) {
                    for (auto& record : faculty.getAccount().reservedBooks) {
                        if (record.bookID == bookID) {
                            cout << "👤 reserved by Faculty ID: " << faculty.getUserID() <<"\n";
                            return;
                        }
                    }
                }
            }

            // ❌ Book is marked as Borrowed or Reserved but not found in any user records
            cout << "❌ Error: The book is marked as '" << status << "' but no record found.\n";
            return;
        }
    }

    // ❌ If book ID is not found in library records
    cout << "❌ No book found with Book ID: " << bookID << "\n";
}

// ===== Function Definitions for Student Class ===== //
Student::Student(string id, string pass, vector<pair<string, time_t>> borrowedData, vector<pair<string, time_t>> reservedData, vector<string> bookHistory, time_t currentTime)
    : User(id, pass), account(borrowedData,reservedData, bookHistory, currentTime, "Student") {
    fine = 0;
    for (auto& overdueBook : account.overdueBooks) {
        fine += overdueBook.daysBorrowed * 10;
    }
}

Account& Student::getAccount() { return account; }

void Student::borrowBook(string bookTitle, Library& library, time_t borrowTime) {
    account.updateOverdueStatusAndFine(borrowTime, fine);
    library.updateReservedBooks(borrowTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up
    if (account.overdue) {
        cout << "Cannot borrow books. You have the following overdue books." << endl;
        for (auto it = account.overdueBooks.begin(); it != account.overdueBooks.end(); ++it) {
            cout << "Book with id '" << it->bookID << "' was overdue by " << it->daysBorrowed
            << " days. Fine already counted: Rs." << it->daysBorrowed * 10 << endl;
        }
        cout << "Total overdue fine to be paid: Rs." << fine << endl;
        return;
    }

    if (account.numBorrowedBooks >= 3) {
        cout << "Cannot borrow more than 3 books." << endl;
        return;
    }
    for(auto& book : account.reservedBooks){
        string title;
        for(auto& it : library.books){
            if(it.getbookid() == book.bookID) title = it.getTitle();
        }
        if(bookTitle == title){
            cout << "You have already reserved a copy of this book\n";
            return;
        }
    }
    for(auto& book : account.borrowedBooks){
        string title;
        for(auto& it : library.books){
            if(it.getbookid() == book.bookID) title = it.getTitle();
        }
        if(bookTitle == title){
            cout << "You have already borrowed a copy of this book\n";
            return;
        }
    }
    if(library.books.empty())cout<<"Sorry, the library is empty\n" ;
    for (auto& book : library.books) {
        if (book.getTitle() == bookTitle) {
            if (book.isAvailable()) {
                book.setStatus("Borrowed");
                account.borrowedBooks.push_back({book.getbookid(), 0, borrowTime});
                account.numBorrowedBooks++;
                cout << "Book '" << bookTitle << "' borrowed successfully." << endl;
                for(auto& a : account.booksHistory){//to ensure no duplicates in history
                    if(a == book.getbookid())return;
                }
                account.booksHistory.push_back(book.getbookid());
                return;
            }
        }
    }

    cout << "Book '" << bookTitle << "' not available to be borrowed currently." << endl;
}

void Student::reserveBook(string bookTitle, Library& library, time_t reserveTime) {
    account.updateOverdueStatusAndFine(reserveTime, fine);
    library.updateReservedBooks(reserveTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up

    if (account.numReservedBooks >= 3) {
        cout << "Cannot borrow more than 3 books." << endl;
        return;
    }
    for(auto& book : account.reservedBooks){
        string title;
        for(auto& it : library.books){
            if(it.getbookid() == book.bookID) title = it.getTitle();
        }
        if(bookTitle == title){
            cout << "You have already reserved a copy of this book\n";
            return;
        }
    }
    for(auto& book : account.borrowedBooks){
        string title;
        for(auto& it : library.books){
            if(it.getbookid() == book.bookID) title = it.getTitle();
        }
        if(bookTitle == title){
            cout << "You have already borrowed a copy of this book\n";
            return;
        }
    }
    if(library.books.empty())cout<<"Sorry, the library is empty" ;
    for (auto& book : library.books) {
        if (book.getTitle() == bookTitle) {
            if (book.isAvailable()) {
                book.setStatus("Reserved");
                account.reservedBooks.push_back({book.getbookid(), 0, reserveTime});
                account.numBorrowedBooks++;
                cout << "Book '" << bookTitle << "' reserved successfully." << endl;
                return;
            }
        }
    }
    cout << "Book '" << bookTitle << "' not available to be borrowed currently." << endl;
}

void Student::returnBook(string bookid, Library& library, time_t returnTime) {
    account.updateOverdueStatusAndFine(returnTime, fine);
    library.updateReservedBooks(returnTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up
    bool found = false;

    for (auto it = account.borrowedBooks.begin(); it != account.borrowedBooks.end(); ++it) {
        if (it->bookID == bookid) {
            int daysBorrowed = (returnTime - it->borrowTimestamp) / (60 * 60 * 24);

            if (daysBorrowed > 15) {
                int amount;
                int overdueDays = daysBorrowed - 15;
                cout << "Book with id '" << bookid << "' was overdue by " << overdueDays
                     << " days. Fine already counted: Rs." << overdueDays * 10 << endl;
                cout<< "Please enter an amount to pay the indicated fine: ";
                cin >> amount;//in this implementation only payment of the exact amount is allowed
                if(amount == overdueDays * 10){
                    cout <<"Overdue book returned\n";
                }
                else if(amount > overdueDays * 10){
                    cout <<"Incorrect amount, book cannot be returned\n";
                    return;
                }
                else if(amount < overdueDays * 10){
                    cout <<"Amount too low, book cannot be returned\n"; 
                    return;
                }
                for (auto overdueIt = account.overdueBooks.begin(); overdueIt != account.overdueBooks.end(); ++overdueIt) {
                    if (overdueIt->bookID == bookid) {
                        account.overdueBooks.erase(overdueIt);//total fine is not changed since the next method run by the same user will use the updated 
                        //overdueBooks and borrowedBooks (updated here) to calculate the fine
                        break;
                    }
                }

            } else {
                cout << "Book with id '" << bookid << "' returned successfully (No overdue)." << endl;
            }

            for (auto& book : library.books) {
                if (book.getbookid() == bookid) {
                    book.setStatus("Available");
                    break;
                }
            }

            account.borrowedBooks.erase(it);
            account.numBorrowedBooks--;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Book with id '" << bookid << "' not found in your borrowed list." << endl;
    }

    if (account.overdueBooks.empty()) {
        account.overdue = false;
    }
}

void Student::viewBorrowedBooks(time_t currentTime, Library& library) {
    account.updateOverdueStatusAndFine(currentTime, fine);
    library.updateReservedBooks(currentTime);    

    cout << "\n📚 Borrowed Books for Student ID: " << getUserID() << "\n";

    if (account.borrowedBooks.empty()) {
        cout << "✅ No books borrowed.\n";
        return;
    }

    for (const auto& bookRecord : account.borrowedBooks) {
        int daysBorrowed = (currentTime - bookRecord.borrowTimestamp) / (60 * 60 * 24);
        string overdueStatus = (daysBorrowed > 15) ? "❌ Overdue" : "✅ Within Due Date";
        int overdueDays = max(0, daysBorrowed - 15);

        cout << "- Book ID: " << bookRecord.bookID 
             << " | Borrowed on: " << bookRecord.borrowTimestamp
             << " | Days Borrowed: " << daysBorrowed
             << " | Status: " << overdueStatus;

        if (overdueDays > 0) {
            cout << " | Overdue by: " << overdueDays << " days";
        }

        cout << "\n";
    }
}

void Student::showBooksHistory(time_t currentTime, Library& library) {
    account.updateOverdueStatusAndFine(currentTime, fine);
    library.updateReservedBooks(currentTime);
    cout << "\n📜 Borrowing History for Student ID: " << getUserID() << "\n";

    if (account.booksHistory.empty()) {
        cout << "✅ No borrowing history found.\n";
        return;
    }

    cout << "📚 Previously Borrowed Books:\n";
    for (const auto& bookID : account.booksHistory) {
        cout << "- Book ID: " << bookID << "\n";
    }
}

void Student::showFine(time_t currentTime, Library& library) {
    account.updateOverdueStatusAndFine(currentTime, fine);
    library.updateReservedBooks(currentTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up
    cout << "Total fine: Rs." << fine << endl;
}

void Student::showOverdueBooksWithFine(time_t currentTime, Library& library) {
    account.updateOverdueStatusAndFine(currentTime, fine);
    library.updateReservedBooks(currentTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up
    if (account.overdueBooks.empty()) {
        cout << "✅ No overdue books. You have no fines.\n";
        return;
    }

    int totalFine = 0;
    cout << "\n⚠️ Overdue Books and Fine Details:\n";

    for (const auto& overdueBook : account.overdueBooks) {
        int fineAmount = overdueBook.daysBorrowed * 10;  // ✅ ₹10 per overdue day
        totalFine += fineAmount;

        cout << "📖 id: " << overdueBook.bookID 
             << " | Overdue by " << overdueBook.daysBorrowed 
             << " days | Fine: ₹" << fineAmount << "\n";
    }

    cout << "💰 Total Fine to be Paid: ₹" << totalFine << "\n";
}

// ===== Function Definitions for Faculty Class ===== //
// ✅ Constructor
Faculty::Faculty(string id, string pass, vector<pair<string, time_t>> borrowedData, vector<pair<string, time_t>> reservedData, vector<string> historyBooks, time_t currentTime)
    : User(id, pass), account(borrowedData,reservedData, historyBooks, currentTime, "Faculty") {}

// ✅ Get Account
Account& Faculty::getAccount() {
    return account;
}
// ✅ Borrow Book (Faculty Borrowing Rules)
void Faculty::borrowBook(string bookTitle, Library& library, time_t borrowTime) {
    account.updateOverdueStatus(borrowTime);
    library.updateReservedBooks(borrowTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up
    if (!account.overdue) {
        cout << "❌ Cannot borrow books. You have overdue books that have been borrowed before 60 days:\n";
        for (const auto& overdueBook : account.overdueBooks) {
            if(overdueBook.daysBorrowed > 30)
            cout << "📖 id: " << overdueBook.bookID << " - Overdue by " 
                 << overdueBook.daysBorrowed << " days.\n";
        }
        return;
    }

    if (account.numBorrowedBooks >= 5) {
        cout << "❌ Cannot borrow more than 5 books.\n";
        return;
    }

    for(auto& book : account.reservedBooks){
        string title;
        for(auto& it : library.books){
            if(it.getbookid() == book.bookID) title = it.getTitle();
        }
        if(bookTitle == title){
            cout << "You have already reserved a copy of this book\n";
            return;
        }
    }
    for(auto& book : account.borrowedBooks){
        string title;
        for(auto& it : library.books){
            if(it.getbookid() == book.bookID) title = it.getTitle();
        }
        if(bookTitle == title){
            cout << "You have already borrowed a copy of this book\n";
            return;
        }
    }

    if(library.books.empty())cout<<"Sorry, the library is empty\n" ;
    for (auto& book : library.books) {
        if (book.getTitle() == bookTitle) {
            if (book.isAvailable()) {
                book.setStatus("Borrowed");
                account.borrowedBooks.push_back({book.getbookid(), 0, borrowTime});
                account.numBorrowedBooks++;
                cout << "✅ Book '" << bookTitle<< "' borrowed successfully.\n";
                for(auto& a : account.booksHistory){//to ensure no duplicates in history
                    if(a == book.getbookid())return;
                }
                account.booksHistory.push_back(book.getbookid());
                return;
            } 
        }
    }

    cout << "❌ Book '" << bookTitle << "' is not available to be borrowed now\n";
}

void Faculty::reserveBook(string bookTitle, Library& library, time_t reserveTime) {
    account.updateOverdueStatus(reserveTime);
    library.updateReservedBooks(reserveTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up

    if (account.numReservedBooks >= 3) {
        cout << "Cannot borrow more than 3 books." << endl;
        return;
    }
    for(auto& book : account.reservedBooks){
        string title;
        for(auto& it : library.books){
            if(it.getbookid() == book.bookID) title = it.getTitle();
        }
        if(bookTitle == title){
            cout << "You have already reserved a copy of this book\n";
            return;
        }
    }
    for(auto& book : account.borrowedBooks){
        string title;
        for(auto& it : library.books){
            if(it.getbookid() == book.bookID) title = it.getTitle();
        }
        if(bookTitle == title){
            cout << "You have already borrowed a copy of this book\n";
            return;
        }
    }
    if(library.books.empty())cout<<"Sorry, the library is empty" ;
    for (auto& book : library.books) {
        if (book.getTitle() == bookTitle) {
            if (book.isAvailable()) {
                book.setStatus("Reserved");
                account.reservedBooks.push_back({book.getbookid(), 0, reserveTime});
                account.numBorrowedBooks++;
                cout << "Book '" << bookTitle << "' reserved successfully." << endl;
                return;
            }
        }
    }
    cout << "Book '" << bookTitle << "' not available to be borrowed currently." << endl;
}

// ✅ Return Book (Faculty does not pay a fine)
void Faculty::returnBook(string bookid, Library& library, time_t returnTime) {
    account.updateOverdueStatus(returnTime);
    library.updateReservedBooks(returnTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up
    bool found = false;

    for (auto it = account.borrowedBooks.begin(); it != account.borrowedBooks.end(); ++it) {
        if (it->bookID == bookid) {
            int daysBorrowed = (returnTime - it->borrowTimestamp) / (60 * 60 * 24);

            if (daysBorrowed > 30) {
                if(daysBorrowed > 60){
                    cout << "⚠️ Overdue book returned! id '" << bookid 
                    << "' was overdue by " << daysBorrowed - 30 << " days.\n";
                    cout << "Borrowing restrictions removed"; 

                }
                else{
                    cout << "⚠️ Overdue book returned! id '" << bookid
                        << "' was overdue by " << daysBorrowed - 30 << " days.\n";
                }
            } else {
                cout << "✅ Book with id '" << bookid << "' returned successfully.\n";
            }

            for (auto& book : library.books) {
                if (book.getbookid() == bookid) {
                    book.setStatus("Available");
                    break;
                }
            }

            account.borrowedBooks.erase(it);
            account.numBorrowedBooks--;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "❌ Book with ISBN '" << bookid << "' not found in your borrowed list.\n";
    }
}

void Faculty::viewBorrowedBooks(time_t currentTime, Library& library) {
    account.updateOverdueStatus(currentTime);
    library.updateReservedBooks(currentTime);
    cout << "\n📚 Borrowed Books for Faculty ID: " << getUserID() << "\n";

    if (account.borrowedBooks.empty()) {
        cout << "✅ No books borrowed.\n";
        return;
    }

    for (const auto& bookRecord : account.borrowedBooks) {
        int daysBorrowed = (currentTime - bookRecord.borrowTimestamp) / (60 * 60 * 24);
        string overdueStatus = (daysBorrowed > 30) ? "❌ Overdue" : "✅ Within Due Date";
        int overdueDays = max(0, daysBorrowed - 30);

        cout << "- Book ID: " << bookRecord.bookID 
             << " | Borrowed on: " << bookRecord.borrowTimestamp
             << " | Days Borrowed: " << daysBorrowed
             << " | Status: " << overdueStatus;

        if (overdueDays > 0) {
            cout << " | Overdue by: " << overdueDays << " days";
        }

        cout << "\n";
    }
}

// ✅ Show Overdue Books
void Faculty::showOverdueBooks(time_t currentTime, Library& library) {
    account.updateOverdueStatus(currentTime);
    library.updateReservedBooks(currentTime);// makes sure overdue reserved books are back to be borrowed or reserved whenever the system is up
    account.updateOverdueStatus(time(0));
    if (account.overdueBooks.empty()) {
        cout << "✅ No overdue books.\n";
    } else {
        cout << "⚠️ Overdue Books:\n";
        for (const auto& overdueBook : account.overdueBooks) {
            cout << "📖 ISBN: " << overdueBook.bookID << " - Overdue by " 
                 << overdueBook.daysBorrowed << " days.\n";
        }
    }
}
void Faculty::showBooksHistory(time_t currentTime, Library& library) {
    account.updateOverdueStatus(currentTime);
    library.updateReservedBooks(currentTime);
    cout << "\n📜 Borrowing History for Faculty ID: " << getUserID() << "\n";

    if (account.booksHistory.empty()) {
        cout << "✅ No borrowing history found.\n";
        return;
    }

    cout << "📚 Previously Borrowed Books:\n";
    for (const auto& bookID : account.booksHistory) {
        cout << "- Book ID: " << bookID << "\n";
    }
}

// ===== Function Definitions for Library ===== //
Library::Library(const string& booksFile, const string& studentsFile, const string& facultyFile, const string& librarianFile, const string&studentHistoryFile, const string& facultyHistoryFile) {
    loadBooksFromCSV(booksFile);
    loadStudentsFromCSV(studentsFile, studentHistoryFile);
    loadFacultyFromCSV(facultyFile, facultyHistoryFile);
    loadLibrarianFromCSV(librarianFile);
    for (auto& student : students) {
        for (auto& resBook : student.getAccount().reservedBooks) {
            reserved.push_back(ReservedBook(resBook.bookID, student.getUserID(), "Student", resBook.borrowTimestamp));
        }
    }
    
    for (auto& faculty : facultyMembers) {
        for (auto& resBook : faculty.getAccount().reservedBooks) {
            reserved.push_back(ReservedBook(resBook.bookID, faculty.getUserID(), "Faculty", resBook.borrowTimestamp));
        }
    }
}
void Library::loadBooksFromCSV(const string& booksFile) {
    ifstream file(booksFile);
    if (!file) {
        cout << "❌ Error opening books file: " << booksFile << endl;
        return;
    }

    string line;
    getline(file, line); // ✅ Skip header row

    while (getline(file, line)) {
        stringstream ss(line);
        string title, author, publisher, yearStr, isbn, bookID, status;

        getline(ss, title, ',');
        getline(ss, author, ',');
        getline(ss, publisher, ',');
        getline(ss, yearStr, ',');
        getline(ss, isbn, ',');
        getline(ss, bookID, ',');
        getline(ss, status, ',');

        books.push_back(Book(title, author, publisher, yearStr, isbn, bookID, status));
    }

    file.close();
    cout << "✅ Loaded " << books.size() << " books from CSV.\n";
}

void Library::loadStudentsFromCSV(const string& studentsFile, const string& studentHistoryFile) {
    ifstream file(studentsFile);
    if (!file) {
        cout << "❌ Error opening student data file: " << studentsFile << endl;
        return;
    }

    ifstream historyFileStream(studentHistoryFile);
    if (!historyFileStream) {
        cout << "❌ Error opening student history file: " << studentHistoryFile << endl;
        return;
    }

    string line;
    time_t currentTime = time(0);

    // ✅ Skip header row in both CSV files
    getline(file, line);
    // getline(historyFileStream, line);

    unordered_map<string, vector<string>> studentHistoryMap;

    // ✅ Read student history from `studenthistory.csv`
    while (getline(historyFileStream, line)) {
        stringstream ss(line);
        string userIDstr, bookID;
        vector<string> historyBooks;

        getline(ss, userIDstr, ',');  // ✅ Read userID

        while (getline(ss, bookID, ',')) {  // ✅ Read all book IDs in the row
            historyBooks.push_back(bookID);
        }

        studentHistoryMap[userIDstr] = historyBooks;
    }

    historyFileStream.close();

    // ✅ Read student details from `students.csv`
    while (getline(file, line)) {
        stringstream ss(line);
        string userIDStr, password;
        string bookID, timeStampStr;
        vector<pair<string, time_t>> borrowedData;
        vector<pair<string, time_t>> reservedData;

        getline(ss, userIDStr, ',');
        getline(ss, password, ',');

        for (int i = 0; i < 3; i++) {
            getline(ss, bookID, ',');
            getline(ss, timeStampStr, ',');

            if (!bookID.empty() && !timeStampStr.empty()) {
                time_t borrowedTime = stol(timeStampStr);
                borrowedData.push_back({bookID, borrowedTime});
            }
        }

        for (int i = 0; i < 3; i++) {
            getline(ss, bookID, ',');
            getline(ss, timeStampStr, ',');

            if (!bookID.empty() && !timeStampStr.empty()) {
                time_t reservedTime = stol(timeStampStr);
                reservedData.push_back({bookID, reservedTime});
            }
        }

        // ✅ Retrieve borrowing history for this student (if exists)
        vector<string> historyBooks = studentHistoryMap[userIDStr];

        // ✅ Pass history to Student constructor
        students.push_back(Student(userIDStr, password, borrowedData, reservedData, historyBooks, currentTime));
    }

    file.close();
    cout << "✅ Loaded " << students.size() << " students from CSV." << endl;
}

void Library::loadFacultyFromCSV(const string& facultyFile, const string& facultyHistoryFile) {
    ifstream file(facultyFile);
    if (!file) {
        cout << "❌ Error opening faculty data file: " << facultyFile << endl;
        return;
    }

    ifstream historyFileStream(facultyHistoryFile);
    if (!historyFileStream) {
        cout << "❌ Error opening faculty history file: " << facultyHistoryFile << endl;
        return;
    }

    string line;
    time_t currentTime = time(0);

    // ✅ Skip header row in both CSV files
    getline(file, line);
    // getline(historyFileStream, line);

    unordered_map<string, vector<string>> facultyHistoryMap;

    // ✅ Read faculty history from `facultyHistoryFile.csv`
    while (getline(historyFileStream, line)) {
        stringstream ss(line);
        string userIDstr, bookID;
        vector<string> historyBooks;

        getline(ss, userIDstr, ',');  // ✅ Read userID

        while (getline(ss, bookID, ',')) {  // ✅ Read all book IDs in the row
            historyBooks.push_back(bookID);
        }

        facultyHistoryMap[userIDstr] = historyBooks;
    }

    historyFileStream.close();

    // ✅ Read faculty details from `faculty.csv`
    while (getline(file, line)) {
        stringstream ss(line);
        string userIDStr, password, bookID, timeStampStr;
        vector<pair<string, time_t>> borrowedData;
        vector<pair<string, time_t>> reservedData;

        getline(ss, userIDStr, ',');
        getline(ss, password, ',');

        for (int i = 0; i < 5; i++) {  // ✅ Faculty can borrow up to 5 books
            getline(ss, bookID, ',');
            getline(ss, timeStampStr, ',');

            if (!bookID.empty() && !timeStampStr.empty()) {
                time_t borrowedTime = stol(timeStampStr);
                borrowedData.push_back({bookID, borrowedTime});
            }
        }

        for (int i = 0; i < 3; i++) {
            getline(ss, bookID, ',');
            getline(ss, timeStampStr, ',');

            if (!bookID.empty() && !timeStampStr.empty()) {
                time_t reservedTime = stol(timeStampStr);
                reservedData.push_back({bookID, reservedTime});
            }
        }

        // ✅ Retrieve borrowing history for this faculty member (if exists)
        vector<string> historyBooks = facultyHistoryMap[userIDStr];

        // ✅ Pass history to Faculty constructor
        facultyMembers.push_back(Faculty(userIDStr, password, borrowedData, reservedData, historyBooks, currentTime));
    }

    file.close();
    cout << "✅ Loaded " << facultyMembers.size() << " faculty members from CSV.\n";
}

void Library::loadLibrarianFromCSV(const string& librarianFile) {
    ifstream file(librarianFile);
    if (!file) {
        cout << "❌ Error opening librarian data file: " << librarianFile << endl;
        return;
    }

    string line;
    getline(file, line); // ✅ Skip header row

    while (getline(file, line)) {
        stringstream ss(line);
        string userIDstr, password;

        getline(ss, userIDstr, ',');
        getline(ss, password, ',');

        if (!userIDstr.empty() && !password.empty()) {
            librarians.push_back(Librarian(userIDstr, password));
        }
    }

    file.close();
    cout << "✅ Loaded " << librarians.size() << " librarians from CSV.\n";
}

void Library::updateReservedBooks(time_t currentTime) {
    auto it = reserved.begin();  // ✅ Iterator for `reserved` vector

    while (it != reserved.end()) {
        int daysReserved = (currentTime - it->timeReserved) / (60 * 60 * 24);  // ✅ Calculate reserved duration

        if (daysReserved > 10) {  // ✅ If reserved for more than 10 days
            string bookID = it->bookID;
            string userid = it->userid;
            string userType = it->userType;

            // ✅ Make book available again
            for (auto& book : books) {
                if (book.getbookid() == bookID) {
                    book.setStatus("Available");
                    break;
                }
            }

            // ✅ Remove book from reservedBooks vector inside user's account
            if (userType == "Student") {
                for (auto& student : students) {
                    if (student.getUserID() == userid) {
                        auto& studentReservedBooks = student.getAccount().reservedBooks;
                        auto resIt = studentReservedBooks.begin();
                        while (resIt != studentReservedBooks.end()) {
                            if (resIt->bookID == bookID) {
                                studentReservedBooks.erase(resIt);
                                break;
                            } else {
                                ++resIt;
                            }
                        }
                        break;
                    }
                }
            } else if (userType == "Faculty") {
                for (auto& faculty : facultyMembers) {
                    if (faculty.getUserID() == userid) {
                        auto& facultyReservedBooks = faculty.getAccount().reservedBooks;
                        auto resIt = facultyReservedBooks.begin();
                        while (resIt != facultyReservedBooks.end()) {
                            if (resIt->bookID == bookID) {
                                facultyReservedBooks.erase(resIt);
                                break;
                            } else {
                                ++resIt;
                            }
                        }
                        break;
                    }
                }
            }

            // ✅ Remove from reserved vector in Library
            it = reserved.erase(it);
            // cout << "🔄 Reserved book " << bookID << " has been removed from the reserved list (exceeded 10 days).\n";//testing
        } else {
            ++it;
        }
    }
}

Student* Library::findStudentByID(string userid) {
    for (auto& student : students) {
        if (student.getUserID() == userid) {
            return &student;
        }
    }
    return nullptr;
}
Faculty* Library::findFacultyByID(string userid){
    for (auto& faculty : facultyMembers) {
        if (faculty.getUserID() == userid) {
            return &faculty;
        }
    }
    return nullptr;
}
Librarian* Library::findLibrarianByID(string userid){
    for (auto& librarian : librarians) {
        if (librarian.getUserID() == userid) {
            return &librarian;
        }
    }
    return nullptr;
}