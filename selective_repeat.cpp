#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

int main() {
    const int totalFrames = 8;
    const int windowSize = 4;
    bool received[totalFrames] = {false};
    int base = 0;

    srand((unsigned)time(0));
    cout << "----- Selective Repeat ARQ -----\n";

    while (base < totalFrames) {
        int windowEnd = min(base + windowSize, totalFrames);
        cout << "\nWindow: " << base << " to " << windowEnd - 1 << endl;

        for (int i = base; i < windowEnd; i++) {
            if (received[i])
                continue;

            cout << "Sending Frame " << i << endl;
            int lost = rand() % 4;  // 25% simulated loss

            if (lost == 0) {
                cout << "Frame " << i << " lost!\n";
                continue;
            }

            cout << "Frame " << i << " received and buffered.\n";
            cout << "ACK " << i << " sent.\n";
            received[i] = true;
        }

        // Deliver only consecutive frames, starting from base.
        while (base < totalFrames && received[base]) {
            cout << "Delivering Frame " << base << endl;
            base++;
        }
    }

    cout << "\nAll frames transmitted successfully using Selective Repeat ARQ.\n";
    return 0;
}
