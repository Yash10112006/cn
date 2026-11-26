#include <iostream>
#include <cstdint>
using namespace std;

void printIP(uint32_t ip) {
    cout << ((ip >> 24) & 255U) << "."
         << ((ip >> 16) & 255U) << "."
         << ((ip >> 8) & 255U) << "."
         << (ip & 255U);
}

int main() {
    unsigned int a, b, c, d;
    int cidr, n, borrow = 0;

    cout << "Enter IP octets, CIDR and number of subnets:\n";
    cout << "Example: 192 168 1 0 24 4\n";
    cin >> a >> b >> c >> d >> cidr >> n;

    if (a > 255 || b > 255 || c > 255 || d > 255 ||
        cidr < 1 || cidr > 30 || n < 1) {
        cout << "Invalid input.\n";
        return 1;
    }

    // Find the number of borrowed bits: 2^borrow must be at least n.
    while ((1U << borrow) < (unsigned int)n)
        borrow++;

    int newCidr = cidr + borrow;
    if (newCidr > 30) {
        cout << "Too many subnets for this network prefix.\n";
        return 1;
    }

    // Combine four octets into one 32-bit IPv4 number.
    uint32_t ip = (a << 24) | (b << 16) | (c << 8) | d;

    uint32_t oldMask = 0xFFFFFFFFU << (32 - cidr);
    uint32_t mask = 0xFFFFFFFFU << (32 - newCidr);
    uint32_t netbase = ip & oldMask;
    uint32_t block = 1U << (32 - newCidr);

    cout << "\nNew Subnet Mask: ";
    printIP(mask);
    cout << " (/" << newCidr << ")\n";
    cout << "Addresses per subnet: " << block << endl;
    cout << "Usable hosts per subnet: " << block - 2 << endl;

    for (int i = 0; i < n; i++) {
        uint32_t network = netbase + i * block;
        uint32_t broadcast = network + block - 1;

        cout << "\n--- Subnet " << i + 1 << " ---\n";
        cout << "Network ID: ";
        printIP(network);

        cout << "\nHost Range: ";
        printIP(network + 1);
        cout << " - ";
        printIP(broadcast - 1);

        cout << "\nBroadcast: ";
        printIP(broadcast);
        cout << endl;
    }

    return 0;
}
