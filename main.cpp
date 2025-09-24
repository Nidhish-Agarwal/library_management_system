#include <iostream>
#include "Library.h"
#include <windows.h>
using namespace std;

// g++ main.cpp classes/Book/Book.cpp classes/Member/Member.cpp classes/Library/Library.cpp classes/Transaction/Transaction.cpp -o library.exe

int main()
{
    Library library("data/books.txt", "data/members.txt", "data/transactions.txt");

    int choice = 0;

    int currentMemberId = -1;

    while (choice != 3)
    {
        // system("cls");
        cout << "\n===== Main Menu =====\n";
        cout << "1. Admin\n";
        cout << "2. Member\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int adminChoice = 0;
            while (adminChoice != 6)
            {

                cout << "\n===== Admin Menu =====\n";
                cout << "1. Add Book\n";
                cout << "2. View All Books\n";
                cout << "3. Search Book\n";
                cout << "4. View All Members\n";
                cout << "5. View All Transactions\n";
                cout << "6. Exit to Main Menu\n";
                cout << "Enter choice: ";
                cin >> adminChoice;

                switch (adminChoice)
                {
                case 1:
                    library.addBook();
                    system("cls");
                    break;
                case 2:
                    library.viewAllBooks();
                    break;
                case 3:
                    library.searchBook();
                    break;
                case 4:
                    library.viewAllMembers();
                    break;
                case 5:
                    library.viewAllTransactions();
                    break;
                case 6:
                    cout << "Returning to Main Menu...\n";
                    break;
                default:
                    cout << "Invalid option.\n";
                    break;
                }
            }
        }
        else if (choice == 2)
        {
            int memberChoice = 0;

            while (memberChoice != 6)
            {

                cout << "\n===== Member Menu =====\n";
                cout << "1. Register (new member)\n";
                cout << "2. Login (enter Member ID)\n";
                cout << "3. Borrow Book\n";
                cout << "4. Return Book\n";
                cout << "5. View My Transactions\n";
                cout << "6. Exit to Main Menu\n";
                cout << "Enter choice: ";
                cin >> memberChoice;

                switch (memberChoice)
                {
                case 1:
                    library.addMember();
                    system("cls");
                    break;

                case 2:
                {
                    cout << "Enter Member ID: ";
                    cin >> currentMemberId;
                    if (!library.memberExists(currentMemberId))
                    {
                        cout << "Invalid Member ID.\n";
                        currentMemberId = -1;
                    }
                    else
                    {
                        cout << "\nLogin successful.\n";
                    }
                    Sleep(2000);
                    break;
                }

                case 3:
                    if (currentMemberId != -1)
                    {
                        library.borrowBook(currentMemberId);
                        Sleep(2000);
                        system("cls");
                    }
                    else
                    {
                        cout << "\nPlease login first!\n";
                        Sleep(2000);
                    }
                    break;

                case 4:
                    if (currentMemberId != -1)
                    {
                        library.returnBook(currentMemberId);
                        Sleep(2000);
                        system("cls");
                    }
                    else
                    {
                        cout << "\nPlease login first!\n";
                        Sleep(2000);
                    }
                    break;

                case 5:
                    if (currentMemberId != -1)
                    {
                        library.viewMemberTransactions(currentMemberId);
                        Sleep(2000);
                    }
                    else
                    {
                        cout << "\nPlease login first!\n";
                        Sleep(2000);
                    }
                    break;

                case 6:
                    cout << "Returning to Main Menu...\n";
                    break;

                default:
                    cout << "Invalid option.\n";
                    break;
                }
            }
        }
        else if (choice == 3)
        {
            library.saveData();
            cout << "Exiting Program.....\n";
        }
        else
        {
            cout << "Invalid Input. Try Again\n";
        }
    }

    return 0;
}