#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    int totalFrames;
    cout << "Enter number of frames to send: ";
    cin >> totalFrames;

    if (totalFrames < 1) {
        cout << "Enter at least one frame.\n";
        return 1;
    }

    srand((unsigned)time(0));

    for (int frame = 0; frame < totalFrames; frame++) {
        bool ackReceived = false;

        while (!ackReceived) {
            cout << "\nSender: Sending Frame " << frame << endl;
            int lost = rand() % 10;  // 30% simulated loss

            if (lost < 3) {
                cout << "Frame " << frame << " lost. Timeout!\n";
                cout << "Sender: Resending Frame " << frame << endl;
                continue;
            }

            cout << "Receiver: Frame " << frame << " received successfully.\n";
            cout << "Receiver: Sending ACK " << frame << endl;
            ackReceived = true;
        }
    }

    cout << "\nAll frames sent successfully using Stop and Wait ARQ.\n";
    return 0;
}
