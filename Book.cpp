#include <iostream>
#include <string>
using namespace std;

class Book {
private:
    string title;
    string author;
    string publisher;
    string year;
    string isbn;
    string bookid;
    string status; // "Available", "Borrowed", "Reserved"

public:
    Book(string t, string a, string p, string y, string i, string bd, string s)
        : title(t), author(a), publisher(p), year(y), isbn(i), bookid(bd), status(s) {}

    //  Getter methods
    string getTitle() { return title; }
    string getAuthor() { return author; }  // NEW
    string getPublisher() { return publisher; }  // NEW
    string getYear() { return year; }  // NEW
    string getISBN() { return isbn; }
    string getbookid(){return bookid;}
    string getStatus() { return status; }

    void setStatus(string s) { status = s; }

    void displayBook() {
        cout << title << " by " << author << " (" << year << ") [ISBN: " << isbn << "] - Status: " << status << endl;
    }

    bool isAvailable() {
        return status == "Available";
    }
};
