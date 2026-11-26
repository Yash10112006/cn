#include <iostream>
using namespace std;

int main() {
    int data[30], code[50] = {0}, received[50] = {0};
    int m, r = 0, totalBits;

    cout << "Enter number of data bits (maximum 20): ";
    cin >> m;
    if (m < 1 || m > 20) {
        cout << "Invalid number of data bits.\n";
        return 1;
    }

    cout << "Enter data bits (0 or 1):\n";
    for (int i = 1; i <= m; i++) {
        cin >> data[i];
        if (data[i] != 0 && data[i] != 1) {
            cout << "Invalid bit. Enter only 0 or 1.\n";
            return 1;
        }
    }

    // Find the number of parity bits: 2^r >= m + r + 1.
    while ((1 << r) < (m + r + 1))
        r++;

    totalBits = m + r;

    // Put parity bits at positions 1, 2, 4, 8, ... and data in other positions.
    int dataIndex = 1;
    for (int i = 1; i <= totalBits; i++) {
        if ((i & (i - 1)) == 0)
            code[i] = 0;
        else
            code[i] = data[dataIndex++];
    }

    // Calculate even parity bits.
    for (int i = 0; i < r; i++) {
        int pos = 1 << i;
        int parity = 0;

        for (int j = 1; j <= totalBits; j++) {
            if (j & pos)
                parity ^= code[j];
        }
        code[pos] = parity;
    }

    cout << "\nGenerated Hamming Code: ";
    for (int i = 1; i <= totalBits; i++)
        cout << code[i];
    cout << endl;

    cout << "Enter received Hamming code (" << totalBits << " bits):\n";
    for (int i = 1; i <= totalBits; i++) {
        cin >> received[i];
        if (received[i] != 0 && received[i] != 1) {
            cout << "Invalid bit. Enter only 0 or 1.\n";
            return 1;
        }
    }

    // Calculate syndrome to identify the error position.
    int errorPosition = 0;
    for (int i = 0; i < r; i++) {
        int pos = 1 << i;
        int parity = 0;

        for (int j = 1; j <= totalBits; j++) {
            if (j & pos)
                parity ^= received[j];
        }
        if (parity)
            errorPosition += pos;
    }

    if (errorPosition == 0) {
        cout << "No error detected.\n";
    } else if (errorPosition <= totalBits) {
        cout << "Single-bit error detected at position " << errorPosition << ".\n";
        received[errorPosition] ^= 1;
        cout << "Corrected Hamming Code: ";
        for (int i = 1; i <= totalBits; i++)
            cout << received[i];
        cout << endl;
    } else {
        cout << "Syndrome is outside the codeword. Check for multiple-bit errors.\n";
    }

    return 0;
}
