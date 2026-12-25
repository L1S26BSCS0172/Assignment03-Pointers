/*
 * Name       : Muhammad Faizan
 * Reg No     : L1S26BSCS0172
 * Assignment : 03 - Pointers
 * Question   : Q5 - Seat Booking
 */

#include <iostream>
#include <fstream>
using namespace std;

// row[i]
void loadSeats(int* row, int n);
// moving pointer, no [ ]
void saveSeats(const int* row, int n);
// *(first + i), no [ ]
bool allSame(const int* first, int count, int value);
// moving pointer, no [ ]
void markSeats(int* first, int count, int value);
// *(row + i), no [ ]
int  countFree(const int* row, int n);

int main() {
    int row[20];
    int choice = 0, start, count;
    loadSeats(row, 20);

    do {
        cout << "===== Seat Booking =====" << endl;
        cout << "1. Show seats" << endl;
        cout << "2. Book seats" << endl;
        cout << "3. Cancel seats" << endl;
        cout << "4. Count free seats" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        if (!(cin >> choice))
            break;

        if (choice == 1) {
            cout << "Seats: ";
            for (int i = 0; i < 20; i++) {
                if (row[i] == 1)
                    cout << "X";
                else
                    cout << ".";
            }
            cout << endl;
        }
        else if (choice == 2 || choice == 3) {
            cout << "Enter first seat and how many: ";
            if (!(cin >> start >> count))
                break;

            if (count < 1 || start < 1 || count > 21 - start) {
                cout << "Invalid seats!" << endl;
            }
            else if (choice == 2) {
                if (!allSame(row + start - 1, count, 0)) {
                    cout << "Seats not available!" << endl;
                }
                else {
                    markSeats(row + start - 1, count, 1);
                    saveSeats(row, 20);
                    cout << "Booked seats " << start << " to "
                        << start + count - 1 << "." << endl;
                }
            }
            else {
                if (!allSame(row + start - 1, count, 1)) {
                    cout << "Those seats are not all booked!" << endl;
                }
                else {
                    markSeats(row + start - 1, count, 0);
                    saveSeats(row, 20);
                    cout << "Cancelled seats " << start << " to "
                        << start + count - 1 << "." << endl;
                }
            }
        }
        else if (choice == 4) {
            cout << "Free seats: " << countFree(row, 20) << endl;
        }
        else if (choice == 5) {
            cout << "Goodbye!" << endl;
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 5);

    return 0;
}

void loadSeats(int* row, int n) {
    for (int i = 0; i < n; i++)
        row[i] = 0;

    ifstream inFile("seats.txt");
    if (!inFile)
        return;

    for (int i = 0; i < n; i++)
        inFile >> row[i];
}

void saveSeats(const int* row, int n) {
    ofstream outFile("seats.txt");
    for (const int* p = row; p < row + n; p++)
        outFile << *p << " ";
    outFile << endl;
}

bool allSame(const int* first, int count, int value) {
    for (int i = 0; i < count; i++)
        if (*(first + i) != value)
            return false;
    return true;
}

void markSeats(int* first, int count, int value) {
    for (int* p = first; p < first + count; p++)
        *p = value;
}

int countFree(const int* row, int n) {
    int freeSeats = 0;
    for (int i = 0; i < n; i++)
        if (*(row + i) == 0)
            freeSeats++;
    return freeSeats;
}
