#include<iostream>
#include<conio.h>
#include<stdio.h>
#include<fstream>
#include <vector>
#include <algorithm> 
#include<windows.h>
#include<iomanip>
#include <ctime> 
using namespace std;
class book {
    public:
    int id, quantity,rack;
 	string name,publication;
 	  string purchaseDate, saleDate; 
 	double price;
    void main_menu();
    void Add_new_book();
    void Issue_book();
    void Search_book();
    void Modify_book();
    void Display_all_books();
    void Delete_book(); 
    void exit();

   };
void book::main_menu(){
    book bs;
    int ch;
    do{
        system("cls"); 
        cout << "\t\t\t\t  ||=====================================================||" << endl;
        cout << "\t\t\t\t  ||                                                     ||" << endl;
        cout << "\t\t\t\t  ||   WELCOME TO BOOKSHOP MANAGEMENT SYSTEM             ||" << endl;
        cout << "\t\t\t\t  ||=====================================================||" << endl;
        cout << "\t\t\t\t  ||  1. Add new book                                    ||" << endl;
        cout << "\t\t\t\t  ||  2. Issue book                                      ||" << endl;
        cout << "\t\t\t\t  ||  3. Search book                                     ||" << endl;
        cout << "\t\t\t\t  ||  4. Modify book                                     ||" << endl;
        cout << "\t\t\t\t  ||  5. Display all books                               ||" << endl;
        cout << "\t\t\t\t  ||  6. Delete book                                     ||" << endl;
        cout << "\t\t\t\t  ||  7. Exit                                            ||" << endl;
        cout << "\t\t\t\t  ||=====================================================||" << endl;
        cout << "   ENTER YOUR CHOICE    " << endl;
        cin >> ch;
         system("cls");
        switch (ch) {
            case 1:
            Add_new_book();
            break;
            case 2:
            Issue_book();
            break;
            case 3:
            Search_book();
            break;
            case 4:
            Modify_book();
            break;
            case 5:
            Display_all_books();
            break;
            case 6:
            Delete_book();
            break;
            case 7:
            bs.exit(); 
            break;
            default: cout << "INVALID INPUT.\n";
            getch();

        }
    } while(true);
    }
    
void book::Add_new_book() {
    cout << "Enter book ID: ";
    cin >> id;

    bool id_duplicate = false;
    bool rack_duplicate = false;

    ifstream file("book.dat", ios::in);

    int temp_id, temp_rack;
    string temp_name, temp_publication;
    int temp_quantity;
    float temp_price;
    while (file >> temp_id >> temp_name >> temp_quantity >> temp_publication >> temp_price >> temp_rack) {
        if (temp_id == id) {
            id_duplicate = true;
        }
    }
    file.close();

    if (id_duplicate) {
        cout << "Book ID already exists. Cannot add.\n";
        system("pause");
        return;
    }

    cout << "Enter Book name: ";
    cin >> name;
    cout << "Enter quantity: ";
    cin >> quantity;
    cout << "Enter Publication: ";
    cin >> publication;
    cout << "Enter price per piece: ";
    cin >> price;
    do {
        cout << "Enter rack no.: ";
        cin >> rack;

        ifstream rack_file("book.dat", ios::in);
        while (rack_file >> temp_id >> temp_name >> temp_quantity >> temp_publication >> temp_price >> temp_rack) {
            if (temp_rack == rack) {
                rack_duplicate = true;
                break;
            }
        }
        rack_file.close();

        if (rack_duplicate) {
            cout << "Rack number already in use. Choose a different rack number.\n";
            rack_duplicate = false; 
        } else {
            break;
        }
    } while (true);
    ofstream outfile("book.dat", ios::app);
    outfile << id << " " << name << " " << quantity << " " << publication << " " << price << " " << rack << endl;
    outfile.close();

    cout << "Book added successfully!!\n";
    system("pause");
}
void book::Issue_book() {
    std::string name, publication;
    int choice, test = 0, temp_id, id, quantity, newquantity, rack;
    double price, totalprice;
    string purchaseDate, saleDate; 
    ifstream file1;
    ofstream file2;
    file1.open("book.dat");
    file2.open("newbook.dat");
    std::ofstream purchaseBill("purchase_bill.txt", std::ios::app);
    std::ofstream sellBill("sell_bill.txt", std::ios::app);

    cout << "Enter ID to issue book: ";
    cin >> temp_id;

    while (file1 >> id >> name >> quantity >> publication >> price >> rack) {
        if (temp_id == id) {
            test = 1;
            cout << "Book found!" << endl;
            cout << "1. Purchase" << endl;
            cout << "2. Sell" << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            cin.ignore();

            if (choice == 1) {
                cout << "Enter the quantity to purchase: ";
                cin >> newquantity;
                cout << "Enter purchase date (yyyy/mm/dd): ";
                cin >> purchaseDate; 

                quantity += newquantity;
                file2 << id << "\t" << name << "\t" << quantity << "\t" << publication << "\t" << price << "\t" << rack << endl;
                cout << "Purchased books successfully!!";
                getch();
                system("cls");
                totalprice = newquantity * price;
                cout << "\t\t\t\t\t\t***Purchased Bill***\n\n\n";
                cout << setw(15) << "BookID";
                cout << setw(20) << "BookName";
                cout << setw(20) << "QuantityPurchased";
                cout << setw(20) << "PricePerPiece";
                cout << setw(20) << "TotalPrice";
                cout << setw(20) << "PurchaseDate\n"; 
                cout << setw(15) << id;
                cout << setw(20) << name;
                cout << setw(15) << newquantity;
    
                cout << setw(17) << price;
                cout << setw(22) << totalprice;
                cout << setw(20) << purchaseDate;
                cout << "\n\n\t\t\tPurchased Bill prepared successfully!!!";
            }
            else if (choice == 2) {
                cout << "Enter the quantity to sell: ";
                cin >> newquantity;
                if (newquantity <= quantity){
                cout << "Enter sale date (yyyy/mm/dd): ";
                cin >> saleDate; 
                    quantity -= newquantity;
                    file2 << id << "\t" << name << "\t" << quantity << "\t" << publication << "\t" << price << "\t" << rack << endl;
                    cout << "Sold books successfully!!";
                    getch();
                    system("cls");
                    totalprice = newquantity * price;
                    cout << "\t\t\t\t\t\t***Sold Bill***\n\n\n";
                    cout << setw(15) << "BookID";
                    cout << setw(20) << "BookName";
                    cout << setw(20) << "QuantitySold";
                    cout << setw(20) << "PricePerPiece";
                    cout << setw(20) << "TotalPrice";
                    cout << setw(20) << "SaleDate\n"; 
                    cout << setw(15) << id;
                    cout << setw(20) << name;
                    cout << setw(15) << newquantity;
                    cout << setw(17) << price;
                    cout << setw(22) << totalprice;
                    cout << setw(20) << saleDate; 
                    cout << "\n\n\t\t\tSold Bill prepared successfully!!!";
                }
                else {
                    file2 << id << "\t" << name << "\t" << quantity << "\t" << publication << "\t" << price << "\t" << rack << endl;
                    cout << "Not enough stock to sell!!" << endl;
                }
            }
            else {
                file2 << id << "\t" << name << "\t" << quantity << "\t" << publication << "\t" << price << "\t" << rack << endl;
            }
        } else {
            file2 << id << "\t" << name << "\t" << quantity << "\t" << publication << "\t" << price << "\t" << rack << endl;
        }
    }
    getch();
    file1.close();
    file2.close();
    purchaseBill.close();
    sellBill.close();
    remove("book.dat");
    rename("newbook.dat", "book.dat");

    if (test == 0) {
        cout << "!!Book ID " << temp_id << " not found!!" << endl;
    }

    getch();
}

void book::Search_book() {
  	string name,publication , check_name, check_publication;
    int id, check_id, quantity, rack,choice;
    bool found = false;
    float price;
    
    ifstream file("book.dat");

    if (!file) {
        cout << "Error opening file!" << endl;
        return;
    }
    do {
    cout <<setw(30)<<"\t\t\t||==============================||\n";
    cout <<setw(30)<<"\t\t\t||       ***Search Book***      ||\n";
    cout <<setw(30)<<"\t\t\t||==============================||\n";
    cout <<setw(40)<<"Search by:\n";
    cout <<setw(40)<<"1. Book ID\n";
    cout <<setw(42)<<"2. Book Name\n";
    cout <<setw(44)<<"3. Publication\n";
    cout <<setw(50)<<"Enter your choice (1-3): ";
    cin >> choice;
    switch (choice) {
        case 1: {
            cout << "\nEnter Book ID: ";
            cin >> check_id;
            system("cls");
            while (file >> id >> name >> quantity >> publication >> price >> rack) {
                if (check_id == id) {
                    found = true;
                    cout <<"\n***Book details by book ID***:\n";
                    cout <<"Book ID: " << id << endl;
                    cout <<"Book Name: " << name << endl;
                    cout <<"Quantity: " << quantity << endl;
                    cout <<"Publication: " << publication << endl;
                    cout <<"Price: " << price << endl;
                    cout <<"Rack Number: " << rack << endl;
                    getch();
                    break;
                }
            }
            break;
        }
        case 2:{
            cout << "\nEnter Book Name: ";
            cin.ignore();
            getline(cin, check_name);
            system("cls");
            while (file >> id >> name >> quantity >> publication >> price >> rack) {
                if (check_name == name) {
                    found = true;
                    cout << "\n***Book details by book name***:\n";
                    cout << "Book ID: " << id << endl;
                    cout << "Book Name: " << name << endl;
                    cout << "Quantity: " << quantity << endl;
                    cout << "Publication: " << publication << endl;
                    cout << "Price: " << price << endl;
                    cout << "Rack Number: " << rack << endl;
                    getch();
                }
            }
            break;
        }
        case 3:{
            cout << "\nEnter Publication: ";
            cin.ignore();
            getline(cin, check_publication);
            system("cls");
            while (file >> id >> name >> quantity >> publication >> price >> rack) {
                if (check_publication == publication) {
                    found = true;
                    cout << "\n***Book details by publication***:\n";
                    cout << "Book ID: " << id << endl;
                    cout << "Book Name: " << name << endl;
                    cout << "Quantity: " << quantity << endl;
                    cout << "Publication: " << publication << endl;
                    cout << "Price: " << price << endl;
                    cout << "Rack Number: " << rack << endl;
                    getch();
                }
            }
            break;
        }
        default:
            system("cls");
            cout << "Invalid choice. Please try again.\n";
            break;
    }
} while (choice < 1 || choice > 3);
  if (! found && choice >= 1 && choice <= 3)
  {cout <<"\n!! No matching book found!!";
    getch();
    }

    file.close();
}     
   
void book::Modify_book() {
    int choice, test = 0, check_id, newrack, quantity, id, rack;
    float price, newprice;
    string name, publication;

    ifstream file1("book.dat");
    ofstream file2("newbook.dat");

    cout << "Enter ID to modify book\n";
    cin >> check_id;

    if (!file1.is_open() || !file2.is_open()) {
        cout << "Error opening file!\n";
        return;
    }

    while (file1 >> id >> name >> quantity >> publication >> price >> rack) {
        if (check_id == id) {
            test = 1;
            cout << "Which information do you want to modify?\n1. Rack no.\n2. Price\nEnter your choice: ";
            cin >> choice;

            if (choice == 1) {
                bool valid_rack = false;

                while (!valid_rack) {
                    cout << "\nEnter the new rack no.:";
                    cin >> newrack;
                    ifstream file_check("book.dat");
                    bool rack_exists = false;

                    int temp_id, temp_quantity, temp_rack;
                    float temp_price;
                    string temp_name, temp_publication;

                    while (file_check >> temp_id >> temp_name >> temp_quantity >> temp_publication >> temp_price >> temp_rack) {
                        if (newrack == temp_rack) {
                            rack_exists = true;
                            break;
                        }
                    }
                    file_check.close();

                    if (rack_exists) {
                        cout << "!!Rack number already exists!! Please enter a different one.\n";
                    } else {
                        valid_rack = true;
                        file2 << id << "\t" << name << "\t" << quantity << "\t" << publication << "\t" << price << "\t" << newrack << endl;
                        cout << "!!Rack number updated successfully!!";
                        getch();
                    }
                }

            } else if (choice == 2) {
                cout << "\nEnter the new price:";
                cin >> newprice;
                file2 << id << "\t" << name << "\t" << quantity << "\t" << publication << "\t" << newprice << "\t" << rack << endl;
                cout << "!!Price updated successfully!!";
                getch();
            }

        } else {
            file2 << id << "\t" << name << "\t" << quantity << "\t" << publication << "\t" << price << "\t" << rack << endl;
        }
    }

    file1.close();
    file2.close();

    if (test != 1) {
        system("cls");
        cout << "\n!!Book not found!!\n";
        getch();
    } else {
        remove("book.dat");
        rename("newbook.dat", "book.dat");
    }
}

void book:: Display_all_books()
 {
 	system("cls");
 	
 	ifstream FILE ("book.dat");
 	if(!FILE){
 		cout<< "File does not exist\n";
 		return;
	 }
	 system("cls");
     cout<<setw(40)<<"======================================================================================\n";
	 cout<<setw(10)<<"BookID";
     cout<<setw(10)<<"BookName";
     cout<<setw(15)<<"Quantity";
     cout<<setw(15)<<"Publication";
     cout<<setw(15)<<"Priceperpiece";
     cout<<setw(15)<<"rack\n";
     cout<<setw(40)<<"=======================================================================================\n";
	 while (FILE>>id>>name>>quantity>>publication>>price>>rack){
	 cout<<setw(8)<<id<<setw(10)<<name<<setw(14)<<quantity<<setw(14)<<publication<<setw(14)<<price<<setw(14)<<rack<<endl;
     cout<<setw(40)<<"=======================================================================================\n";
	 }
    system("pause"); 
    FILE.close();
  }
  void book::Delete_book() {
    string name;
    int id, check_id, quantity, test = 0;
    float price;
    
    ifstream f1("book.dat");
    ofstream f2("newbook.dat");

    if (!f1) {
        cout << "Error opening the file book.dat" << endl;
        return;
    }
    if (!f2) {
        cout << "Error opening the file newbook.dat" << endl;
        return;
    }

    cout << "Enter ID to delete book:" << endl;
    cin >> check_id;

    while (f1 >> id >> name >> quantity>> publication >> price>>rack) {
        if (check_id != id) {
            f2 << id << "\t" << name << "\t" << quantity << "\t" << publication<<"\t" << price <<"\t"<<rack<< endl;
        } else {
            cout << "!!Book Deleted Successfully!!" << endl;
            test++;
        }
    }

    f1.close();
    f2.close();

    if (remove("book.dat") != 0) {
        cout << "Error deleting the original file." << endl;
    } else {
        if (rename("newbook.dat", "book.dat") != 0) {
            cout << "Error renaming the new file." << endl;
        }
    }

    if (test == 0) {
        cout << "Book not found" << endl;
    }
     system("pause");
}
void book::exit(){
    cout << "Exiting.....\n"<<endl;
system("pause");
}


int main(){
    book bs;

    system("cls");
    char ch;
    string username,password;
    
    while(true){
    	cout<<"\t\t\t\t***WELCOME TO BOOKSHOP MANAGEMENT SYSTEM***"<<endl<<endl;       
        cout<<"\n\t\t\t\tEnter your username: ";
        username.clear();
        ch=getch();
        while(ch!=13)
        {
            username.push_back(ch);
            cout<<"*";
            ch=getch();
        }
        cout<<endl;
        cout<<"\t\t\t\tEnter your password: ";
        password.clear();
        ch=getch();
        while(ch!=13)
        {
            password.push_back(ch);
            cout<<"*";
            ch=getch();
        }
        if(username=="bsms"&& password=="123")
        {   cout<<"\n\n\nLogin successfull!!";
            getch();
            bs.main_menu();
        }
        else
        {   system("cls");
            cout<<"\nInvalid username or password"<<endl;
        }
    }
    return 0;
}
