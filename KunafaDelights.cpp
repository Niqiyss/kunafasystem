// KunafaDelights.cpp : This file contains the 'main' function. Program execution begins and ends there.
// Run program: Ctrl + F5 or Debug > Start Without Debugging menu

// Debug program: F5 or Debug > Start Debugging menu
//   1. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   2. In the future, to open this project again, go to File > Open > Project and select the .sln file


#include <iostream>
#include <mysql/jdbc.h>
#include <string>
#include <mysql.h> // MySQL library installed
#include <conio.h> // For _getch()
#include <windows.h> 
#include <iomanip> 
#include <vector> 
#include <cstdlib> 
#include <sstream> 
#include <chrono>
#include <thread>
#include <algorithm>
#include <limits> 
#include <set>
#include <regex>
#include <ctime>


using namespace std;


MYSQL* conn;
MYSQL_ROW row;
MYSQL_RES* res;

int qstate;
int UserID;


class db_response
{
public:
    static void ConnectionFunction()
    {
        conn = mysql_init(0);
        if (conn)
            cout << "\n   Database Connected" << endl;
        else
            cout << "   Failed To Connect!" << endl;

        conn = mysql_real_connect(conn, "localhost", "root", "", "kunafa_delights", 3306, NULL, 0);
        if (conn)
            cout << "   Database Successfully Connected To MySql" << endl;
        else
            cout << "   Failed To Connect!" << endl;
    }
};

// All Function 
void MainPage();
void AdminLogin();
void AdminMenu();
void ManageMenu();
void Kunafa();
void NewKunafa();
void EditKunafa();
void DeleteKunafa();
void NewAddOn();
void AddOn();
void EditAddOn();
void DeleteAddOn();
void RegisterStaff();
void ViewStaff();
void DeleteStaff();
void Reports();
void AllOrders();
void displayMonthlySales();


void StaffLogin();
void StaffMenu(int staffID);
void ViewUnassignedOrders();
void ViewAssignedOrders(int staffID);
void UpdateOrderStatus(int staffID, int selectedOrderID);
void UpdateDeliveryStatus(int staffID, int selectedOrderID);


void CustMainMenu();
void CustRegister();
void CustLogin();
void CustMenu();
void ViewKunafa();
void NewOrder();
void CancelOrder();
void OrderCust();
void Payment();
void Receipt(int OrdersID);




int main() {
    system("cls");
    system("title Kunafa Delights System");

    db_response::ConnectionFunction();

    while (true) {
        MainPage();
    }
    return 0;
}


string get_password() {
    string Password;
    char ch;

    cout << "\n\t\tEnter Password: ";
    while ((ch = _getch()) != 13) {
        if (ch == 8) {
            if (!Password.empty()) {
                Password.pop_back();
                cout << "\b \b"; // Move back, print space, move back again
            }
        }
        else {
            Password += ch;
            cout << '*';
        }
    }
    cout << endl;
    return Password;
}


// Validation ContactNo
bool isValidContactNumber(const string& contact) {

    if (contact.length() == 10 || contact.length() == 11) {
        for (char c : contact) {
            if (!isdigit(c)) {
                return false;
            }
        }
        return true;
    }
    return false;
}

//Validation password
bool isValidPassword(const string& password) {
    return password.length() >= 6;
}

//validation name
bool isValidName(const string& name) {
    for (char c : name) {
        if (isdigit(c)) {
            return false;
        }
    }
    return true;
}


double GetKunafaPrice(int KunafaID) {
    string query = "SELECT Price FROM kunafa WHERE KunafaID = " + to_string(KunafaID);
    int qstate = mysql_query(conn, query.c_str());
    if (qstate != 0) {
        cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
        return 0.0;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res) {
        MYSQL_ROW row = mysql_fetch_row(res);
        if (row) {
            double price = atof(row[0]);
            mysql_free_result(res);
            return price;
        }
        mysql_free_result(res);
    }
    return 0.0;
}

double GetAddOnPrice(int AddOnID) {
    string query = "SELECT Price FROM add_on WHERE AddOnID = " + to_string(AddOnID);
    int qstate = mysql_query(conn, query.c_str());
    if (qstate != 0) {
        cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
        return 0.0;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res) {
        MYSQL_ROW row = mysql_fetch_row(res);
        if (row) {
            double price = atof(row[0]);
            mysql_free_result(res);
            return price;
        }
        mysql_free_result(res);
    }
    return 0.0;
}



bool IsValidKunafaID(int kunafaID) {
    string query = "SELECT COUNT(*) FROM kunafa WHERE KunafaID = " + to_string(kunafaID);
    if (mysql_query(conn, query.c_str())) {
        cout << "Query Error: " << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == NULL) {
        cout << "Result Error: " << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_ROW row = mysql_fetch_row(result);
    int count = atoi(row[0]);
    mysql_free_result(result);

    return (count > 0);
}

bool IsValidAddOnID(int addOnID) {
    string query = "SELECT COUNT(*) FROM add_on WHERE AddOnID = " + to_string(addOnID);
    if (mysql_query(conn, query.c_str())) {
        cout << "Query Error: " << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if (result == NULL) {
        cout << "Result Error: " << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_ROW row = mysql_fetch_row(result);
    int count = atoi(row[0]);
    mysql_free_result(result);

    return (count > 0);
}


bool isValidTime(const string& time) {
    const regex pattern(R"((0?[1-9]|1[0-2]):([0-5][0-9])\s?(AM|PM|am|pm))");
    return regex_match(time, pattern);
}


string GetKunafaName(int KunafaID) {
    string query = "SELECT Kunafa_Name FROM kunafa WHERE KunafaID = " + to_string(KunafaID);
    int qstate = mysql_query(conn, query.c_str());
    if (qstate != 0) {
        cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
        return "";
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res) {
        MYSQL_ROW row = mysql_fetch_row(res);
        if (row) {
            string name = row[0] ? row[0] : "Unknown";
            mysql_free_result(res);
            return name;
        }
        mysql_free_result(res);
    }
    return "Unknown";
}

string GetAddOnName(int AddOnID) {
    string query = "SELECT AddOn_Name FROM add_on WHERE AddOnID = " + to_string(AddOnID);
    int qstate = mysql_query(conn, query.c_str());
    if (qstate != 0) {
        cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
        return "";
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res) {
        MYSQL_ROW row = mysql_fetch_row(res);
        if (row) {
            string name = row[0] ? row[0] : "Unknown";
            mysql_free_result(res);
            return name;
        }
        mysql_free_result(res);
    }
    return "Unknown";
}




void MainPage() {
    int role;
    cout << "\n\n\t ================================================================================================\n" << endl;
    cout << "\033[36m" << "\t\t\t\t       >>> WELCOME TO KUNAFA DELIGHTS SYSTEM <<< " << "\033[0m" << endl;
    cout << "\n\t ================================================================================================\n" << endl;
    cout << "\t\t\t\t\t  |1| Admin             |3| Customer " << endl;
    cout << "\t\t\t\t\t  |2| Staff             |4| Exit " << endl;
    cout << "\n\t ================================================================================================\n" << endl;
    cout << "\t\tPlease Choose Your Role: ";
    cin >> role;

    switch (role) {
    case 1:
        AdminLogin();
        break;
    case 2:
        StaffLogin();
        break;
    case 3:
        CustMainMenu();
        break;
    case 4:
        cout << "\n\t\tProgram Exiting...\n";
        exit(0);
    default:
        cout << "\033[31m" << "\n\t\tInvalid Option. Please choose between 1 - 4.\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        break;
    }
}


void AdminLogin() {
    string Username, Password;

    cout << "\033[32m" << "\n\n\n\t =========================================/  ADMIN LOGIN  /======================================" << "\033[0m" << endl;
    cout << "\n\t\tEnter Username: ";
    cin >> Username;

    if (Username.empty()) {
        cout << "\n\t\tUsername cannot be empty.\n";
        return;
    }

    Password = get_password();

    string checkUser_query = "SELECT AdminID FROM admin WHERE Username = '" + Username + "' AND Password = '" + Password + "'";
    const char* cu = checkUser_query.c_str();
    int qstate = mysql_query(conn, cu);

    if (!qstate) {
        res = mysql_store_result(conn);
        if (mysql_num_rows(res) == 1) {
            row = mysql_fetch_row(res);
            UserID = atoi(row[0]);
            system("cls");
            cout << "\n\n\t\t\t\t\t    WELCOME ADMIN, " << "\033[36m" << Username << "\033[0m" "!" << endl;
            AdminMenu();
        }
        else {
            cout << "\033[31m" << "\n\t\tIncorrect Username or Password. Try again.\n" << "\033[0m" << endl;
        }
    }
    else {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
    }
}


void AdminMenu() {

    int menu;
    cout << "\n\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t                                        >> ADMIN MENU <<                                " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t\t  |1| Manage Menu             |4| Delete Staff " << endl;
    cout << "\t\t\t\t  |2| Register Staff          |5| Reports " << endl;
    cout << "\t\t\t\t  |3| View All Staff          |6| Logout " << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\tPlease Enter Your Choice: ";
    cin >> menu;

    switch (menu) {
    case 1:
        ManageMenu();
        break;
    case 2:
        RegisterStaff();
        break;
    case 3:
        ViewStaff();
        break;
    case 4:
        DeleteStaff();
        break;
    case 5:
        Reports();
        break;
    case 6:
        cout << "\n\t\tYou have logged out successfully.\n";
        system("pause");
        system("cls");
        MainPage();
    default:
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose between 1 - 6\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        AdminMenu();
        break;
    }
}


void ManageMenu() {
    system("cls");

    int menu;
    cout << "\n\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t                                         >> MANAGE MENU <<                                           " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t\t  |1| Kunafa                  |3| Back " << endl;
    cout << "\t\t\t\t  |2| Add On                           " << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\tPlease Enter Your Choice: ";
    cin >> menu;

    switch (menu) {
    case 1:
        Kunafa();
        break;
    case 2:
        AddOn();
        break;
    case 3:
        system("cls");
        AdminMenu();
    default:
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose between 1 - 3.\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        ManageMenu();
        break;
    }
}


void Kunafa() {
    int menu;
    system("cls");

    cout << "\n\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t                                       >> MANAGE KUNAFA <<                              " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t\t  |1| Add New Kunafa             |3| Delete Kunafa " << endl;
    cout << "\t\t\t\t  |2| View/Edit Kunafa           |4| Back          " << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\tPlease Enter Your Choice: ";
    cin >> menu;

    switch (menu) {
    case 1:
        NewKunafa();
        break;
    case 2:
        EditKunafa();
        break;
    case 3:
        DeleteKunafa();
        break;
    case 4:
        system("cls");
        ManageMenu();
    default:
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose between 1 - 4.\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        Kunafa();
        break;
    }
}


void NewKunafa() {
    while (true) {
        system("cls");
        string Kunafa_Name, Price;
        char choose;

        cout << "\033[36m" << "\n\n\t -----------------------------------------/ ADD NEW KUNAFA /----------------------------------------\n" << "\033[0m" << endl;

        cout << "\t\tTo Back Press [0], To Add Press [1]: ";
        cin >> choose;

        if (choose == '0') {
            Kunafa();
            return;
        }
        else if (choose == '1') {
            cin.ignore();
            cout << "\n\t\tNew Kunafa Name: ";
            getline(cin, Kunafa_Name);


            if (Kunafa_Name.empty()) {
                cout << "\033[31m" << "\n\t\tKunafa Name cannot be empty!" << "\033[0m" << endl;
                system("pause");
                continue;
            }

            for (char c : Kunafa_Name) {
                if (!isalpha(c) && c != ' ') {
                    cout << "\033[31m" << "\n\t\tError: Kunafa Name can only contain letters and spaces." << "\033[0m" << endl;
                    system("pause");
                    NewKunafa();
                    return;
                }
            }

            cout << "\n\t\tPrice: RM ";
            getline(cin, Price);

            try {
                float priceValue = stof(Price);
                if (priceValue < 0) {
                    throw invalid_argument("Price cannot be negative.");
                }

                string insert_query = "INSERT INTO kunafa (Kunafa_Name, Price) VALUES ('" + Kunafa_Name + "','" + Price + "')";
                const char* q = insert_query.c_str();
                qstate = mysql_query(conn, q);

                if (!qstate) {
                    cout << endl << "\n\t\tNew Kunafa Successfully Added" << endl;
                }
                else {
                    cout << "\n\t\tError Adding New Kunafa: " << mysql_error(conn) << endl;
                }
            }
            catch (const invalid_argument& e) {
                cout << "\n\t\tInvalid Price: " << e.what() << endl;
            }
            catch (const out_of_range& e) {
                cout << "\n\t\tPrice is out of range." << endl;
            }
            catch (...) {
                cout << "\n\t\tError: Invalid input for price." << endl;
            }

            cout << "\n\t\tDo You Want to Add Another Kunafa? (y/n): ";
            cin >> choose;

            if (choose == 'n' || choose == 'N') {
                EditKunafa();
                return;
            }
        }
        else {
            cout << "\033[31m" << "\n\t\tInvalid Choice. Please enter [0] or [1] only\n" << "\033[0m" << endl;
            system("pause");
            NewKunafa();
            return;
        }
    }
}


void EditKunafa() {
    system("cls");
    string KunafaID, data;
    int choose;

    while (true) {
        cout << "\033[36m" << "\n\n\t -----------------------------------------/ VIEW / EDIT KUNAFA /----------------------------------------\n" << "\033[0m" << endl;

        qstate = mysql_query(conn, "SELECT KunafaID, Kunafa_Name, Price FROM kunafa");

        if (!qstate) {
            cout << setw(30) << " KUNAFA ID" << setw(30) << " KUNAFA " << setw(30) << " PRICE" << endl;
            cout << "\t ------------------------------------------------------------------------------------------------\n" << endl;
            res = mysql_store_result(conn);
            while (row = mysql_fetch_row(res)) {
                cout << setw(25) << row[0] << setw(45) << row[1] << setw(20) << row[2] << endl;
            }
            cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
            cout << "\t\tTo Back Press [0], To Edit Press [1]: ";
            cin >> choose;

            if (choose == 0) {
                Kunafa();
                return;
            }
            else if (choose == 1) {
                cout << "\n\t\tChoose Kunafa ID: ";
                cin >> KunafaID;

                string check_query = "SELECT COUNT(*) FROM kunafa WHERE KunafaID = '" + KunafaID + "'";
                const char* check_q = check_query.c_str();
                qstate = mysql_query(conn, check_q);

                if (!qstate) {
                    MYSQL_RES* check_res = mysql_store_result(conn);
                    MYSQL_ROW check_row = mysql_fetch_row(check_res);
                    int count = atoi(check_row[0]);

                    if (count == 0) {
                        cout << "\033[31m" << "\n\t\tInvalid Kunafa ID! Please enter a valid ID." << "\033[0m" << endl;
                        mysql_free_result(check_res);
                        continue;
                    }
                    mysql_free_result(check_res);
                }
                else {
                    cout << "\n\t\tError checking Kunafa ID!" << endl;
                    continue;
                }

                cout << "\033[32m" << "\n\t -------------------------------/ EDIT OPTIONS /-------------------------------\n" << "\033[0m" << endl;
                cout << "\t\t|1| Kunafa Name" << endl;
                cout << "\t\t|2| Price\n" << endl;
                cout << "\t\tChoose 1 or 2: ";
                cin >> choose;

                cin.ignore();

                if (choose == 1) {
                    cout << "\n\t\tNew Kunafa Name: ";
                    getline(cin, data);

                    if (data.empty()) {
                        cout << "\033[31m" << "\n\t\tKunafa Name cannot be empty." << "\033[0m" << endl;
                        system("pause");
                        continue;
                    }

                    for (char c : data) {
                        if (!isalpha(c) && c != ' ') {
                            cout << "\033[31m" << "\n\t\tKunafa Name can only contain letters and spaces." << "\033[0m" << endl;
                            system("pause");
                            EditKunafa();
                            return;
                        }
                    }

                    string update_query = "UPDATE kunafa SET Kunafa_Name = '" + data + "' WHERE KunafaID = '" + KunafaID + "'";
                    const char* q = update_query.c_str();
                    qstate = mysql_query(conn, q);
                    if (!qstate)
                        cout << "\n\t\tKunafa Name updated successfully!" << endl;
                    else
                        cout << "\n\t\tError updating Kunafa Name!" << endl;
                }
                else if (choose == 2) {
                    cout << "\n\t\tNew Kunafa Price: RM ";
                    getline(cin, data);
                    string update_query = "UPDATE kunafa SET Price = '" + data + "' WHERE KunafaID = '" + KunafaID + "'";
                    const char* q = update_query.c_str();
                    qstate = mysql_query(conn, q);
                    if (!qstate)
                        cout << "\n\t\tKunafa Price Updated!" << endl;
                    else
                        cout << "\n\t\tError Updating Kunafa Price!" << endl;
                }
                else {
                    cout << "\n\t\tInvalid Choice!" << endl;
                }
            }
            else {
                cout << "\033[31m" << "\n\t\tInvalid Choice! Please enter [0] or [1] only" << "\033[0m" << endl;
            }
        }
        else {
            cout << "\n\t\tError In Retrieving Kunafa Data!" << endl;
        }
        cout << "\n\t\tWant To Make Another Edit? (Press [0] To Back, Press [1] to Edit): ";
        cin >> choose;
        if (choose == 0) {
            Kunafa();
            break;
        }
        system("cls");
    }
}


void DeleteKunafa() {
    system("cls");
    int KunafaID, choose;

    cout << "\033[36m" << "\n\n\t -------------------------------------/ DELETE KUNAFA /------------------------------------------\n" << "\033[0m" << endl;

    int qstate = mysql_query(conn, "SELECT KunafaID, Kunafa_Name, Price FROM kunafa");
    if (!qstate) {
        cout << setw(30) << " KUNAFA ID" << setw(30) << " KUNAFA " << setw(30) << " PRICE" << endl;
        cout << "\t ------------------------------------------------------------------------------------------------\n" << endl;
        res = mysql_store_result(conn);
        while (row = mysql_fetch_row(res)) {
            cout << setw(25) << row[0] << setw(45) << row[1] << setw(20) << row[2] << endl;
        }
        cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    }
    else {
        cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
        return;
    }

    cout << "\t\tTo Back Press [0], To Delete Press [1]: ";
    cin >> choose;

    if (choose == 0) {
        cout << "\n\t\tDeletion Cancelled.\n";
        system("pause");
        Kunafa();
        return;
    }
    else if (choose == 1) {
        cout << "\n\t\tEnter Kunafa ID To Delete: ";
        cin >> KunafaID;

        string check_query = "SELECT COUNT(*) FROM kunafa WHERE KunafaID = " + to_string(KunafaID);
        const char* check_q = check_query.c_str();
        qstate = mysql_query(conn, check_q);

        if (!qstate) {
            MYSQL_RES* check_res = mysql_store_result(conn);
            MYSQL_ROW check_row = mysql_fetch_row(check_res);
            int count = atoi(check_row[0]);

            if (count == 0) {

                cout << "\033[31m" << "\n\t\tInvalid Kunafa ID! Please enter a valid ID." << "\033[0m" << endl;
                mysql_free_result(check_res);
                system("pause");
                DeleteKunafa();
                return;
            }
            mysql_free_result(check_res);
        }
        else {
            cout << "\n\t\tError checking Kunafa ID!" << endl;
            system("pause");
            Kunafa();
            return;
        }

        char confirmation;
        cout << "\n\t\tAre You Sure To Delete ID " << "\033[36m" << KunafaID << "\033[0m" << "? (y/n): ";
        cin >> confirmation;

        if (tolower(confirmation) == 'y') {
            string delete_query = "DELETE FROM kunafa WHERE KunafaID = " + to_string(KunafaID);
            const char* q = delete_query.c_str();
            qstate = mysql_query(conn, q);

            if (!qstate) {
                if (mysql_affected_rows(conn) > 0) {
                    cout << "\n\t\tKunafaID " << "\033[36m" << KunafaID << "\033[0m" << " Deleted\n\n\t\t";
                }
                else {
                    cout << "\n\t\tID Not Found: " << "\033[36m" << KunafaID << "\033[0m" << " \n\n\t\t";
                }
            }
            else {
                cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
            }
        }
        else {
            cout << "\n\t\tDeletion Cancelled.\n\n\t\t";
        }
    }
    else {
        cout << "\033[31m" << "\n\t\tInvalid choice. Please enter [0] or [1] only.\n" << "\033[0m" << endl;
    }

    system("pause");
    DeleteKunafa();
}


void AddOn() {
    int menu;
    system("cls");

    cout << "\n\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t                                       >> MANAGE ADD ON <<                         " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t\t  |1| Add New Add On             |3| Delete Add On " << endl;
    cout << "\t\t\t\t  |2| View/Edit Add On           |4| Back          " << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\tPlease Enter Your Choice: ";
    cin >> menu;

    switch (menu) {
    case 1:
        NewAddOn();
        break;
    case 2:
        EditAddOn();
        break;
    case 3:
        DeleteAddOn();
        break;
    case 4:
        ManageMenu();
    default:
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose between 1 - 4\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        AddOn();
        break;
    }
}


void NewAddOn() {
    while (true) {
        system("cls");
        string AddOn_Name, Price;
        char choose;

        cout << "\033[36m" << "\n\n\t -----------------------------------------/ ADD NEW ADD ON /----------------------------------------\n" << "\033[0m" << endl;

        cout << "\t\tTo Back Press [0], To Add Press [1]: ";
        cin >> choose;

        if (choose == '0') {
            AddOn();
            return;
        }
        else if (choose == '1') {
            cin.ignore();
            cout << "\n\t\tNew Add On Name: ";
            getline(cin, AddOn_Name);

            cout << "\n\t\tPrice: RM ";
            getline(cin, Price);

            try {
                float priceValue = stof(Price);
                if (priceValue < 0) {
                    throw invalid_argument("Price cannot be negative.");
                }

                string insert_query = "INSERT INTO add_on (AddOn_Name, Price) VALUES ('" + AddOn_Name + "','" + Price + "')";
                const char* q = insert_query.c_str();
                qstate = mysql_query(conn, q);

                if (!qstate) {
                    cout << endl << "\n\t\tNew Add On Successfully Added" << endl;
                }
                else {
                    cout << "\n\t\tError Adding New Add On: " << mysql_error(conn) << endl;
                }
            }
            catch (const invalid_argument& e) {
                cout << "\n\t\tInvalid Price: " << e.what() << endl;
            }
            catch (const out_of_range& e) {
                cout << "\n\t\tPrice is out of range." << endl;
            }
            catch (...) {
                cout << "\n\t\tError: Invalid input for price." << endl;
            }

            cout << "\n\t\tAdd Another Add On? (y/n): ";
            cin >> choose;

            if (choose == 'n' || choose == 'N') {
                EditAddOn();
                return;
            }
        }
        else {
            cout << "\033[31m" << "\n\t\tInvalid choice. Please enter [0] or [1] only.\n" << "\033[0m" << endl;
            system("pause");
            continue;
        }
    }
}


void EditAddOn() {
    system("cls");
    string AddOnID, data;
    int choose;

    while (true) {
        cout << "\033[36m" << "\n\n\t -----------------------------------------/ VIEW / EDIT ADD ON /----------------------------------------\n\n" << "\033[0m" << endl;

        qstate = mysql_query(conn, "SELECT AddOnID, AddOn_Name, Price FROM add_on");

        if (!qstate) {
            cout << setw(30) << " ID" << setw(30) << " ADD ON " << setw(30) << " PRICE" << endl;
            cout << "\t ------------------------------------------------------------------------------------------------\n" << endl;
            res = mysql_store_result(conn);
            while (row = mysql_fetch_row(res)) {
                cout << setw(30) << row[0] << setw(36) << row[1] << setw(20) << row[2] << endl;
            }
            cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
            cout << "\t\tTo Back Press [0], To Edit Press [1]: ";
            cin >> choose;

            if (choose == 0) {
                AddOn();
                return;
            }
            else if (choose == 1) {
                cout << "\n\t\tChoose Add On ID: ";
                cin >> AddOnID;

                string check_query = "SELECT COUNT(*) FROM add_on WHERE AddOnID = '" + AddOnID + "'";
                const char* check_q = check_query.c_str();
                qstate = mysql_query(conn, check_q);

                if (!qstate) {
                    MYSQL_RES* check_res = mysql_store_result(conn);
                    MYSQL_ROW check_row = mysql_fetch_row(check_res);
                    int count = atoi(check_row[0]);

                    if (count == 0) {
                        cout << "\n\t\tInvalid Add On ID! Please enter a valid ID." << endl;
                        mysql_free_result(check_res);
                        continue;
                    }
                    mysql_free_result(check_res);
                }
                else {
                    cout << "\n\t\tError checking Add On ID!" << endl;
                    continue;
                }

                cout << "\033[32m" << "\n\t -------------------------------/ EDIT OPTIONS /-------------------------------\n" << "\033[0m" << endl;
                cout << "\t\t|1| Add On Name" << endl;
                cout << "\t\t|2| Price\n" << endl;
                cout << "\t\tChoose 1 or 2: ";
                cin >> choose;

                cin.ignore();

                if (choose == 1) {
                    cout << "\n\t\tNew Add On Name: ";
                    getline(cin, data);
                    string update_query = "UPDATE add_on SET AddOn_Name = '" + data + "' WHERE AddOnID = '" + AddOnID + "'";
                    const char* q = update_query.c_str();
                    qstate = mysql_query(conn, q);
                    if (!qstate)
                        cout << "\n\t\tAdd On Name updated successfully!" << endl;
                    else
                        cout << "\n\t\tError updating Add On Name!" << endl;
                }
                else if (choose == 2) {
                    cout << "\n\t\tNew Add On Price: RM ";
                    getline(cin, data);
                    string update_query = "UPDATE add_on SET Price = '" + data + "' WHERE AddOnID = '" + AddOnID + "'";
                    const char* q = update_query.c_str();
                    qstate = mysql_query(conn, q);
                    if (!qstate)
                        cout << "\n\t\tAdd On Price Updated!" << endl;
                    else
                        cout << "\n\t\tError Updating Add On Price!" << endl;
                }
                else {
                    cout << "\n\t\tInvalid Choice!" << endl;
                }
            }
            else {
                cout << "\n\t\tInvalid Choice!" << endl;
            }
        }
        else {
            cout << "\n\t\tError In Retrieving Add On!" << endl;
        }
        cout << "\n\t\tWant To Make Another Edit? (Press 0 To Back, Press 1 to Edit): ";
        cin >> choose;
        if (choose == 0) {
            AddOn();
            break;
        }
        system("cls");
    }
}


void DeleteAddOn() {
    system("cls");
    int AddOnID;
    int choose;

    cout << "\033[36m" << "\n\n\t -------------------------------------/ DELETE ADD ON /-------------------------------------------\n" << "\033[0m" << endl;

    int qstate = mysql_query(conn, "SELECT AddOnID, AddOn_Name, Price FROM add_on");

    if (!qstate) {
        cout << setw(30) << "ID" << setw(33) << " ADD ON " << setw(23) << " PRICE" << endl;
        cout << "\n\t -----------------------------------------------------------------------------------------------\n" << endl;
        res = mysql_store_result(conn);
        while (row = mysql_fetch_row(res))
        {
            cout << setw(30) << row[0] << setw(36) << row[1] << setw(20) << row[2] << endl;
        }
        cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    }
    else {
        cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
        return;
    }

    cout << "\t\tTo Cancel Press [0], To Delete Press [1]: ";
    cin >> choose;

    if (choose == 0) {
        cout << "\n\t\tDeletion Cancelled.\n";
        system("pause");
        AddOn();
        return;
    }
    else if (choose == 1) {
        cout << "\n\t\tEnter Add On ID To Delete: ";
        cin >> AddOnID;

        string check_query = "SELECT COUNT(*) FROM add_on WHERE AddOnID = " + to_string(AddOnID);
        const char* check_q = check_query.c_str();
        qstate = mysql_query(conn, check_q);

        if (!qstate) {
            MYSQL_RES* check_res = mysql_store_result(conn);
            MYSQL_ROW check_row = mysql_fetch_row(check_res);
            int count = atoi(check_row[0]);

            if (count == 0) {
                cout << "\033[31m" << "\n\t\tInvalid Add On ID! Please enter a valid ID." << "\033[0m" << endl;
                mysql_free_result(check_res);
                system("pause");
                DeleteAddOn();
                return;
            }
            mysql_free_result(check_res);
        }
        else {
            cout << "\n\t\tError checking Add On ID!" << endl;
            system("pause");
            AddOn();
            return;
        }

        char confirmation;
        cout << "\n\t\tAre You Sure To Delete Add On ID " << "\033[36m" << AddOnID << "\033[0m" << "? (y/n): ";
        cin >> confirmation;

        if (tolower(confirmation) == 'y') {
            string delete_query = "DELETE FROM add_on WHERE AddOnID = " + to_string(AddOnID);
            const char* q = delete_query.c_str();
            qstate = mysql_query(conn, q);

            if (!qstate) {
                if (mysql_affected_rows(conn) > 0) {
                    cout << "\n\t\tAdd On ID " << "\033[36m" << AddOnID << "\033[0m" << " Deleted\n\n\t\t";
                }
                else {
                    cout << "\n\t\tID Not Found: " << "\033[36m" << AddOnID << "\033[0m" << " \n\n\t\t";
                }
            }
            else {
                cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
            }
        }
        else {
            cout << "\n\t\tDeletion Cancelled.\n\n\t\t";
        }
    }
    else {
        cout << "\033[31m" << "\n\t\tInvalid choice. Please enter [0] or [1] only.\n" << "\033[0m" << endl;
    }

    system("pause");
    DeleteAddOn();
}



void RegisterStaff() {
    system("cls");

    char choose;
    string Name, Contact_No, Username, Password;
    cout << "\033[36m" << "\n\n\t ---------------------------------------/ REGISTER NEW STAFF /--------------------------------------\n" << "\033[0m" << endl;

    cout << "\t\tTo Back Press [0], To Register Press [1]: ";
    cin >> choose;

    if (choose == '0') {
        system("cls");
        AdminMenu();
        return;
    }
    else if (choose == '1') {
        cin.ignore();

        while (true) {
            cout << "\n\t\tEnter Name: ";
            getline(cin, Name);
            if (isValidName(Name)) {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tError: Name cannot contain numbers." << "\033[0m" << endl;
            }
        }

        while (true) {
            cout << "\n\t\tEnter Contact Number (Ex: 01231398491): ";
            getline(cin, Contact_No);
            if (isValidContactNumber(Contact_No)) {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tError: Invalid contact number. It must be exactly 10 or 11 digits long and numeric." << "\033[0m" << endl;
            }
        }

        while (true) {
            cout << "\n\t\tSet Password (6 characters or more): ";
            getline(cin, Password);
            if (isValidPassword(Password)) {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tError: Password must be at least 6 characters long." << "\033[0m" << endl;
            }
        }

        cout << "\n\t\tSet Username: ";
        getline(cin, Username);

        string insert_query = "INSERT INTO staff (Name, Contact_No, Username, Password) VALUES ('" + Name + "', '" + Contact_No + "', '" + Username + "', '" + Password + "')";
        const char* q = insert_query.c_str();
        int qstate = mysql_query(conn, q);

        if (!qstate) {
            cout << endl << "\n\t\tNew Staff Successfully Added" << endl;
        }
        else {
            cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
        }

        do {
            cout << "\n\t\tAdd Another Staff? (y/n): ";
            cin >> choose;
            cin.ignore();
            if (choose == 'y' || choose == 'Y') {
                RegisterStaff();
                return;
            }
            else if (choose == 'n' || choose == 'N') {
                system("cls");
                AdminMenu();
                return;
            }
        } while (choose == 'y' || choose == 'Y' || choose == 'n' || choose == 'N');
    }
    else {
        cout << "\033[31m" << "\n\t\tInvalid option! Please try again." << "\033[0m" << endl;
        system("pause");
        RegisterStaff();
    }
}


void ViewStaff() {
    system("cls");
    cout << "\n\n\t-----------------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t\t\t\t\t\t          STAFF LIST " << "\033[0m" << endl;
    cout << "\n\t-----------------------------------------------------------------------------------------------------------\n" << endl;

    qstate = mysql_query(conn, "SELECT StaffID, Name, Contact_No, Username, Password FROM staff");

    if (!qstate)
    {
        cout << setw(18) << "ID" << setw(18) << "NAME" << setw(33) << "CONTACT NUMBER" << setw(20) << "USERNAME" << setw(18) << "PASSWORD" << endl;
        cout << "\t-----------------------------------------------------------------------------------------------------------\n" << endl;
        res = mysql_store_result(conn);
        while (row = mysql_fetch_row(res))
        {
            cout << setw(17) << row[0] << setw(25) << row[1] << setw(25) << row[2] << setw(20) << row[3] << setw(20) << row[4] << endl;
        }
    }
    else
    {
        cout << "\n\t\tQuery Execution Problem!" << mysql_errno(conn) << endl;
    }
    cout << "\n\t------------------------------------------------------------------------------------------------------------\n" << endl;

    system("pause");
    system("cls");
    AdminMenu();
}


void DeleteStaff() {
    system("cls");
    int StaffID;
    char choose;
    cout << "\033[36m" << "\n\n\t------------------------------------------/ DELETE STAFF /--------------------------------------------\n" << "\033[0m" << endl;

    qstate = mysql_query(conn, "SELECT StaffID, Name, Contact_No, Username, Password FROM staff");

    if (!qstate) {
        cout << setw(20) << "STAFF ID" << setw(15) << "NAME" << setw(30) << "CONTACT NUMBER" << setw(20) << "USERNAME" << setw(20) << "PASSWORD" << endl;
        cout << "\t------------------------------------------------------------------------------------------------------\n" << endl;
        res = mysql_store_result(conn);
        while (row = mysql_fetch_row(res)) {
            cout << setw(15) << row[0] << setw(25) << row[1] << setw(25) << row[2] << setw(20) << row[3] << setw(20) << row[4] << endl;
        }
    }
    else {
        cout << "\n\t\tQuery Execution Problem!" << mysql_error(conn) << endl;
    }
    cout << "\n\t-------------------------------------------------------------------------------------------------------\n" << endl;

    cout << "\t\tTo Cancel Press [0], To Delete Press [1]: ";
    cin >> choose;

    if (choose == '0') {
        cout << "\n\t\tDeletion Cancelled.\n";
        system("pause");
        system("cls");
        AdminMenu();
        return;
    }
    else if (choose == '1') {
        cout << "\n\t\tEnter Staff ID To Delete: ";
        cin >> StaffID;

        string check_query = "SELECT COUNT(*) FROM staff WHERE StaffID = " + to_string(StaffID);
        const char* check_q = check_query.c_str();
        qstate = mysql_query(conn, check_q);

        if (!qstate) {
            MYSQL_RES* check_res = mysql_store_result(conn);
            MYSQL_ROW check_row = mysql_fetch_row(check_res);
            int count = atoi(check_row[0]);

            if (count == 0) {
                cout << "\033[31m" << "\n\t\tInvalid Staff ID: " << StaffID << " does not exist.\n" << "\033[0m";
                mysql_free_result(check_res);
                system("pause");
                DeleteStaff();
                return;
            }
            mysql_free_result(check_res);
        }
        else {
            cout << "\n\t\tError checking Staff ID!" << mysql_error(conn) << endl;
            return;
        }

        char confirmation;
        cout << "\n\t\tAre You Sure To Delete Staff ID " << "\033[36m" << StaffID << "\033[0m" << "? (y/n): ";
        cin >> confirmation;

        if (tolower(confirmation) == 'y') {
            string delete_query = "DELETE FROM staff WHERE StaffID = " + to_string(StaffID);
            const char* q = delete_query.c_str();
            qstate = mysql_query(conn, q);

            if (!qstate) {
                if (mysql_affected_rows(conn) > 0) {
                    cout << "\n\t\tStaff ID " << "\033[36m" << StaffID << "\033[0m" << " Deleted\n\n\t\t";
                }
                else {
                    cout << "\n\t\tID Not Found: " << "\033[36m" << StaffID << "\033[0m" << " \n\n\t\t";
                }
            }
            else {
                cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            }
        }
        else {
            cout << "\n\t\tDeletion Cancelled.\n\n\t\t";
        }
    }
    else {
        cout << "\033[31m" << "\n\t\tInvalid choice. Please enter [0] or [1]\n" << "\033[0m";
    }

    system("pause");
    system("cls");
    DeleteStaff();
}



void Reports() {
    system("cls");
    int menu;
    cout << "\n\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t                                        >> REPORTS <<                                            " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t\t  |1| All Assigned Orders           |3| Back " << endl;
    cout << "\t\t\t\t  |2| Monthly Sales           " << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\tPlease Enter Your Choice: ";
    cin >> menu;

    switch (menu) {
    case 1:
        AllOrders();
        break;
    case 2:
        displayMonthlySales();
        break;
    case 3:
        system("cls");
        AdminMenu();
    default:
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose between 1 - 3.\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        Reports();
        break;
    }
}



void AllOrders() {
    system("cls");
    cout << "\n\n\t\t\t\t\t\t\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t\t\t\t\t\t\t                                        >> ALL ORDERS <<                                 " << "\033[0m" << endl;
    cout << "\n\t\t\t\t\t\t\t ------------------------------------------------------------------------------------------------\n" << endl;

    string query = R"(
        SELECT 
            o.OrdersID, o.Order_Type, o.Location, o.Order_Status, o.StaffID, 
            p.PaymentDate, o.Order_Status, o.Delivery_Status
        FROM 
            orders o
        JOIN 
            payment p ON o.OrdersID = p.OrdersID
    )";

    if (mysql_query(conn, query.c_str())) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res == nullptr) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    cout << "\n\t\t\t+----------+-------------+--------------------------------+-------------+-----------------+-------------+-----------------+-----------------+--------------+\n";
    cout << "\t\t\t| ORDER ID |  ORDER TYPE |          KUNAFA                | QUANTITY    |     ADD ON      | QUANTITY    |  ORDER STATUS   |   DATE          |  STAFF ID    |\n";
    cout << "\t\t\t+----------+-------------+--------------------------------+-------------+-----------------+-------------+-----------------+-----------------+--------------+\n";

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res))) {

        cout << "\t\t\t| " << setw(8) << row[0]
            << " | " << setw(11) << (row[1] ? row[1] : "")
            << " | " << setw(30) << ""
            << " | " << setw(11) << ""
            << " | " << setw(15) << ""
            << " | " << setw(11) << ""
            << " | " << setw(15) << (row[6] ? row[6] : "")
            << " | " << setw(15) << (row[5] ? row[5] : "")
            << " | " << setw(12) << (row[4] ? row[4] : "")
            << " |\n";

        string orderDetailsQuery = "SELECT KunafaID, K_Quantity, AddOnID, A_Quantity FROM order_menu WHERE OrdersID = " + to_string(atoi(row[0]));
        if (mysql_query(conn, orderDetailsQuery.c_str())) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            return;
        }

        MYSQL_RES* orderDetailsRes = mysql_store_result(conn);
        if (orderDetailsRes == nullptr) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            return;
        }

        while (MYSQL_ROW additionalRow = mysql_fetch_row(orderDetailsRes)) {
            cout << "\t\t\t| " << setw(8) << ""
                << " | " << setw(11) << ""
                << " | " << setw(30) << (additionalRow[0] ? GetKunafaName(atoi(additionalRow[0])) : "")
                << " | " << setw(11) << (additionalRow[1] ? additionalRow[1] : "")
                << " | " << setw(15) << (additionalRow[2] ? GetAddOnName(atoi(additionalRow[2])) : "")
                << " | " << setw(11) << (additionalRow[3] ? additionalRow[3] : "")
                << " | " << setw(15) << ""
                << " | " << setw(15) << ""
                << " | " << setw(12) << ""
                << " |\n";

        }
        cout << "\t\t\t+----------+-------------+--------------------------------+-------------+-----------------+-------------+-----------------+-----------------+--------------+\n";

        mysql_free_result(orderDetailsRes);
    }

    mysql_free_result(res);
    system("pause");
    system("cls");
    Reports();
}



void displayMonthlySales() {
    system("cls");

    // Query to get monthly sales data
    string query = R"(
        SELECT 
            YEAR(p.PaymentDate) AS Year,
            MONTH(p.PaymentDate) AS Month,
            SUM(o.Total_Amount) AS Total_Sales,
            COUNT(o.OrdersID) AS Total_Completed_Orders
        FROM 
            orders o
        JOIN 
            payment p ON o.OrdersID = p.OrdersID
        WHERE 
            o.Order_Status = 'Completed'
        GROUP BY 
            YEAR(p.PaymentDate), MONTH(p.PaymentDate)
        ORDER BY 
            Year, Month;
    )";

    if (mysql_query(conn, query.c_str())) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res == nullptr) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    cout << "\n\n\t\t -----------------------------------------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t\t\t\t\t\t\t\t      MONTHLY REPORTS SALES " << "\033[0m" << endl;
    cout << "\n\t\t -----------------------------------------------------------------------------------------------------------------------------------\n" << endl;

    cout << "\n\n\t\t\t\t\t+--------------+----------------+---------------------+------------------------------+\n";
    cout << "\t\t\t\t\t|      Year    |     Month      |   Total Sales  (RM) |    Total Completed Orders    |\n";
    cout << "\t\t\t\t\t+--------------+----------------+---------------------+------------------------------+\n";

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res))) {
        cout << "\t\t\t\t\t| " << setw(12) << row[0]
            << " | " << setw(12) << row[1]
            << "   | " << setw(15) << fixed << setprecision(2) << atof(row[2])
            << "     | " << setw(18) << (row[3] ? row[3] : "0")
            << "           |\n";
    }

    cout << "\t\t\t\t\t+--------------+----------------+---------------------+------------------------------+\n\n\n";

    mysql_free_result(res);

    string popularQuery = R"(
        SELECT 
            k.Kunafa_Name, 
            MONTH(p.PaymentDate) AS Order_Month,  
            SUM(om.K_Quantity) AS Total_Quantity
        FROM 
            order_menu om
        JOIN 
            kunafa k ON om.KunafaID = k.KunafaID
        JOIN 
            orders o ON om.OrdersID = o.OrdersID
        JOIN 
            payment p ON o.OrdersID = p.OrdersID  
        WHERE 
            o.Order_Status = 'Completed'
        GROUP BY 
            k.Kunafa_Name, MONTH(p.PaymentDate) 
        ORDER BY 
            Total_Quantity DESC
        LIMIT 2; 
    )";

    if (mysql_query(conn, popularQuery.c_str())) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* popularRes = mysql_store_result(conn);
    if (popularRes == nullptr) {
        cout << "\n\t \t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    cout << "\n\n\t\t -----------------------------------------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t\t\t\t\t\t\t\t      MOST POPULAR KUNAFA ORDERED " << "\033[0m" << endl;
    cout << "\n\t\t -----------------------------------------------------------------------------------------------------------------------------------\n" << endl;

    cout << "\n\n\t\t\t\t\t+--------------------------------------+---------------------+----------------+\n";
    cout << "\t\t\t\t\t|            Kunafa                    |   Total Quantity    |     Month      |\n";
    cout << "\t\t\t\t\t+--------------------------------------+---------------------+----------------+\n";

    while ((row = mysql_fetch_row(popularRes))) {
        cout << "\t\t\t\t\t| " << setw(37) << left << (row[0] ? row[0] : "N/A")
            << "| " << setw(18) << (row[2] ? row[2] : "0")
            << "  | " << setw(14) << (row[1] ? row[1] : "0")
            << " |\n";
    }
    cout << "\t\t\t\t\t+--------------------------------------+---------------------+----------------+\n\n\n";


    mysql_free_result(popularRes);
    system("pause");
    system("cls");
    AdminMenu();
}


void StaffLogin() {
    string Username, Password;

    cout << "\033[32m" << "\n\n\n\t =========================================/  STAFF LOGIN  /======================================" << "\033[0m" << endl;
    cout << "\n\t\tEnter Username: ";
    cin >> Username;

    if (Username.empty()) {
        cout << "\n\t\tUsername cannot be empty.\n";
        return;
    }

    Password = get_password();

    string checkUser_query = "SELECT StaffID FROM staff WHERE Username = '" + Username + "' AND Password = '" + Password + "'";
    const char* cu = checkUser_query.c_str();
    int qstate = mysql_query(conn, cu);

    if (!qstate) {
        res = mysql_store_result(conn);
        if (mysql_num_rows(res) == 1) {
            row = mysql_fetch_row(res);
            UserID = atoi(row[0]);
            system("cls");
            cout << "\n\n\t\t\t\t\t       WELCOME, " << "\033[36m" << Username << "\033[0m" " !" << endl;
            StaffMenu(UserID);
        }
        else {
            cout << "\033[31m" << "\n\t\tIncorrect Username or Password. Try again.\n" << "\033[0m";
        }
    }
    else {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
    }
}


int currentStaffID;


void StaffMenu(int staffID) {
    currentStaffID = staffID;
    int menu;

    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t                                       >> STAFF MENU <<                                " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t  |1| View Unassigned Order           |3| Logout          " << endl;
    cout << "\t\t\t  |2| Update Orders                                       " << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\tPlease Enter Your Choice: ";
    cin >> menu;

    switch (menu) {
    case 1:
        ViewUnassignedOrders();
        break;
    case 2:
        ViewAssignedOrders(currentStaffID);
        break;
    case 3:
        system("cls");
        cout << "Logging out..." << endl;
        break;
    default:
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose between 1 - 3.\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        StaffMenu(staffID);
        break;
    }
}



void ViewUnassignedOrders() {
    system("cls");

    cout << "\n\n\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\n\t\t\t\t\t\t\t\t\t\t\t ORDER LIST (UNASSIGNED)  " << "\033[0m" << endl;
    cout << "\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;

    string selectQuery = R"(
    SELECT o.OrdersID, o.Order_Type, 
           o.Location, 
           o.Delivery_Time, 
           o.Order_Status, 
           o.Total_Amount, 
           o.Delivery_Status 
    FROM orders o
    WHERE o.StaffID IS NULL AND o.Order_Status = 'Order Placed')";

    if (mysql_query(conn, selectQuery.c_str())) {
        cout << "Error fetching unassigned orders. Error: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res == NULL || mysql_num_rows(res) == 0) {
        cout << "\n\t\tThere is no new unassigned order yet\n" << endl;
        system("pause");
        system("cls");
        StaffMenu(currentStaffID);
        return;
    }

    set<int> validOrderIDs;

    cout << "\n\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";
    cout << "\t| ID |  ORDER TYPE |          KUNAFA                |   QUANTITY  |     ADD ON      |   QUANTITY   |      LOCATION          |  ORDER STATUS  | TOTAL (RM) | DELIVERY STATUS |  DELIVERY TIME  |\n";
    cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        int orderID = atoi(row[0]);
        validOrderIDs.insert(orderID);

        // Print main order details with empty Kunafa and Quantity
        cout << "\t| " << setw(2) << orderID // Order ID
            << " | " << setw(11) << (row[1] ? row[1] : "") // Order Type
            << " | " << setw(30) << "" // Empty Kunafa Name
            << " | " << setw(11) << "" // Empty Quantity
            << " | " << setw(15) << "" // Empty Add-On Name
            << " | " << setw(12) << "" // Empty Add-On Quantity
            << " | " << setw(22) << (row[2] ? row[2] : "") // Location
            << " | " << setw(14) << (row[4] ? row[4] : "") // Order Status
            << " | " << right << setw(10) << fixed << setprecision(2) << atof(row[5]) // Total Amount
            << " | " << setw(15) << (row[6] ? row[6] : "") // Delivery Status
            << " | " << setw(15) << (row[3] ? row[3] : "") << " |\n"; // Delivery Time


        string query = "SELECT KunafaID, K_Quantity, AddOnID, A_Quantity FROM order_menu WHERE OrdersID = " + to_string(orderID);
        int qstate = mysql_query(conn, query.c_str());

        if (qstate != 0) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            mysql_free_result(res);
            return;
        }

        MYSQL_RES* additionalRes = mysql_store_result(conn);
        if (additionalRes == nullptr) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            mysql_free_result(res);
            return;
        }

        // Print additional rowitems
        while (MYSQL_ROW additionalRow = mysql_fetch_row(additionalRes)) {
            cout << "\t| " << setw(2) << "" // Empty ID for additional items
                << " | " << setw(11) << "" // Empty Order Type for additional items
                << " | " << setw(30) << (additionalRow[0] ? GetKunafaName(atoi(additionalRow[0])) : "") // Kunafa Name
                << " | " << setw(11) << (additionalRow[1] ? additionalRow[1] : "") // K_Quantity
                << " | " << setw(15) << (additionalRow[2] ? GetAddOnName(atoi(additionalRow[2])) : "") // Add-On Name
                << " | " << setw(12) << (additionalRow[3] ? additionalRow[3] : "") // A_Quantity
                << " | " << setw(22) << "" // Empty Location
                << " | " << setw(14) << "" // Empty Status
                << " | " << setw(10) << "" // Empty Total
                << " | " << setw(15) << "" << " |\n"; // Empty Delivery Time
        }

        cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

        mysql_free_result(additionalRes);
    }

    mysql_free_result(res);

    int choose;
    cout << "\n\n\t\tTo Back Press [0], To Proceed Press [1]: ";
    cin >> choose;

    if (choose == 0) {
        system("cls");
        StaffMenu(currentStaffID);
        return;
    }
    else if (choose == 1) {
        cout << "\n \n\t\tPlease Enter Order IDs (Ex: 81, 82, 83): ";
        cin.ignore();
        string input;
        getline(cin, input);

        stringstream ss(input);
        string orderID;
        vector<int> orderIDs;
        vector<int> invalidOrderIDs;

        while (getline(ss, orderID, ',')) {
            orderID.erase(remove(orderID.begin(), orderID.end(), ' '), orderID.end());
            if (!orderID.empty()) {
                int id = stoi(orderID);
                if (validOrderIDs.find(id) != validOrderIDs.end()) {
                    orderIDs.push_back(id);
                }
                else {
                    invalidOrderIDs.push_back(id);
                }
            }
        }

        if (!orderIDs.empty()) {
            for (int id : orderIDs) {
                string updateQuery = "UPDATE orders SET StaffID = " + to_string(currentStaffID) + " WHERE OrdersID = " + to_string(id);
                if (mysql_query(conn, updateQuery.c_str())) {
                    cout << "Error assigning order ID " << id << ". Error: " << mysql_error(conn) << endl;
                }
                else {
                    cout << "\033[32m" << "\n\t\tOrder ID " << id << " assigned to you successfully!" << "\033[0m" << endl;
                }
            }
        }

        if (!invalidOrderIDs.empty()) {
            cout << "\n\t\tThis Order ID are invalid: ";
            for (int id : invalidOrderIDs) {
                cout << id << " ";
            }
            cout << "\033[31m" << "\n\n\t\tPlease try again with valid ID." << "\033[0m" << endl;
        }

        system("pause");
        system("cls");
        ViewUnassignedOrders();
    }
    else {
        cout << "\033[31m" << "\n\t\tInvalid choice. Please try again." << "\033[0m" << endl;
        system("pause");
        ViewUnassignedOrders();
    }
}


int selectedOrderID = -1;

void ViewAssignedOrders(int staffID) {
    system("cls");

    char choice;
    cout << "\n\n\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t                                      >> UPDATE ORDER <<                          " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t|1| Update Order Status               |2| Update Delivery Status             " << endl;
    cout << "\t\t\t|3| Back                                         " << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\tChoose What Do You Want Update: ";
    cin >> choice;

    switch (choice) {
    case '1':
        UpdateOrderStatus(staffID, selectedOrderID);
        break;
    case '2':
        UpdateDeliveryStatus(staffID, selectedOrderID);
        break;
    case '3':
        system("cls");
        StaffMenu(staffID);
        break;
    default:
        cout << "\033[31m" << "\n\t\tInvalid choice. Please try again.\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        ViewAssignedOrders(staffID);
        break;

    }
}


void UpdateOrderStatus(int staffID, int selectedOrderID) {
    system("cls");

    cout << "\n\n\n\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t\t\t\t\t\t\t\t\t\t\t  ORDER LIST (ASSIGNED)" << "\033[0m" << endl;
    cout << "\n\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n\n\n";

    string selectQuery = R"(
    SELECT o.OrdersID, o.Order_Type, 
           GROUP_CONCAT(k.Kunafa_Name) AS Kunafa, 
           SUM(om.K_Quantity) AS Total_K_Quantity, 
           GROUP_CONCAT(a.AddOn_Name) AS Add_On, 
           SUM(om.A_Quantity) AS Total_A_Quantity, 
           o.Location, 
           o.Order_Status, 
           o.Total_Amount, 
           o.Delivery_Status,
           o.Delivery_Time 
    FROM orders o
    LEFT JOIN order_menu om ON o.OrdersID = om.OrdersID
    LEFT JOIN kunafa k ON om.KunafaID = k.KunafaID
    LEFT JOIN add_on a ON om.AddOnID = a.AddOnID
    WHERE o.StaffID = )" + to_string(staffID) + R"( AND o.Order_Status NOT IN ('Cust Canceled', 'Canceled')
    GROUP BY o.OrdersID, o.Order_Type, o.Location, o.Total_Amount, o.Delivery_Status, o.Delivery_Time 
    )";

    if (mysql_query(conn, selectQuery.c_str())) {
        cout << "Error fetching assigned orders. Error: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res == NULL) {
        cout << "Error storing result. Error: " << mysql_error(conn) << endl;
        return;
    }

    if (mysql_num_rows(res) == 0) {
        cout << "\n\t\t\tNo assigned orders found." << endl;
        mysql_free_result(res);
        system("pause");
        ViewAssignedOrders(staffID);
        return;
    }

    set<int> validOrderIDs;


    cout << "\n\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";
    cout << "\t| ID |  ORDER TYPE |          KUNAFA                |   QUANTITY  |     ADD ON      |   QUANTITY   |      LOCATION          |  ORDER STATUS  | TOTAL (RM) | DELIVERY STATUS |  DELIVERY TIME  |\n";
    cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        int orderID = atoi(row[0]);
        validOrderIDs.insert(orderID);


        cout << "\t| " << setw(2) << orderID
            << " | " << setw(11) << (row[1] ? row[1] : "")
            << " | " << setw(30) << ""
            << " | " << setw(11) << ""
            << " | " << setw(15) << ""
            << " | " << setw(12) << ""
            << " | " << setw(22) << (row[6] ? row[6] : "")
            << " | " << setw(14) << (row[7] ? row[7] : "")
            << " | " << right << setw(10) << fixed << setprecision(2) << atof(row[8])
            << " | " << setw(15) << (row[9] ? row[9] : "")
            << " | " << setw(15) << (row[10] ? row[10] : "") << " |\n";


        string query = "SELECT KunafaID, K_Quantity, AddOnID, A_Quantity FROM order_menu WHERE OrdersID = " + to_string(orderID);
        int qstate = mysql_query(conn, query.c_str());

        if (qstate != 0) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            mysql_free_result(res);
            return;
        }

        MYSQL_RES* additionalRes = mysql_store_result(conn);
        if (additionalRes == nullptr) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            mysql_free_result(res);
            return;
        }

        while (MYSQL_ROW additionalRow = mysql_fetch_row(additionalRes)) {
            cout << "\t| " << setw(2) << ""
                << " | " << setw(11) << ""
                << " | " << setw(30) << (additionalRow[0] ? GetKunafaName(atoi(additionalRow[0])) : "")
                << " | " << setw(11) << (additionalRow[1] ? additionalRow[1] : "")
                << " | " << setw(15) << (additionalRow[2] ? GetAddOnName(atoi(additionalRow[2])) : "")
                << " | " << setw(12) << (additionalRow[3] ? additionalRow[3] : "")
                << " | " << setw(22) << ""
                << " | " << setw(14) << ""
                << " | " << setw(10) << ""
                << " | " << setw(15) << "" << " |\n";
        }

        cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

        mysql_free_result(additionalRes);
    }

    mysql_free_result(res);

    cout << "\033[32m" << "\n\n\n\t\t\t\t\t\t\t\t\t\t\t  UPDATE ORDER STATUS" << "\033[0m" << endl;
    cout << "\n\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n\n\n";

    char choose;
    do {
        cout << "\t\tTo Back Press [0], To Update Order [1], To Cancel Order [3]: ";
        cin >> choose;

        if (choose != '0' && choose != '1' && choose != '3') {
            cout << "\033[31m" << "\n\t\tInvalid choice.\n" << "\033[0m" << endl;
            system("pause");
        }
    } while (choose != '0' && choose != '1' && choose != '3');

    if (choose == '0') {
        ViewAssignedOrders(staffID);
        return;
    }

    if (choose == '1') {
        cout << "\n\t\tEnter Order ID to update status (Ex: 82): ";
        int orderIDToUpdate;
        cin >> orderIDToUpdate;

        if (validOrderIDs.find(orderIDToUpdate) == validOrderIDs.end()) {
            cout << "\033[31m" << "\n\t\tInvalid Order ID. Please try again." << "\033[0m" << endl;
            system("pause");
            UpdateOrderStatus(staffID, selectedOrderID);
            return;
        }

        string statusQuery = "SELECT Order_Status, Order_Type, Delivery_Status FROM orders WHERE OrdersID = " + to_string(orderIDToUpdate);
        if (mysql_query(conn, statusQuery.c_str())) {
            cout << "\n\t\tError fetching order details. Error: " << mysql_error(conn) << endl;
            system("pause");
            UpdateOrderStatus(staffID, selectedOrderID);
            return;
        }

        MYSQL_RES* statusRes = mysql_store_result(conn);
        if (statusRes == nullptr || mysql_num_rows(statusRes) == 0) {
            cout << "\n\t\tOrder not found. Please try again." << endl;
            mysql_free_result(statusRes);
            system("pause");
            UpdateOrderStatus(staffID, selectedOrderID);
            return;
        }

        MYSQL_ROW statusRow = mysql_fetch_row(statusRes);
        string currentStatus = statusRow[0] ? statusRow[0] : "";
        string orderType = statusRow[1] ? statusRow[1] : "";
        string deliveryStatus = statusRow[2] ? statusRow[2] : "";

        mysql_free_result(statusRes);


        cout << "\n\t\tSelect new status for Order ID " << orderIDToUpdate << ":\n";

        // Determine available statuses based on current status and order type
        if (currentStatus == "Order Placed") {
            cout << "\n\t\tEnter [1] Preparing\n"; // Allow moving to Preparing
        }
        else if (currentStatus == "Preparing") {
            cout << "\n\t\tEnter [2] Ready\n";
            cout << "\n\t\tEnter [3] Completed \n";
        }
        else if (currentStatus == "Ready") {
            cout << "\n\t\tEnter [3] Completed\n";
        }
        else {
            cout << "\033[36m" << "\n\t\tThis Order Already Completed.\n" << "\033[0m" << endl;
            system("pause");
            UpdateOrderStatus(staffID, selectedOrderID);
            return;
        }

        cout << "\n\t\tEnter your choice: ";
        int statusChoice;
        cin >> statusChoice;

        string newStatus;
        bool validUpdate = false;

        switch (statusChoice) {
        case 1: // Preparing
            if (currentStatus == "Order Placed") {
                newStatus = "Preparing";
                validUpdate = true;
            }
            break;
        case 2: // Ready
            if (currentStatus == "Preparing") {
                newStatus = "Ready";
                validUpdate = true;
            }
            break;
        case 3: // Completed
            if (orderType == "Pickup" && currentStatus == "Ready") {
                newStatus = "Completed";
                validUpdate = true;
            }
            else if (orderType == "Delivery" && deliveryStatus == "Delivered" && currentStatus == "Ready") {
                newStatus = "Completed";
                validUpdate = true;
            }
            break;
        default:
            cout << "\033[31m" << "\n\t\tInvalid choice. Please try again." << "\033[0m" << endl;
            system("pause");
            UpdateOrderStatus(staffID, selectedOrderID);
            return;
        }

        if (validUpdate) {
            string updateQuery = "UPDATE orders SET Order_Status = '" + newStatus + "' WHERE OrdersID = " + to_string(orderIDToUpdate);
            if (mysql_query(conn, updateQuery.c_str())) {
                cout << "\n\t\tError updating order status. Error: " << mysql_error(conn) << endl;
                system("pause");
                UpdateOrderStatus(staffID, selectedOrderID);
                return;
            }
            cout << "\033[36m" << "\n\t\tOrder status updated successfully to '" << newStatus << "' for Order ID " << orderIDToUpdate << "." << "\033[0m" << endl;
        }
        else {
            cout << "\n\t\tYou must finish update delivery status first." << endl;
        }

        system("pause");
        UpdateOrderStatus(staffID, selectedOrderID);
    }
    else if (choose == '3') {
        cin.ignore();
        cout << "\n\t\tEnter Order ID to Cancel Order(s) (Ex: 81, 82, 82): ";
        string input;
        getline(cin, input);

        stringstream ss(input);
        string OrdersID;

        while (getline(ss, OrdersID, ',')) {
            OrdersID.erase(OrdersID.find_last_not_of(" \n\r\t") + 1);
            OrdersID.erase(0, OrdersID.find_first_not_of(" \n\r\t"));

            string statusQuery = "SELECT Order_Status FROM orders WHERE OrdersID = " + OrdersID + " AND StaffID = " + to_string(staffID);
            if (mysql_query(conn, statusQuery.c_str())) {
                cout << "\n\t\tError fetching order status for ID " << OrdersID << ". Error: " << mysql_error(conn) << endl;
                system("pause");
                ViewAssignedOrders(staffID);
                return;
            }

            MYSQL_RES* statusRes = mysql_store_result(conn);
            if (statusRes == NULL || mysql_num_rows(statusRes) == 0) {
                cout << "\033[31m" << "\n\t\tOrder ID " << OrdersID << " does not exist or is not assigned to you." << "\033[0m" << endl;
                mysql_free_result(statusRes);
                continue;
            }

            MYSQL_ROW statusRow = mysql_fetch_row(statusRes);
            string orderStatus = statusRow[0] ? statusRow[0] : "";
            mysql_free_result(statusRes);


            if (orderStatus == "Ready") {
                cout << "\033[36m" << "\n\t\tCannot cancel Order ID " << OrdersID << " because it is currently 'Ready'." << "\033[0m" << endl;
                continue;
            }
            else if (orderStatus == "Completed") {
                cout << "\033[36m" << "\n\t\tCannot cancel Order ID " << OrdersID << " because it is already 'Completed'." << "\033[0m" << endl;
                continue;
            }

            string updateQuery = "UPDATE orders SET Order_Status = 'Canceled' WHERE OrdersID = " + OrdersID + " AND StaffID = " + to_string(staffID);
            if (mysql_query(conn, updateQuery.c_str())) {
                cout << "\n\t\tError canceling order ID " << OrdersID << ". Error: " << mysql_error(conn) << endl;
                system("pause");
                ViewAssignedOrders(staffID);
                return;
            }
            else {
                cout << "\033[32m" << "\n\t\tOrder ID " << OrdersID << " has been canceled successfully!" << "\033[0m" << endl;
            }
        }

        system("pause");
        UpdateOrderStatus(staffID, selectedOrderID);
    }
}



void UpdateDeliveryStatus(int staffID, int selectedOrderID) {
    system("cls");
    int OrdersID;

    cout << "\n\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t\t\t\t\t\t\t\t\t\t\tDELIVERY ORDERS (ASSIGNED)" << "\033[0m" << endl;
    cout << "\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;

    string selectQuery = R"(
        SELECT o.OrdersID, o.Order_Type, 
               GROUP_CONCAT(k.Kunafa_Name) AS Kunafa, 
               SUM(om.K_Quantity) AS Total_K_Quantity, 
               GROUP_CONCAT(a.AddOn_Name) AS Add_On, 
               SUM(om.A_Quantity) AS Total_A_Quantity, 
               o.Location, 
               o.Order_Status, 
               o.Total_Amount, 
               o.Delivery_Status,
               o.Delivery_Time 
        FROM orders o
        LEFT JOIN order_menu om ON o.OrdersID = om.OrdersID
        LEFT JOIN kunafa k ON om.KunafaID = k.KunafaID
        LEFT JOIN add_on a ON om.AddOnID = a.AddOnID
        WHERE o.Order_Type = 'Delivery' AND o.StaffID = )" + to_string(staffID) + R"( AND o.Order_Status NOT IN ('Cust Canceled', 'Canceled')
        GROUP BY o.OrdersID, o.Order_Type, o.Location, o.Total_Amount, o.Delivery_Status, o.Delivery_Time
    )";

    if (mysql_query(conn, selectQuery.c_str())) {
        cout << "Error fetching orders. Error: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res == NULL || mysql_num_rows(res) == 0) {
        cout << "\n\t\tNo Delivery Orders" << endl;
        system("pause");
        ViewAssignedOrders(staffID);
        return;
    }

    set<int> validOrderIDs;


    cout << "\n\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";
    cout << "\t| ID |  ORDER TYPE |          KUNAFA                |   QUANTITY  |     ADD ON      |   QUANTITY   |      LOCATION          |  ORDER STATUS  | TOTAL (RM) | DELIVERY STATUS |  DELIVERY TIME  |\n";
    cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        int orderID = atoi(row[0]);
        validOrderIDs.insert(orderID);


        cout << "\t| " << setw(2) << orderID
            << " | " << setw(11) << (row[1] ? row[1] : "")
            << " | " << setw(30) << ""
            << " | " << setw(11) << ""
            << " | " << setw(15) << ""
            << " | " << setw(12) << ""
            << " | " << setw(22) << (row[6] ? row[6] : "")
            << " | " << setw(14) << (row[7] ? row[7] : "")
            << " | " << right << setw(10) << fixed << setprecision(2) << atof(row[8])
            << " | " << setw(15) << (row[9] ? row[9] : "")
            << " | " << setw(15) << (row[10] ? row[10] : "") << " |\n";


        string query = "SELECT KunafaID, K_Quantity, AddOnID, A_Quantity FROM order_menu WHERE OrdersID = " + to_string(orderID);
        int qstate = mysql_query(conn, query.c_str());

        if (qstate != 0) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            mysql_free_result(res);
            return;
        }

        MYSQL_RES* additionalRes = mysql_store_result(conn);
        if (additionalRes == nullptr) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            mysql_free_result(res);
            return;
        }


        while (MYSQL_ROW additionalRow = mysql_fetch_row(additionalRes)) {
            cout << "\t| " << setw(2) << ""
                << " | " << setw(11) << ""
                << " | " << setw(30) << (additionalRow[0] ? GetKunafaName(atoi(additionalRow[0])) : "")
                << " | " << setw(11) << (additionalRow[1] ? additionalRow[1] : "")
                << " | " << setw(15) << (additionalRow[2] ? GetAddOnName(atoi(additionalRow[2])) : "")
                << " | " << setw(12) << (additionalRow[3] ? additionalRow[3] : "")
                << " | " << setw(22) << ""
                << " | " << setw(14) << ""
                << " | " << setw(10) << ""
                << " | " << setw(15) << "" << " |\n";
        }


        cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

        mysql_free_result(additionalRes);
    }

    mysql_free_result(res);

    cout << "\033[32m" << "\n\n\n\t\t\t\t\t\t\t\t\t\t\tUPDATE DELIVERY STATUS" << "\033[0m" << endl;
    cout << "\n\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n\n\n";

    char choose;
    do {
        cout << "\t\tTo Back Press [0], To Update Order [1]: ";
        cin >> choose;

        if (choose != '0' && choose != '1') {
            cout << "\033[31m" << "\n\t\tInvalid choice.\n" << "\033[0m" << endl;
            system("pause");
        }
    } while (choose != '0' && choose != '1');


    if (choose == '0') {
        system("cls");
        ViewAssignedOrders(staffID);
        return;
    }
    else if (choose == '1') {
        cout << "\n\t\tEnter Order ID to Update Delivery Status (Ex: 82): ";
        cin >> OrdersID;

        if (validOrderIDs.find(OrdersID) == validOrderIDs.end()) {
            cout << "\033[31m" << "\n\t\tInvalid Order ID. Please try again." << "\033[0m" << endl;
            system("pause");
            UpdateDeliveryStatus(staffID, selectedOrderID);
            return;
        }

        string statusQuery = "SELECT Order_Status, Delivery_Status FROM orders WHERE OrdersID = " + to_string(OrdersID);
        if (mysql_query(conn, statusQuery.c_str())) {
            cout << "\n\t\tError fetching order details. Error: " << mysql_error(conn) << endl;
            system("pause");
            UpdateDeliveryStatus(staffID, selectedOrderID);
            return;
        }

        MYSQL_RES* checkRes = mysql_store_result(conn);
        if (checkRes == NULL || mysql_num_rows(checkRes) == 0) {
            cout << "\033[31m" << "\n\t\tInvalid Order ID " << OrdersID << ". Please try again." << "\033[0m" << endl;
            mysql_free_result(checkRes);
            cout << "\n\t\tPress Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
            UpdateDeliveryStatus(staffID, selectedOrderID);
            return;
        }

        MYSQL_ROW checkRow = mysql_fetch_row(checkRes);
        string orderStatus = checkRow[0] ? checkRow[0] : "";
        string deliveryStatus = checkRow[1] ? checkRow[1] : "";
        mysql_free_result(checkRes);

        if (orderStatus != "Ready") {
            cout << "\n\t\tCannot update delivery status until the Order Status is 'Ready'." << endl;
            cout << "\n\t\tPress Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
            UpdateDeliveryStatus(staffID, selectedOrderID);
            return;
        }

        if (deliveryStatus == "Delivered") {
            cout << "\033[36m" << "\n\t\tThe Order is Already 'Delivered'" << "\033[0m" << endl;
            cout << "\n\t\tPress Enter to continue...";
            cin.ignore();
            cin.get();
            system("cls");
            UpdateDeliveryStatus(staffID, selectedOrderID);
            return;
        }

        // If delivery status is not "On Delivery", set it to "On Delivery"
        if (deliveryStatus != "On Delivery") {
            cout << "\n\t\tSetting delivery status to 'On Delivery'." << endl;
            string updateQuery = "UPDATE orders SET Delivery_Status = 'On Delivery' WHERE OrdersID = " + to_string(OrdersID);
            if (mysql_query(conn, updateQuery.c_str())) {
                cout << "\n\t\tError updating delivery status. Error: " << mysql_error(conn) << endl;
            }
            else {
                cout << "\033[36m" << "\n\t\tDelivery status updated successfully to 'On Delivery'!" << "\033[0m" << endl;
                system("pause");
                UpdateDeliveryStatus(staffID, selectedOrderID);
                return;
            }
        }
        else {
            cout << "\n\t\tThe order is currently 'On Delivery'. You can now mark it as 'Delivered'." << endl;
            cout << "\n\t\tEnter [1] for Delivered: ";
            int deliveryChoice;
            cin >> deliveryChoice;

            if (deliveryChoice == 1) {
                string updateQuery = "UPDATE orders SET Delivery_Status = 'Delivered' WHERE OrdersID = " + to_string(OrdersID);
                if (mysql_query(conn, updateQuery.c_str())) {
                    cout << "\n\t\tError updating delivery status. Error: " << mysql_error(conn) << endl;
                }
                else {
                    cout << "\033[36m" << "\n\t\tDelivery status updated to 'Delivered' successfully!" << "\033[0m" << endl;
                    system("pause");
                    UpdateDeliveryStatus(staffID, selectedOrderID);
                    return;
                }
            }
            else {
                cout << "\033[31m" << "\n\t\tInvalid delivery status entered. Please Enter [1] for Delivered." << "\033[0m" << endl;
            }
        }
    }

    cout << "\n\t\tPress Enter to continue...";
    cin.ignore();
    cin.get();
    system("cls");
    UpdateDeliveryStatus(staffID, selectedOrderID);
}


int latestOrderID = -1;


void CustMainMenu() {
    system("cls");
    int menu;
    cout << "\n\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t                                      >> CUSTOMER MAIN MENU <<                         " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t\t  |1| Register                   |3| Back          " << endl;
    cout << "\t\t\t\t  |2| Login                                        " << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\tPlease Enter Your Choice: ";
    cin >> menu;

    switch (menu) {
    case 1:
        CustRegister();
        break;
    case 2:
        CustLogin();
        break;
    case 3:
        system("cls");
        MainPage();
        break;
    default:
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose between 1 - 3\n" << "\033[0m" << endl;
        break;
    }
}


void CustRegister() {
    char choose;
    string Name, Contact_No, Username, Password;
    cout << "\033[36m" << "\n\n\t -------------------------------------------/ REGISTER  /---------------------------------------\n" << "\033[0m" << endl;

    cout << "\t\tTo Back Press [0], To Register Press [1]: ";
    cin >> choose;

    if (choose == '0') {
        system("cls");
        CustMainMenu();
        return;
    }
    else if (choose == '1') {
        cin.ignore();

        while (true) {
            cout << "\n\t\tEnter Name: ";
            getline(cin, Name);
            if (isValidName(Name)) {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tError: Name cannot contain numbers." << "\033[0m" << endl;
            }
        }

        while (true) {
            cout << "\n\t\tEnter Contact Number (Ex: 01231398491): ";
            getline(cin, Contact_No);
            if (isValidContactNumber(Contact_No)) {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tInvalid contact number. It must be exactly 10 or 11 digits long and numeric." << "\033[0m" << endl;
            }
        }

        while (true) {
            cout << "\n\t\tSet Password (6 characters or more): ";
            getline(cin, Password);
            if (isValidPassword(Password)) {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tError: Password must be at least 6 characters long." << "\033[0m" << endl;
            }
        }

        cout << "\n\t\tSet Username: ";
        getline(cin, Username);

        string insert_query = "INSERT INTO customer (Name, Contact_No, Username, Password) VALUES ('" + Name + "', '" + Contact_No + "', '" + Username + "', '" + Password + "')";
        const char* q = insert_query.c_str();
        int qstate = mysql_query(conn, q);

        if (!qstate) {
            cout << endl << "\n\t\tRegistration Successful! You Can Now Proceed To Login" << endl;
        }
        else {
            cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
        }

        cout << "\n\t\tProceed To Login? (y/n): ";
        cin >> choose;
        if (choose == 'y' || choose == 'Y') {
            CustLogin();
        }
        else {
            CustMainMenu();
        }
    }
}



void CustLogin() {
    string Username, Password;
    char choose;

    cout << "\033[32m" << "\n\n\n\t =======================================/  CUSTOMER LOGIN  /=====================================" << "\033[0m" << endl;
    cout << "\n\t\tEnter Username: ";
    cin >> Username;

    if (Username.empty()) {
        cout << "\n\t\tUsername cannot be empty.\n";
        return;
    }

    Password = get_password();

    string checkUser_query = "SELECT CustomerID FROM customer WHERE Username = '" + Username + "' AND Password = '" + Password + "'";
    const char* cu = checkUser_query.c_str();
    int qstate = mysql_query(conn, cu);

    if (!qstate) {
        MYSQL_RES* res = mysql_store_result(conn);
        if (res && mysql_num_rows(res) == 1) {
            MYSQL_ROW row = mysql_fetch_row(res);
            UserID = atoi(row[0]);
            system("cls");
            cout << "\n\n\t\t\t\t\t        WELCOME, " << "\033[36m" << Username << "\033[0m" << " !" << endl;
            CustMenu();
        }
        else {
            cout << "\033[36m" << "\n\t\tIncorrect Username or Password. Try again.\n" << "\033[0m" << endl;

            cout << "\n\t\tDo you want to try again? (y/n): ";
            cin >> choose;

            if (choose == 'y' || choose == 'Y') {
                system("cls");
                CustLogin();
            }
            else {
                cout << "\n\t\tExiting login.\n";
                return;
            }
        }
        mysql_free_result(res);
    }
    else {
        cout << "\n\t\tQuery Execution Problem: " << mysql_error(conn) << endl;
    }
}



void CustMenu() {

    int menu;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[32m" << "\t\t\t\t    NOTICE: WE DELIVERY AROUND UTeM CAMPUS ONLY " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t                                       >> CUSTOMER MENU <<                           " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t\t  |1| Order                      |3| View Order         " << endl;
    cout << "\t\t\t\t  |2| Cancel Order               |4| Logout             " << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\tPlease Enter Your Choice: ";
    cin >> menu;

    switch (menu) {
    case 1:
        NewOrder();
        break;
    case 2:
        CancelOrder();
        break;
    case 3:
        OrderCust();
        break;
    case 4:
        UserID = -1;
        cout << "\n\t\tYou have logged out successfully.\n";
        break;
    default:
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose between 1 - 4.\n" << "\033[0m";
        system("pause");
        system("cls");
        CustMenu();
        break;
    }
}


void ViewKunafa() {
    if (mysql_query(conn, "SELECT KunafaID, Kunafa_Name, Price FROM kunafa")) {
        cout << "\n\t\tQuery Execution Problem For Kunafa!" << mysql_errno(conn) << endl;
        return;
    }

    cout << "\033[36m" << "\n\n\n\t\t\t\t\t\t    KUNAFA LIST " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << setw(30) << "ID" << setw(33) << " KUNAFA " << setw(25) << " PRICE" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;

    res = mysql_store_result(conn);
    while ((row = mysql_fetch_row(res))) {
        cout << setw(30) << row[0] << setw(36) << row[1] << setw(20) << row[2] << endl;
    }
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
}

void ViewAddOn() {
    if (mysql_query(conn, "SELECT AddOnID, AddOn_Name, Price FROM add_on")) {
        cout << "\n\t\tQuery Execution Problem for Add-On!" << mysql_errno(conn) << endl;
        return;
    }

    cout << "\033[36m" << "\n\n\n\t\t\t\t\t\t   ADD ON LIST " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << setw(30) << "ID" << setw(33) << " ADD ON " << setw(25) << "PRICE" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;

    res = mysql_store_result(conn);
    while ((row = mysql_fetch_row(res))) {
        cout << setw(30) << row[0] << setw(36) << row[1] << setw(20) << row[2] << endl;
    }
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
}



void NewOrder() {
    system("cls");
    int choose;
    char proceed;

    cout << "\n\n" << endl;
    cout << "\033[32m" << "\t\t\t\t    NOTICE: WE DELIVERY AROUND UTeM CAMPUS ONLY " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n\n" << endl;
    cout << "\033[36m" << "\t                                      >> START YOUR ORDER <<                             " << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;

    cout << "\t\tTo Back Press [0], To Proceed Order Press [1]: ";
    cin >> proceed;

    if (proceed == '0') {
        system("cls");
        CustMenu();
        return;
    }
    else if (proceed != '1') {
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose [0] to go back or [1] to proceed.\n" << "\033[0m";
        system("pause");
        system("cls");
        NewOrder();
        return;
    }

    cout << "\n\t\tPickup [1], Delivery [2]: ";
    cin >> choose;

    string Order_Type;
    if (choose == 1) {
        Order_Type = "Pickup";
    }
    else if (choose == 2) {
        Order_Type = "Delivery";
    }
    else {
        cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose [1] or [2].\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        NewOrder();
        return;
    }

    double Total_Amount = 0.0;

    cout << "\033[36m" << "\n\t\tCustomer ID: " << UserID << "\033[0m" << endl;

    string query = "INSERT INTO orders (CustomerID, Order_Type, Location, Delivery_Status, Total_Amount, Order_Status) "
        "VALUES (" + to_string(UserID) + ", '" + Order_Type + "', '', '', 0.0, '')";

    if (mysql_query(conn, query.c_str()) != 0) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    int last_order_id = mysql_insert_id(conn);
    cout << "\033[36m" << "\n\t\tOrder ID: " << last_order_id << "\033[0m" << endl;

    ViewKunafa();

    while (true) {
        cout << "\n\t\tChoose your Kunafa (or Enter 0 to Finish): ";
        int Kunafa;
        cin >> Kunafa;

        if (Kunafa == 0) {
            break;
        }

        if (!IsValidKunafaID(Kunafa)) {
            cout << "\033[31m" << "\n\t\tInvalid Kunafa ID. Please choose a valid ID.\n" << "\033[0m" << endl;
            continue;
        }

        cout << "\n\t\tEnter quantity: ";
        int K_Quantity;
        cin >> K_Quantity;

        if (K_Quantity <= 0) {
            cout << "\033[31m" << "\n\t\tInvalid quantity. Please enter a positive number.\n" << "\033[0m" << endl;
            continue;
        }

        double Price = GetKunafaPrice(Kunafa);
        Total_Amount += Price * K_Quantity;

        string Kunafa_Name = GetKunafaName(Kunafa);

        query = "INSERT INTO order_menu (OrdersID, KunafaID, K_Quantity) "
            "VALUES (" + to_string(last_order_id) + ", " + to_string(Kunafa) + ", " + to_string(K_Quantity) + ")";
        if (mysql_query(conn, query.c_str()) != 0) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        }
        else {
            cout << "\n\t\tKunafa '" << Kunafa_Name << "' (ID: '" << Kunafa << "') and quantity '" << K_Quantity << "' has been successfully added to your order." << endl;
        }
    }

    cout << "\033[32m" << "\n\n\t\tYour Kunafa Total RM: " << Total_Amount << "\033[0m" << endl;

    ViewAddOn();

    while (true) {
        cout << "\n\t\tChoose your Add-On (or Enter 0 to Finish): ";
        int Add_On;
        cin >> Add_On;

        if (Add_On == 0) {
            break;
        }

        if (!IsValidAddOnID(Add_On)) {
            cout << "\033[31m" << "\n\t\tInvalid Add-On ID. Please choose a valid ID.\n" << "\033[0m" << endl;
            continue;
        }

        cout << "\n\t\tEnter quantity: ";
        int A_Quantity;
        cin >> A_Quantity;

        if (A_Quantity <= 0) {
            cout << "\033[31m" << "\n\t\tInvalid quantity. Please enter a positive number.\n" << "\033[0m" << endl;
            continue;
        }

        double AddOnPrice = GetAddOnPrice(Add_On);
        Total_Amount += AddOnPrice * A_Quantity;

        string AddOn_Name = GetAddOnName(Add_On);

        query = "INSERT INTO order_menu (OrdersID, AddOnID, A_Quantity) "
            "VALUES (" + to_string(last_order_id) + ", " + to_string(Add_On) + ", " + to_string(A_Quantity) + ")";
        if (mysql_query(conn, query.c_str()) != 0) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        }
        else {
            cout << "\n\t\tAdd-On '" << AddOn_Name << "' (ID: '" << Add_On << "') and quantity '" << A_Quantity << "' has been successfully added to your order." << endl;
        }
    }

    cout << "\033[32m" << "\n\n\t\tYour Kunafa + Add-On Total RM: " << Total_Amount << "\033[0m" << endl;


    query = "UPDATE orders SET Total_Amount = " + to_string(Total_Amount) + " WHERE OrdersID = " + to_string(last_order_id);
    if (mysql_query(conn, query.c_str()) != 0) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
    }

    if (Order_Type == "Delivery") {
        int d_location;
        string Location;

        cout << "\033[36m" << "\n\n\n\t\t\t\t\t AVAILABLE DELIVERY LOCATION " << "\033[0m" << endl;
        cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
        cout << "\t\t\t\t  |1| Kolej Satria               |5| Sasana Niaga       " << endl;
        cout << "\t\t\t\t  |2| Kolej Lestari              |6| Pusat Bahasa       " << endl;
        cout << "\t\t\t\t  |3| Kolej Al-jazari            |7| Dewan Kuliah       " << endl;
        cout << "\t\t\t\t  |4| Library                                           " << endl;
        cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;

        while (true) {
            cout << "\t\tPlease Enter Your Delivery Location: ";
            cin >> d_location;

            switch (d_location) {
            case 1: Location = "Kolej Satria"; break;
            case 2: Location = "Kolej Lestari"; break;
            case 3: Location = "Kolej Al-jazari"; break;
            case 4: Location = "Library"; break;
            case 5: Location = "Sasana Niaga"; break;
            case 6: Location = "Pusat Bahasa"; break;
            case 7: Location = "Dewan Kuliah"; break;
            default:
                cout << "\033[31m" << "\n\t\tInvalid Choice. Please choose between 1 - 7.\n" << "\033[0m" << endl;
                continue;
            }
            break;
        }

        double Delivery_Fee = 3.0;
        Total_Amount += Delivery_Fee;

        string Delivery_Time;
        while (true) {
            cout << "\n\t\tWhat delivery time you want your order to be delivered (12:20 AM/PM): ";
            cin.ignore();
            getline(cin, Delivery_Time);

            if (isValidTime(Delivery_Time)) {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tInvalid time format. Please enter in HH:MM AM/PM format." << "\033[0m" << endl;
            }
        }

        string updateQuery = "UPDATE orders SET Location = '" + Location + "', Delivery_Status = 'Pending', Delivery_Time = '" + Delivery_Time + "', Total_Amount = " + to_string(Total_Amount) + " WHERE OrdersID = " + to_string(last_order_id);
        if (mysql_query(conn, updateQuery.c_str()) != 0) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            return;
        }

        cout << "\n\t\tDelivery Location: " << Location << endl;
        cout << "\t\tDelivery Fee Charged: RM " << Delivery_Fee << endl;
        cout << "\n\t\tYour order total including delivery fee RM: " << Total_Amount << endl;
    }
    else {
        cout << "\033[32m" << "\n\n\t\tThis is Your Total Order RM: " << Total_Amount << "\033[0m" << endl;
    }

    cout << "\033[36m" << "\n\n\t\t*Thank You For Ordering, You May Proceed Your Payment to Complete Your Order* \n" << "\033[0m" << endl;
    cout << "\n\t\tPress Enter to continue...";
    cin.ignore();
    cin.get();

    while (true) {
        cout << "\n\t\tProceed to Payment? (y/n): ";
        char choice;
        cin >> choice;
        if (choice == 'n' || choice == 'N') {
            system("cls");
            OrderCust();
            break;
        }
        else if (choice == ' Y' || choice == 'y') {
            system("cls");
            Payment();
            break;
        }
        else {
            cout << "\033[31m" << "\n\t\tInvalid choice. Please enter 'y' or 'n' ." << "\033[0m" << endl;
        }
    }
}



void CancelOrder() {
    system("cls");

    cout << "\n\n" << endl;
    cout << "\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t\t\t\t\t\t\t                                         >> CANCEL  ORDER << " << "\033[0m" << endl;
    cout << "\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;

    string query = "SELECT o.OrdersID, o.Order_Type, om.KunafaID, om.K_Quantity, om.AddOnID, om.A_Quantity, o.Location, o.Order_Status, o.Total_Amount, o.Delivery_Status, o.Delivery_Time "
        "FROM orders o "
        "LEFT JOIN order_menu om ON o.OrdersID = om.OrdersID "
        "WHERE o.CustomerID = " + to_string(UserID) + " AND o.Order_Status NOT IN ('Cust Canceled', 'Canceled', 'Completed') "
        "ORDER BY o.OrdersID DESC LIMIT 1";

    int qstate = mysql_query(conn, query.c_str());
    if (qstate != 0) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res == nullptr) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_ROW row = mysql_fetch_row(res);
    if (row == nullptr) {
        cout << "\n\t\tNo orders found.\n" << endl;
        mysql_free_result(res);
        cout << "\n\t\tPress Enter to continue...";
        cin.ignore();
        cin.get();
        NewOrder();
        return;
    }

    int orderID = atoi(row[0]);

    cout << "\n\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";
    cout << "\t| ID |  ORDER TYPE |          KUNAFA                |   QUANTITY  |     ADD ON      |   QUANTITY   |      LOCATION          |  ORDER STATUS  | TOTAL (RM) | DELIVERY STATUS |  DELIVERY TIME  |\n";
    cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

    cout << "\t| " << setw(2) << row[0]
        << " | " << setw(11) << (row[1] ? row[1] : "")
        << " | " << setw(30) << ""
        << " | " << setw(11) << ""
        << " | " << setw(15) << ""
        << " | " << setw(12) << ""
        << " | " << setw(22) << (row[6] ? row[6] : "")
        << " | " << setw(14) << (row[7] ? row[7] : "")
        << " | " << right << setw(10) << fixed << setprecision(2) << atof(row[8])
        << " | " << setw(15) << (row[9] ? row[9] : "")
        << " | " << setw(15) << (row[10] ? row[10] : "") << " |\n";

    mysql_free_result(res);

    query = "SELECT KunafaID, K_Quantity, AddOnID, A_Quantity FROM order_menu WHERE OrdersID = " + to_string(atoi(row[0]));
    qstate = mysql_query(conn, query.c_str());
    if (qstate != 0) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    res = mysql_store_result(conn);
    if (res == nullptr) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    while (MYSQL_ROW itemRow = mysql_fetch_row(res)) {
        cout << "\t| " << setw(2) << ""
            << " | " << setw(11) << ""
            << " | " << setw(30) << (itemRow[0] ? GetKunafaName(atoi(itemRow[0])) : "")
            << " | " << setw(11) << (itemRow[1] ? itemRow[1] : "")
            << " | " << setw(15) << (itemRow[2] ? GetAddOnName(atoi(itemRow[2])) : "")
            << " | " << setw(12) << (itemRow[3] ? itemRow[3] : "")
            << " | " << setw(22) << ""
            << " | " << setw(14) << ""
            << " | " << setw(10) << ""
            << " | " << setw(15) << ""
            << " | " << setw(15) << "" << " |\n";
    }

    cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

    mysql_free_result(res);

    string Order_Status = "Order Placed";


    if (Order_Status == "Order Placed") {
        cout << "\n\t\tAre You Sure To Cancel This Order? (y/n): ";
        char confirm;
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            string cancelQuery = "UPDATE orders SET Order_Status = 'Cust Canceled' WHERE OrdersID = " + to_string(orderID);
            qstate = mysql_query(conn, cancelQuery.c_str());
            if (qstate != 0) {
                cout << "\n\t\tError canceling order ID " << to_string(orderID) << ". Error: " << mysql_error(conn) << endl;
            }
            else {
                cout << "\033[36m" << "\n\t\tOrder ID " << to_string(orderID) << " has been canceled successfully!" << "\033[0m" << endl;
            }
        }
        else if (confirm == 'n' || confirm == 'N') {
            cout << "\n\t\tOrder cancellation aborted." << endl;
        }
        else {
            cout << "\033[36m" << "\n\t\tInvalid choice. Please enter 'y' or 'n' only." << "\033[0m" << endl;
            system("pause");
            system("cls");
            CancelOrder();
            return;
        }
    }
    else {
        cout << "\033[36m" << "\n\t\tSorry, but you can only cancel this order when it's in 'Order Placed' \n" << "\033[0m" << endl;
    }

    system("pause");
    system("cls");
    CustMenu();
    return;
}


void OrderCust() {
    system("cls");
    cout << "\n\n" << endl;
    cout << "\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t\t\t\t\t\t\t                                 >> VIEW ORDER << " << "\033[0m" << endl;
    cout << "\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;



    string query = "SELECT o.OrdersID, o.Order_Type, om.KunafaID, om.K_Quantity, om.AddOnID, om.A_Quantity, o.Location, o.Order_Status, o.Total_Amount, o.Delivery_Status, o.Delivery_Time "
        "FROM orders o "
        "LEFT JOIN order_menu om ON o.OrdersID = om.OrdersID "
        "WHERE o.CustomerID = " + to_string(UserID) + " AND o.Order_Status NOT IN ('Cust Canceled') "
        "ORDER BY o.OrdersID DESC LIMIT 1";

    int qstate = mysql_query(conn, query.c_str());

    if (qstate != 0) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res == nullptr) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_ROW row = mysql_fetch_row(res);
    if (row == nullptr) {
        cout << "\n\t\tNo orders found.\n" << endl;
        mysql_free_result(res);
        cout << "\n\t\tPress Enter to continue...";
        cin.ignore();
        cin.get();
        NewOrder();
        return;
    }


    cout << "\n\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";
    cout << "\t| ID |  ORDER TYPE |          KUNAFA                |   QUANTITY  |     ADD ON      |   QUANTITY   |      LOCATION          |  ORDER STATUS  | TOTAL (RM) | DELIVERY STATUS |  DELIVERY TIME  |\n";
    cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

    cout << "\t| " << setw(2) << row[0]
        << " | " << setw(11) << (row[1] ? row[1] : "")
        << " | " << setw(30) << ""
        << " | " << setw(11) << ""
        << " | " << setw(15) << ""
        << " | " << setw(12) << ""
        << " | " << setw(22) << (row[6] ? row[6] : "")
        << " | " << setw(14) << (row[7] ? row[7] : "")
        << " | " << right << setw(10) << fixed << setprecision(2) << atof(row[8])
        << " | " << setw(15) << (row[9] ? row[9] : "")
        << " | " << setw(15) << (row[10] ? row[10] : "") << " |\n";

    string Order_Status = (row[7] != nullptr) ? row[7] : "";

    mysql_free_result(res);


    query = "SELECT KunafaID, K_Quantity, AddOnID, A_Quantity FROM order_menu WHERE OrdersID = " + to_string(atoi(row[0]));
    qstate = mysql_query(conn, query.c_str());

    if (qstate != 0) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    res = mysql_store_result(conn);
    if (res == nullptr) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }


    while (MYSQL_ROW additionalRow = mysql_fetch_row(res)) {
        cout << "\t| " << setw(2) << ""
            << " | " << setw(11) << ""
            << " | " << setw(30) << (additionalRow[0] ? GetKunafaName(atoi(additionalRow[0])) : "")
            << " | " << setw(11) << (additionalRow[1] ? additionalRow[1] : "")
            << " | " << setw(15) << (additionalRow[2] ? GetAddOnName(atoi(additionalRow[2])) : "")
            << " | " << setw(12) << (additionalRow[3] ? additionalRow[3] : "")
            << " | " << setw(22) << ""
            << " | " << setw(14) << ""
            << " | " << setw(10) << ""
            << " | " << setw(15) << ""
            << " | " << setw(15) << "" << " |\n";
    }

    cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";


    if (Order_Status == "Canceled") {
        cout << "\033[32m" << "\n\t\tWe apologize, there is an issue that happened that we have to cancel your order." << "\033[0m" << endl;
        system("pause");
        system("cls");
        CustMenu();
        return;
    }

    if (!Order_Status.empty()) {
        cout << "\033[36m" << "\n\t\tYou've already made a payment....Please Wait Patiently While We Preparing Your Order ^^\n\n" << "\033[0m" << endl;
        system("pause");
        system("cls");
        CustMenu();
        return;
    }

    char proceed;
    while (true) {
        cout << "\033[36m" << "\n\t\tWould You Like To Proceed To Payment to Complete Your Ordering? (y/n):  " << "\033[0m";
        cin >> proceed;

        if (proceed == 'y' || proceed == 'Y') {
            Payment();
            return;
        }
        else if (proceed == 'n' || proceed == 'N') {
            system("cls");
            CustMenu();
            return;
        }
        else {
            cout << "\033[31m" << "\n\t\tInvalid Choice. Please enter 'y' or 'n'.\n" << "\033[0m" << endl;
        }
    }
}


void Payment() {
    system("cls");
    cout << "\n\n" << endl;
    cout << "\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\033[36m" << "\t\t\t\t\t\t\t                                 >> PAYMENT << " << "\033[0m" << endl;
    cout << "\n\t\t------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n" << endl;

    string query = "SELECT o.OrdersID, o.Order_Type, om.KunafaID, om.K_Quantity, om.AddOnID, om.A_Quantity, o.Location, o.Order_Status, o.Total_Amount, o.Delivery_Status, o.Delivery_Time, p.PaymentDate "
        "FROM orders o "
        "LEFT JOIN order_menu om ON o.OrdersID = om.OrdersID "
        "LEFT JOIN payment p ON o.OrdersID = p.OrdersID "
        "WHERE o.CustomerID = " + to_string(UserID) + " ORDER BY o.OrdersID DESC LIMIT 1";

    int qstate = mysql_query(conn, query.c_str());

    if (qstate != 0) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res == nullptr) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_ROW row = mysql_fetch_row(res);
    if (row == nullptr) {
        cout << "\n\t\tNo orders found.\n" << endl;
        mysql_free_result(res);
        cout << "\n\t\tPress Enter to continue...";
        cin.ignore();
        cin.get();
        NewOrder();
        return;
    }

    int orderID = atoi(row[0]);
    string Order_Type = row[1] ? row[1] : "";
    double totalAmount = atof(row[8]);
    string orderStatus = row[7] ? row[7] : "";


    cout << "\n\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";
    cout << "\t| ID |  ORDER TYPE |          KUNAFA                |   QUANTITY  |     ADD ON      |   QUANTITY   |      LOCATION          |  ORDER STATUS  | TOTAL (RM) | DELIVERY STATUS |  DELIVERY TIME  |\n";
    cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

    cout << "\t| " << setw(2) << row[0]
        << " | " << setw(11) << (row[1] ? row[1] : "")
        << " | " << setw(30) << ""
        << " | " << setw(11) << ""
        << " | " << setw(15) << ""
        << " | " << setw(12) << ""
        << " | " << setw(22) << (row[6] ? row[6] : "")
        << " | " << setw(14) << (row[7] ? row[7] : "")
        << " | " << right << setw(10) << fixed << setprecision(2) << atof(row[8])
        << " | " << setw(15) << (row[9] ? row[9] : "")
        << " | " << setw(15) << (row[10] ? row[10] : "") << " |\n";

    mysql_free_result(res);


    query = "SELECT KunafaID, K_Quantity, AddOnID, A_Quantity FROM order_menu WHERE OrdersID = " + to_string(orderID);
    qstate = mysql_query(conn, query.c_str());

    if (qstate != 0) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    res = mysql_store_result(conn);
    if (res == nullptr) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }


    while (MYSQL_ROW additionalRow = mysql_fetch_row(res)) {
        cout << "\t| " << setw(2) << ""
            << " | " << setw(11) << ""
            << " | " << setw(30) << (additionalRow[0] ? GetKunafaName(atoi(additionalRow[0])) : "")
            << " | " << setw(11) << (additionalRow[1] ? additionalRow[1] : "")
            << " | " << setw(15) << (additionalRow[2] ? GetAddOnName(atoi(additionalRow[2])) : "")
            << " | " << setw(12) << (additionalRow[3] ? additionalRow[3] : "")
            << " | " << setw(22) << ""
            << " | " << setw(14) << ""
            << " | " << setw(10) << ""
            << " | " << setw(15) << ""
            << " | " << setw(15) << "" << " |\n";
    }

    cout << "\t+----+-------------+--------------------------------+-------------+-----------------+--------------+------------------------+----------------+------------+-----------------+-----------------+\n";

    mysql_free_result(res);

    char choose;
    cout << "\033[32m" << "\n\t\t*Choose Payment Method*\n" << "\033[0m" << endl;

    while (true) {
        if (Order_Type == "Pickup") {
            cout << "\n\t\tEnter [1] to pay through Debit Card";
            cout << "\n\n\t\tEnter [2] to pay CASH";
            cout << "\n\n\t\tPlease Choose: ";
            cin >> choose;

            if (choose == '1' || choose == '2') {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tInvalid choice. Please enter [1] or [2]." << "\033[0m" << endl;
            }
        }
        else if (Order_Type == "Delivery") {
            cout << "\n\t\tYou can only pay through Debit Card for delivery.\n";
            choose = '1';
            break;
        }
    }

    if (choose == '1') {
        string cardno, cvvno, expirydate;

        while (true) {
            cout << "\n\t\tEnter your Card Number (16-digit): ";
            cin >> cardno;
            if (cardno.length() == 16 && all_of(cardno.begin(), cardno.end(), ::isdigit)) {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tInvalid card number. Please enter a 16-digit number." << "\033[0m" << endl;
            }
        }

        while (true) {
            cout << "\n\t\tEnter your CVV Number (3-digit): ";
            cin >> cvvno;
            if (cvvno.length() == 3 && all_of(cvvno.begin(), cvvno.end(), ::isdigit)) {
                break;
            }
            else {
                cout << "\033[31m" << "\n\t\tInvalid CVV. Please enter a 3-digit number." << "\033[0m" << endl;
            }
        }

        while (true) {
            cout << "\n\t\tEnter Your Card Expiry Date (mm/yy): ";
            cin >> expirydate;

            if (expirydate.length() == 5 && expirydate[2] == '/') {
                string month = expirydate.substr(0, 2);
                string year = expirydate.substr(3, 2);

                if (all_of(month.begin(), month.end(), ::isdigit) && all_of(year.begin(), year.end(), ::isdigit)) {
                    int monthInt = stoi(month);
                    int yearInt = stoi(year);

                    if (monthInt >= 1 && monthInt <= 12) {
                        break;
                    }
                    else {
                        cout << "\033[31m" << "\n\t\tInvalid month. Please enter a month between 01 and 12." << "\033[0m" << endl;
                    }
                }
                else {
                    cout << "\033[31m" << "\n\t\tInvalid expiry date. Please enter in mm/yy format." << "\033[0m" << endl;
                }
            }
            else {
                cout << "\033[31m" << "\n\t\tInvalid expiry date format. Please enter in mm/yy format." << "\033[0m" << endl;
            }
        }

        system("cls");
        cout << "\033[32m" << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\tTHANK YOU FOR ORDERING KUNAFA WITH US. GENERATING BILL ";
        for (int a = 1; a < 8; a++) {
            this_thread::sleep_for(chrono::milliseconds(400));
            cout << "..." << "\033[0m";
        }

        system("cls");

        string updateQuery = "UPDATE orders SET Order_Status = 'Order Placed' WHERE OrdersID = " + to_string(orderID);
        if (mysql_query(conn, updateQuery.c_str())) {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\tError updating order status. Error: " << mysql_error(conn) << endl;
        }
        else {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\tThanks for ordering with us, your order has been placed!" << endl;

            string paymentQuery = "INSERT INTO payment (OrdersID, CustomerID, Type, Amount, Payment_Status, PaymentDate) VALUES (" + to_string(orderID) + ", " + to_string(UserID) + ", 'Debit Card', " + to_string(totalAmount) + ", 'Paid', CURRENT_DATE())";
            if (mysql_query(conn, paymentQuery.c_str())) {
                cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\tError inserting payment record. Error: " << mysql_error(conn) << endl;
            }
            else {
                cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\tPayment recorded successfully!" << endl;
            }

            Receipt(orderID);
        }
    }
    else if (choose == '2' && Order_Type == "Pickup") {
        system("cls");
        cout << "\033[32m" << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\tTHANK YOU FOR ORDERING KUNAFA WITH US. GENERATING BILL ";
        for (int a = 1; a < 8; a++) {
            this_thread::sleep_for(chrono::milliseconds(400));
            cout << "..." << "\033[0m" << endl;
        }

        system("cls");
        cout << "\033[32m" << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\tThanks for Ordering Kunafa With Us, Your Order Has Been Placed!" << "\033[0m" << endl;

        string updateQuery = "UPDATE orders SET Order_Status = 'Order Placed' WHERE OrdersID = " + to_string(orderID);
        if (mysql_query(conn, updateQuery.c_str())) {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\tError updating order status. Error: " << mysql_error(conn) << endl;
        }
        else {
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\tOrder status updated successfully!" << endl;

            string paymentQuery = "INSERT INTO payment (OrdersID, CustomerID, Type, Amount, Payment_Status, PaymentDate) VALUES (" + to_string(orderID) + ", " + to_string(UserID) + ", 'Cash', " + to_string(totalAmount) + ", 'Paid', CURRENT_DATE())";
            if (mysql_query(conn, paymentQuery.c_str())) {
                cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\tError inserting payment record. Error: " << mysql_error(conn) << endl;
            }
            else {
                cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\tPayment recorded successfully!" << endl;
            }

            Receipt(orderID);
        }
    }
    else if (choose == '2' && Order_Type == "Delivery") {
        cout << "\n\t\tYou cannot pay cash for delivery orders." << endl;
    }

    cout << "\n\t\tPress Enter to return to the menu...";
    cin.ignore();
    cin.get();
    system("cls");
    CustMenu();
}



void Receipt(int latestOrdersID) {
    system("cls");
    cout << "\n\n" << endl;
    cout << "\033[32m" << "\t\t\t\t       THANK YOU FOR ORDERING AT KUNAFA DELIGHTS!" << "\033[0m" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;
    cout << "\t\t\t\t\t\tPAYMENT RECEIPT" << endl;
    cout << "\n\t ------------------------------------------------------------------------------------------------\n" << endl;

    string query = "SELECT o.Order_Type, o.Location, o.Total_Amount, o.Order_Status, "
        "o.Delivery_Time, o.Delivery_Status, "
        "GROUP_CONCAT(k.KunafaID SEPARATOR ', ') AS KunafaIDs, "
        "GROUP_CONCAT(k.Kunafa_Name SEPARATOR ', ') AS KunafaNames, "
        "GROUP_CONCAT(om.K_Quantity SEPARATOR ', ') AS K_Quantity, "
        "GROUP_CONCAT(a.AddOnID SEPARATOR ', ') AS AddOnIDs, "
        "GROUP_CONCAT(a.AddOn_Name SEPARATOR ', ') AS Add_On, "
        "GROUP_CONCAT(om.A_Quantity SEPARATOR ', ') AS A_Quantity "
        "FROM orders o "
        "LEFT JOIN order_menu om ON o.OrdersID = om.OrdersID "
        "LEFT JOIN kunafa k ON om.KunafaID = k.KunafaID "
        "LEFT JOIN add_on a ON om.AddOnID = a.AddOnID "
        "WHERE o.OrdersID = " + to_string(latestOrdersID) + " "
        "GROUP BY o.OrdersID";

    int qstate = mysql_query(conn, query.c_str());

    if (qstate != 0) {
        cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* res = mysql_store_result(conn);
    if (res == nullptr) {
        cout << "\n\t\tNo results found." << endl;
        return;
    }

    MYSQL_ROW row = mysql_fetch_row(res);
    if (row) {
        int orderID = latestOrdersID;
        string orderType = row[0] ? row[0] : "";
        string deliveryLocation = (orderType == "Delivery") ? row[1] : "N/A";
        double totalAmount = atof(row[2]);
        string orderStatus = row[3] ? row[3] : "";
        string deliveryTime = row[4] ? row[4] : "N/A";
        string deliveryStatus = row[5] ? row[5] : "N/A";

        cout << "\033[36m" << "\n\t\tOrder ID: " << orderID << "\033[0m" << endl;
        cout << "\n\t\tOrder Type: " << orderType << endl;

        if (orderType == "Delivery") {
            cout << "\n\t\tDelivery Location: " << deliveryLocation << endl;
            cout << "\n\t\tDelivery Time: " << deliveryTime << endl;
            cout << "\n\t\tDelivery Fee: RM 3.00" << endl;
        }

        cout << "\n\n\t                  Item Name                                      |   Qty  |   Total Price(RM) \n";
        cout << "\t ----------------------------------------------------------------|--------|--------------------\n";
        cout << "\t                                                                 |        |                    \n";
        cout << "\t                Kunafa:                                          |        |                    \n";

        double totalKunafaPrice = 0.0;
        if (row[7]) {
            string kunafaIDs = row[6];
            string kunafaNames = row[7];
            string kunafaQuantities = row[8];
            istringstream kunafaIDStream(kunafaIDs);
            istringstream kunafaNameStream(kunafaNames);
            istringstream quantityStream(kunafaQuantities);
            string kunafaID, kunafaName, quantity;


            while (getline(kunafaIDStream, kunafaID, ',') &&
                getline(kunafaNameStream, kunafaName, ',') &&
                getline(quantityStream, quantity, ',')) {
                double price = GetKunafaPrice(atoi(kunafaID.c_str()));
                double kunafaTotal = price * atof(quantity.c_str());
                totalKunafaPrice += kunafaTotal;
                cout << "\t                " << left << setw(48) << kunafaName
                    << " | " << setw(6) << quantity
                    << " | " << fixed << setprecision(2) << setw(24) << kunafaTotal << " \n";
            }
        }

        cout << "\t                                                                 |        |                    \n";
        cout << "\t                Add-On:                                          |        |                    \n";

        double totalAddOnPrice = 0.0;
        if (row[9]) {
            string addOnIDs = row[9];
            string addOnNames = row[10];
            string addOnQuantities = row[11];
            istringstream addOnIDStream(addOnIDs);
            istringstream addOnNameStream(addOnNames);
            istringstream addOnQuantityStream(addOnQuantities);
            string addOnID, addOnName, addOnQuantity;

            while (getline(addOnIDStream, addOnID, ',') &&
                getline(addOnNameStream, addOnName, ',') &&
                getline(addOnQuantityStream, addOnQuantity, ',')) {
                double price = GetAddOnPrice(atoi(addOnID.c_str()));
                double addOnTotal = price * atof(addOnQuantity.c_str());
                totalAddOnPrice += addOnTotal;
                cout << "\t                " << left << setw(48) << addOnName
                    << " | " << setw(6) << addOnQuantity
                    << " | " << fixed << setprecision(2) << setw(24) << addOnTotal << " \n";
            }
        }

        cout << "\t ----------------------------------------------------------------|--------|--------------------\n";

        double grandTotal = totalKunafaPrice + totalAddOnPrice;
        if (orderType == "Delivery") {
            grandTotal += 3.00;
            cout << "\033[32m" << "\t\t\t\t\t\t\t  Subtotal + Delivery Fee = RM " << setprecision(2) << grandTotal << "\033[0m" << endl;
        }
        else {
            cout << "\033[32m" << "\t\t\t\t\t\t\t\t\t Subtotal = RM " << setprecision(2) << grandTotal << "\033[0m" << endl;
        }

        cout << "\n\t\tOrder Status: " << orderStatus << endl;
        cout << "\n\t\tDelivery Status: " << deliveryStatus << endl;

        string paymentQuery = "SELECT PaymentDate, Type FROM payment WHERE OrdersID = " + to_string(orderID);
        MYSQL_RES* paymentRes;

        if (mysql_query(conn, paymentQuery.c_str())) {
            cout << "\n\t\tQuery Problem: " << mysql_error(conn) << endl;
            return;
        }

        paymentRes = mysql_store_result(conn);
        if (paymentRes) {
            MYSQL_ROW paymentRow = mysql_fetch_row(paymentRes);
            if (paymentRow) {
                if (paymentRow[0]) {
                    cout << "\n\t\tPayment Date: " << paymentRow[0] << endl;
                }
                if (paymentRow[1]) {
                    cout << "\n\t\tPayment Type: " << paymentRow[1] << endl;
                }
            }
            mysql_free_result(paymentRes);
        }

        cout << "\n\t ------------------------------------------------------------------------------------------------\n";
    }
    mysql_free_result(res);
}


