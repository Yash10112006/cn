#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

int main() {
    const int totalFrames = 8;
    const int windowSize = 4;
    int base = 0;

    srand((unsigned)time(0));
    cout << "----- Go-Back-N ARQ -----\n";

    while (base < totalFrames) {
        int windowEnd = min(base + windowSize, totalFrames);
        int errorFrame = -1;

        cout << "\nSender Window: " << base << " to " << windowEnd - 1 << endl;

        for (int i = base; i < windowEnd; i++) {
            cout << "Sending Frame " << i << endl;
            int lost = rand() % 5;  // 20% simulated loss

            if (lost == 0 && errorFrame == -1) {
                errorFrame = i;
                cout << "Frame " << i << " lost!\n";
            }
            else if (errorFrame == -1) {
                cout << "Receiver: Frame " << i << " received. ACK " << i << " sent.\n";
            }
            else {
                cout << "Receiver: Frame " << i << " discarded (out of order).\n";
            }
        }

        if (errorFrame == -1) {
            cout << "All frames in this window acknowledged.\n";
            base = windowEnd;
        }
        else {
            cout << "Timeout! Going back to Frame " << errorFrame << ".\n";
            base = errorFrame;
        }
    }

    cout << "\nAll frames transmitted successfully using Go-Back-N ARQ.\n";
    return 0;
}
