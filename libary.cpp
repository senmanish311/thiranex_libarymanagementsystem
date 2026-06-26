#include<iostream>
#include<fstream>
#include<vector>
#include<iomanip>
#include<string>
#include<algorithm>
using namespace std;
class Book {
    int id;
    string title;
    string author;
    bool issued;
    public:
    Book(int i=0,string t="",string a="",bool is=false):id(i),title(t),author(a),issued(is){}
    int getid() const {
        return id;
    }
    string gettitle() const {
        return title;
    }
    string getauthor() const {
        return author;
    }
    bool isissued() const {
        return issued;
    }
    void issue() {
        issued = true;
    }
    void returnbook() {
        issued = false;
    }
    void display() const {
        cout << setw(10) << id << setw(20) << title << setw(20) << author << setw(10) << (issued ? "issued" : "available") << endl;
    }

};
class user{
        int userid;
        string username;
        vector<int> issuedbooks;
        public:
        user(int i=0,string n=""):userid(i),username(n){}
        int getid() const {
            return userid;
        }
        string getname() const {
            return username;
        }
        void issuebook(int bookid) {
            issuedbooks.push_back(bookid);
        }
       void returnbook(int bookid) {
            issuedbooks.erase(remove(issuedbooks.begin(), issuedbooks.end(), bookid), issuedbooks.end());
        }
};
class libary{
       vector<Book> books;
       vector<user> users;
       public:
       void savebook(){
        ofstream file("books.txt", ios::app | ios::binary);
        for(auto& book : books) {
            file<<book.getid()<<" |"<<book.gettitle()<<" |"<<book.getauthor()<<"| "<<book.isissued()<<endl;
        }
        file.close();
       }
       void saveuser(){
        ofstream file("users.txt", ios::app | ios::binary);
        for(auto& user : users) {
            file<<user.getid()<<" |"<<user.getname()<<endl;
        }
        file.close();
       }
       void loadbook(){
        ifstream file("books.txt", ios::in | ios::binary);
        string line;
        while(getline(file, line)) {
            int id, status;
            string title, author;
            size_t pos1 = line.find('|');
            size_t pos2 = line.find('|', pos1 + 1);
            size_t pos3 = line.find('|', pos2 + 1);
            id = stoi(line.substr(0, pos1));
            title = line.substr(pos1 + 1, pos2 - pos1 - 1);
            author = line.substr(pos2 + 1, pos3 - pos2 - 1);
            status = stoi(line.substr(pos3 + 1));
            books.emplace_back(id, title, author, status);
        }
        file.close();
       }
       void loaduser(){
        ifstream file("users.txt", ios::in | ios::binary);
        string line;
        while(getline(file, line)) {
            int id;
            string name;
            size_t pos = line.find('|');
            id = stoi(line.substr(0, pos));
            name = line.substr(pos + 1);
            users.emplace_back(id, name);
        }
        file.close();
       }
       void addbook() {
        int id;
        string title, author;
        cout << "Enter book ID: ";
        cin>> id;
        cin.ignore();
        cout << "Enter book title: ";
        getline(cin, title);
        cout << "Enter book author: ";
        getline(cin, author);
        books.emplace_back(id, title, author);
        savebook();
        cout << "Book added successfully!" << endl;
       }
       void adduser() {
        int id;
        string name;
        cout << "Enter user ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter user name: ";
        getline(cin, name);
        users.emplace_back(id, name);
        saveuser();
        cout << "User added successfully!" << endl;
       }
       void displaybooks() {
        cout << setw(10) << "ID" << setw(20) << "Title" << setw(20) << "Author" << setw(10) << "Status" << endl;
        cout << string(60, '-') << endl;
        for(auto& book : books) {
            book.display();
        }
       }
       void issuebook(){
            int bookid, userid;
            cout << "Enter book ID to issue: ";
            cin >> bookid;
            cout << "Enter user ID: ";
            cin >> userid;
            for(auto&book:books){
                if(book.getid()==bookid && !book.isissued()){
                    book.issue();
                    for(auto&user:users){
                        if(user.getid()==userid){
                            user.issuebook(bookid);
                            cout<<"book issued successfully"<<endl;
                            return;
                        }
                    }
                }
       }
    }
    void returnbook(){
        int bookid, userid;
        cout << "Enter book ID to return: ";
        cin >> bookid;
        cout << "Enter user ID: ";
        cin >> userid;
        for(auto&book:books){
            if(book.getid()==bookid && book.isissued()){
                book.returnbook();
                for(auto&user:users){
                    if(user.getid()==userid){
                        user.returnbook(bookid);
                        savebook();
                        cout<<"book returned successfully"<<endl;
                        return;
                    }
                }
            }
       }
       cout<<"book not found or not issued"<<endl;
    }

};
int main() {
    libary lib;
    lib.loadbook();
    lib.loaduser();
    int choice;
    do {
        cout << "\nLibrary Management System\n";
        cout << "1. Add Book\n";
        cout << "2. Add User\n";
        cout << "3. Display Books\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch(choice) {
            case 1:
                lib.addbook();
                break;
            case 2:
                lib.adduser();
                break;
            case 3:
                lib.displaybooks();
                break;
            case 4:
                lib.issuebook();
                break;
            case 5:
                lib.returnbook();
                break;
            case 6:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while(choice != 6);
    return 0;
}