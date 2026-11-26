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

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress = {};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&serverAddress, sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "Connection to server failed.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to TCP Server.\n";
    string message = "Hello Server! This is TCP Client.";
    int bytesSent = send(clientSocket, message.c_str(), (int)message.length(), 0);

    if (bytesSent == SOCKET_ERROR) {
        cout << "Message sending failed.\n";
    } else {
        cout << "Message sent to server.\n";

        char buffer[1024] = {0};
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            cout << "Message from server: " << buffer << endl;
        } else {
            cout << "Message reception failed.\n";
        }
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}
