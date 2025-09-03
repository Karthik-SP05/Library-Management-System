#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include "UserandLibrary.cpp"  // Assumes all necessary classes are included here

using namespace std;

// // ✅ Convert custom date (YYYY, MM, DD, HH, MM, SS) to time_t
time_t convertToTimeT(int year, int month, int day, int hour, int minute, int second) {
    struct tm timeStruct = {};  // ✅ Create a time structure

    timeStruct.tm_year = year - 1900;  // ✅ Years since 1900
    timeStruct.tm_mon = month - 1;  // ✅ Months are 0-based (Jan = 0)
    timeStruct.tm_mday = day;
    timeStruct.tm_hour = hour;
    timeStruct.tm_min = minute;
    timeStruct.tm_sec = second;

    return mktime(&timeStruct);  // ✅ Convert to time_t
}

// ✅ Update students.csv after borrowing or returning books
void updateStudentCSV(Library& library, const string& studentsFile, const string& studentHistoryFile) {
    // ✅ Update `students.csv`
    ofstream file(studentsFile);
    if (!file) {
        cout << "❌ Error updating student CSV file." << endl;
        return;
    }

    // ✅ Write CSV header
    file << "userid,password,book1ID,timestamp1,book2ID,timestamp2,book3ID,timestamp3,"
         << "reserved1ID,reservedTimestamp1,reserved2ID,reservedTimestamp2,reserved3ID,reservedTimestamp3\n";

    for (auto& student : library.students) {
        file << student.getUserID() << "," << student.getPassword();

        int borrowedCount = 0;
        for (auto& book : student.getAccount().borrowedBooks) {
            file << "," << book.bookID << "," << book.borrowTimestamp;
            borrowedCount++;
        }

        // ✅ Fill remaining slots if less than 3 borrowed books
        for (int i = borrowedCount; i < 3; i++) {
            file << ",,";
        }

        int reservedCount = 0;
        for (auto& resBook : student.getAccount().reservedBooks) {
            file << "," << resBook.bookID << "," << resBook.borrowTimestamp;
            reservedCount++;
        }

        // ✅ Fill remaining slots if less than 3 reserved books
        for (int i = reservedCount; i < 3; i++) {
            file << ",,"; 
        }

        file << "\n";
    }

    file.close();
    cout << "✅ Student data successfully updated in CSV.\n";

    // ✅ Update `studentHistoryFile.csv`
    ofstream historyFile(studentHistoryFile);
    if (!historyFile) {
        cout << "❌ Error updating student history CSV file." << endl;
        return;
    }

    // ✅ Ensure each row starts with `userID`
    for (auto& student : library.students) {
        historyFile << student.getUserID();  // ✅ First column: User ID

        if (!student.getAccount().booksHistory.empty()) {
            for (const auto& bookID : student.getAccount().booksHistory) {
                historyFile << "," << bookID;
            }
        }

        historyFile << "\n";
    }

    historyFile.close();
    cout << "✅ Student history data successfully updated in CSV.\n";
}

void updateFacultyCSV(Library& library, const string& facultyFile, const string& facultyHistoryFile) {
    // ✅ Update `faculty.csv`
    ofstream file(facultyFile);
    if (!file) {
        cout << "❌ Error updating faculty CSV file." << endl;
        return;
    }

    // ✅ Write CSV header
    file << "userid,password,book1ID,timestamp1,book2ID,timestamp2,book3ID,timestamp3,"
         << "book4ID,timestamp4,book5ID,timestamp5,reserved1ID,reservedTimestamp1,"
         << "reserved2ID,reservedTimestamp2,reserved3ID,reservedTimestamp3\n";

    for (auto& faculty : library.facultyMembers) {
        file << faculty.getUserID() << "," << faculty.getPassword();

        int borrowedCount = 0;
        for (auto& book : faculty.getAccount().borrowedBooks) {
            file << "," << book.bookID << "," << book.borrowTimestamp;
            borrowedCount++;
        }

        // ✅ Fill remaining slots if fewer than 5 borrowed books
        for (int i = borrowedCount; i < 5; i++) {
            file << ",,";
        }

        int reservedCount = 0;
        for (auto& resBook : faculty.getAccount().reservedBooks) {
            file << "," << resBook.bookID << "," << resBook.borrowTimestamp;
            reservedCount++;
        }

        // ✅ Fill remaining slots if fewer than 3 reserved books
        for (int i = reservedCount; i < 3; i++) {
            file << ",,"; 
        }

        file << "\n";
    }

    file.close();
    cout << "✅ Faculty data successfully updated in CSV.\n";

    // ✅ Update `facultyHistoryFile.csv`
    ofstream historyFile(facultyHistoryFile);
    if (!historyFile) {
        cout << "❌ Error updating faculty history CSV file." << endl;
        return;
    }

    // ✅ Ensure each row starts with `userID`
    for (auto& faculty : library.facultyMembers) {
        historyFile << faculty.getUserID();  // ✅ First column: User ID

        if (!faculty.getAccount().booksHistory.empty()) {
            for (const auto& bookID : faculty.getAccount().booksHistory) {
                historyFile << "," << bookID;
            }
        }

        historyFile << "\n";
    }

    historyFile.close();
    cout << "✅ Faculty history data successfully updated in CSV.\n";
}


// ✅ Update books.csv after borrowing or returning books
void updateBooksCSV(Library& library, const string& filename) {
    ofstream file(filename);
    if (!file) {
        cout << "Error updating books CSV file." << endl;
        return;
    }

    // ✅ Write CSV header with the correct column order
    file << "title,author,publisher,yearStr,isbn,bookID,status\n";

    for (auto& book : library.books) {
        file << book.getTitle() << "," 
             << book.getAuthor() << ","
             << book.getPublisher() << ","
             << book.getYear() << "," 
             << book.getISBN() << ","
             << book.getbookid() << "," 
             << book.getStatus() << "\n";
    }

    file.close();
    cout << "✅ Books data successfully updated in CSV.\n";
}

int main() {
    // ✅ Specify file paths here (Can be changed easily)
    string booksFile = "Book1.csv";
    string studentsFile = "Students1.csv";
    string facultyFile = "Faculty1.csv";
    string librarianFile = "Librarian1.csv";
    string studentHistoryFile = "StudentHistory.csv";
    string facultyHistoryFile = "FacultyHistory.csv";

    // ✅ Pass file paths to the Library class
    Library library(booksFile, studentsFile, facultyFile, librarianFile, studentHistoryFile, facultyHistoryFile);

    // checkLibraryData(library); // check loading

    string ID;
    cout << "Enter your User ID: ";
    cin >> ID;

    Student* student = library.findStudentByID(ID);
    Faculty* faculty = library.findFacultyByID(ID);
    Librarian* librarian = library.findLibrarianByID(ID);

    if (student) {
        string password;
        cout << "Enter your password: ";
        cin >> password;

        if (student->getPassword() != password) {
            cout << "Incorrect password. Access denied." << endl;
            return 0;
        }

        cout << "Login successful. Welcome, Student!" << endl;

        string choice;
        do {
            cout << "\n--- Student Menu ---\n";
            cout << "1. Borrow a Book\n";
            cout << "2. Return a Book\n";
            cout << "3. Reserve a Book\n";
            cout << "4. Show Borrowed Books\n";
            cout << "5. Show Overdue Books\n";
            cout << "6. Show History of Books Borrowed\n";
            cout << "7. Show Total Fine\n";
            cout << "8. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == "1") {
                string bookTitle;
                cout << "Enter the title of the book you want to borrow: ";
                cin.ignore();
                getline(cin, bookTitle);

                time_t borrowTime = time(0); //system time, time from 1970, use test line of code to check functional integrity of methods
                // since the timepriod of implementation of some methods like borrow is in days
                // time_t borrowTime = convertToTimeT(2025, 3, 9, 12, 0, 0); //test
                student->borrowBook(bookTitle, library, borrowTime);

                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //updatye student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability
            }
             else if (choice == "2") {
                string bookID;
                cout << "Enter the id of the book you want to return: ";
                cin >> bookID;

                time_t returnTime = time(0);
                // time_t returnTime = convertToTimeT(2025, 3, 25, 12, 0, 0); //test
                student->returnBook(bookID, library, returnTime);

                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //updatye student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "3") {
                string bookTitle;
                cout << "Enter the title of the book you want to reserve: ";
                cin.ignore();
                getline(cin, bookTitle);

                time_t reserveTime = time(0);
                // time_t reserveTime = convertToTimeT(2025, 3, 9, 12, 0, 0); //test
                student->reserveBook(bookTitle, library, reserveTime);

                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability
            }
            else if (choice == "4") {
                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                student->viewBorrowedBooks(currentTime, library);
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "5") {
                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                student->showOverdueBooksWithFine(currentTime, library);
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv");//update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv"); // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "6") {
                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                student->showBooksHistory(currentTime, library);
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv");//update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv"); // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 

            else if (choice == "7") {
                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                student->showFine(currentTime, library);
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "8") {
                cout << "Exiting. Goodbye!" << endl;

            } else {
                cout << "Invalid choice. Please try again." << endl;
            }

        } while (choice != "8");

    } 
    else if (faculty) {
        string password;
        cout << "Enter your password: ";
        cin >> password;

        if (faculty->getPassword() != password) {
            cout << "Incorrect password. Access denied." << endl;
            return 0;
        }

        cout << "Login successful. Welcome!" << endl;

        string choice;
        do {
            cout << "\n--- Faculty Menu ---\n";
            cout << "1. Borrow a Book\n";
            cout << "2. Return a Book\n";
            cout << "3. Reserve a Book\n";
            cout << "4. Show Borrowed Books\n";
            cout << "5. Show Overdue Books\n";
            cout << "6. Show History of Books Borrowed\n";
            cout << "7. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == "1") {
                string bookTitle;
                cout << "Enter the title of the book you want to borrow: ";
                cin.ignore();
                getline(cin, bookTitle);

                time_t borrowTime = time(0);
                // time_t borrowTime = convertToTimeT(2025, 3, 9, 12, 0, 0); //test
                faculty->borrowBook(bookTitle, library, borrowTime);
                
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "2") {
                string bookID;
                cout << "Enter the id of the book you want to return: ";
                cin >> bookID;

                time_t returnTime = time(0);
                // time_t returnTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                faculty->returnBook(bookID, library, returnTime);

                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "3") {
                string bookTitle;
                cout << "Enter the title of the book you want to reserve: ";
                cin.ignore();
                getline(cin, bookTitle);

                time_t reserveTime = time(0);
                // time_t reserveTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                faculty->reserveBook(bookTitle, library, reserveTime);

                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "4") {
                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                faculty->viewBorrowedBooks(currentTime, library);
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            }
            else if (choice == "5") {
                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                faculty->showOverdueBooks(currentTime, library);
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "6") {
                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                faculty->showBooksHistory(currentTime, library);
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "7") {
                cout << "Exiting. Goodbye!" << endl;

            } else {
                cout << "Invalid choice. Please try again." << endl;
            }

        } while (choice != "7");

    } 
    else if (librarian) {
        string password;
        cout << "Enter your password: ";
        cin >> password;

        if (librarian->getPassword() != password) {
            cout << "Incorrect password. Access denied." << endl;
            return 0;
        }

        cout << "Login successful. Welcome!" << endl;

        string choice;
        do {
            cout << "\n--- Librarian Menu ---\n";
            cout << "1. Remove a Book\n";
            cout << "2. Remove a User\n";
            cout << "3. Add a Book\n";
            cout << "4. Add a User\n";
            cout << "5. View books borrowed by a user\n";
            cout << "6. View overdue books of a user\n";
            cout << "7. View status of book for a bookid\n";
            cout << "8. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == "1") {
                string BOOKID;
                cout << "Please enter BookID : ";
                cin.ignore();
                getline(cin, BOOKID);

                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0); //test
                librarian->removeBook(BOOKID, library, currentTime);
                
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "2") {
                string USERID;
                cout << "Please enter UserID : ";
                cin.ignore();
                getline(cin, USERID);

                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                librarian->removeUser(USERID, library, currentTime);
                
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "3") {
                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                librarian->addBook(library, currentTime);
                
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "4") {
                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                librarian->addUser(library, currentTime);
                
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "5") {
                string USERID;
                cout << "Please enter UserID : ";
                cin.ignore();
                getline(cin, USERID);

                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                librarian->viewUserBorrowedBooks(USERID, library, currentTime);
                
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "6") {
                string USERID;
                cout << "Please enter UserID : ";
                cin.ignore();
                getline(cin, USERID);

                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                librarian->viewUserOverdueBooks(USERID, library, currentTime);
                
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "7") {
                string BOOKID;
                cout << "Please enter BookID : ";
                cin.ignore();
                getline(cin, BOOKID);

                time_t currentTime = time(0);
                // time_t currentTime = convertToTimeT(2025, 3, 9, 12, 0, 0);//test
                librarian->checkBookStatusByBookID(BOOKID, library, currentTime);
                
                updateStudentCSV(library, "Students1.csv", "StudentHistory.csv"); //update student records
                updateFacultyCSV(library, "Faculty1.csv", "FacultyHistory.csv");  // Update faculty records
                updateBooksCSV(library, "Book1.csv");       // Update book availability

            } 
            else if (choice == "8") {
                cout << "Exiting. Goodbye!" << endl;

            } 
            else {
                cout << "Invalid choice. Please try again." << endl;
            }

        } while (choice != "8");

    } 

    else {
        cout << "User ID not found." << endl;
    }

    return 0;
}