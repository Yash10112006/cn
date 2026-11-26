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

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (clientSocket == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddress = {};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
    int serverLength = sizeof(serverAddress);

    string message = "Hello Server! This is UDP Client.";
    int bytesSent = sendto(clientSocket, message.c_str(), (int)message.length(), 0,
                           (sockaddr*)&serverAddress, serverLength);

    if (bytesSent == SOCKET_ERROR) {
        cout << "Message sending failed. Error: " << WSAGetLastError() << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Message sent to UDP Server.\n";

    char buffer[1024] = {0};
    int bytesReceived = recvfrom(clientSocket, buffer, sizeof(buffer) - 1, 0,
                                 (sockaddr*)&serverAddress, &serverLength);

    if (bytesReceived != SOCKET_ERROR) {
        buffer[bytesReceived] = '\0';
        cout << "Message from server: " << buffer << endl;
    } else {
        cout << "Message reception failed. Error: " << WSAGetLastError() << endl;
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}
