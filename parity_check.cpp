#include <iostream>
using namespace std;

const int ROWS = 4;
const int COLS = 4;

void printMatrix(int a[ROWS + 1][COLS + 1]) {
    for (int i = 0; i <= ROWS; i++) {
        for (int j = 0; j <= COLS; j++)
            cout << a[i][j] << " ";
        cout << endl;
    }
}

int main() {
    int data[ROWS][COLS];
    int received[ROWS + 1][COLS + 1];

    cout << "Enter 4 x 4 data bits (0 or 1):\n";
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cin >> data[i][j];
            if (data[i][j] != 0 && data[i][j] != 1) {
                cout << "Invalid bit. Enter only 0 or 1.\n";
                return 1;
            }
        }
    }

    // Copy data and calculate even parity for each row.
    for (int i = 0; i < ROWS; i++) {
        int parity = 0;
        for (int j = 0; j < COLS; j++) {
            received[i][j] = data[i][j];
            parity ^= data[i][j];
        }
        received[i][COLS] = parity;
    }

    // Calculate even parity for each column, including the parity column.
    for (int j = 0; j <= COLS; j++) {
        int parity = 0;
        for (int i = 0; i < ROWS; i++)
            parity ^= received[i][j];
        received[ROWS][j] = parity;
    }

    cout << "\nTransmitted 5 x 5 matrix:\n";
    printMatrix(received);

    cout << "\nEnter the received 5 x 5 matrix (enter all 25 bits):\n";
    for (int i = 0; i <= ROWS; i++) {
        for (int j = 0; j <= COLS; j++) {
            cin >> received[i][j];
            if (received[i][j] != 0 && received[i][j] != 1) {
                cout << "Invalid bit. Enter only 0 or 1.\n";
                return 1;
            }
        }
    }

    // Check all five rows and columns, including parity row and column.
    int errorRow = -1, errorCol = -1;
    for (int i = 0; i <= ROWS; i++) {
        int parity = 0;
        for (int j = 0; j <= COLS; j++)
            parity ^= received[i][j];
        if (parity != 0)
            errorRow = i;
    }

    for (int j = 0; j <= COLS; j++) {
        int parity = 0;
        for (int i = 0; i <= ROWS; i++)
            parity ^= received[i][j];
        if (parity != 0)
            errorCol = j;
    }

    if (errorRow == -1 && errorCol == -1) {
        cout << "\nNo error detected.\n";
    } else if (errorRow != -1 && errorCol != -1) {
        cout << "\nSingle-bit error detected at row " << errorRow + 1
             << ", column " << errorCol + 1 << ".\n";
        received[errorRow][errorCol] ^= 1;
        cout << "Error corrected. Corrected matrix:\n";
        printMatrix(received);
    } else {
        cout << "\nError detected, but a single-bit error location could not be identified.\n";
    }

    return 0;
}
