#include <iostream>
#include <string>
using namespace std;

// Performs modulo-2 division and returns the CRC remainder.
string calculateCRC(string data, const string &generator) {
    string temp = data;
    int dataLen = (int)temp.length();
    int genLen = (int)generator.length();

    for (int i = 0; i <= dataLen - genLen; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < genLen; j++) {
                temp[i + j] = (temp[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    return temp.substr(dataLen - genLen + 1);
}

bool isZeroRemainder(const string &remainder) {
    return remainder.find('1') == string::npos;
}

bool isBinary(const string &s) {
    for (char bit : s) {
        if (bit != '0' && bit != '1')
            return false;
    }
    return !s.empty();
}

int main() {
    string data, generator, appended, remainder, codeword, received;

    cout << "Enter data bits: ";
    cin >> data;
    cout << "Enter generator bits: ";
    cin >> generator;

    if (!isBinary(data) || !isBinary(generator) || generator.length() < 2 || generator[0] != '1') {
        cout << "Invalid input. Enter binary strings and a valid generator.\n";
        return 1;
    }

    appended = data + string(generator.length() - 1, '0');
    remainder = calculateCRC(appended, generator);
    codeword = data + remainder;

    cout << "\nCRC Remainder: " << remainder << endl;
    cout << "Transmitted Codeword: " << codeword << endl;

    cout << "\nEnter received codeword: ";
    cin >> received;
    if (!isBinary(received) || received.length() < generator.length()) {
        cout << "Invalid received codeword.\n";
        return 1;
    }

    string check = calculateCRC(received, generator);
    if (isZeroRemainder(check)) {
        cout << "No error detected.\n";
        return 0;
    }

    cout << "Error detected. Trying single-bit correction...\n";

    // This is an additional trial-and-check feature; standard CRC itself detects errors.
    bool corrected = false;
    for (int i = 0; i < (int)received.length(); i++) {
        string test = received;
        test[i] = (test[i] == '0') ? '1' : '0';

        if (isZeroRemainder(calculateCRC(test, generator))) {
            cout << "Single-bit error candidate found at position " << i + 1 << ".\n";
            cout << "Corrected codeword: " << test << endl;
            corrected = true;
            break;
        }
    }

    if (!corrected)
        cout << "Single-bit correction could not be identified.\n";

    return 0;
}
