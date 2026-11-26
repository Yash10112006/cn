#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

const int PORT = 8081;

int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "Winsock initialization failed.\n";
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress = {}, clientAddress = {};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(serverSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "Bind failed. Error: " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "UDP Server waiting for a message on port " << PORT << "...\n";
    char buffer[1024] = {0};
    int clientLength = sizeof(clientAddress);

    int bytesReceived = recvfrom(serverSocket, buffer, sizeof(buffer) - 1, 0,
                                 (sockaddr*)&clientAddress, &clientLength);

    if (bytesReceived != SOCKET_ERROR) {
        buffer[bytesReceived] = '\0';
        cout << "Message from client: " << buffer << endl;

        string reply = "Hello Client! UDP message received successfully.";
        int bytesSent = sendto(serverSocket, reply.c_str(), (int)reply.length(), 0,
                               (sockaddr*)&clientAddress, clientLength);
        if (bytesSent != SOCKET_ERROR)
            cout << "Response sent to client.\n";
        else
            cout << "Response sending failed.\n";
    } else {
        cout << "Message reception failed. Error: " << WSAGetLastError() << endl;
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
