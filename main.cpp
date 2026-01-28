#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;
void tcpConnect();

int main() {
    cout << "Hello World!" << endl;
    tcpConnect();
    return 0;
}

void tcpConnect() {
    WSADATA wsadata;
    int initializationResult = WSAStartup(MAKEWORD(2, 2), &wsadata);

    addrinfo hints{};
    ZeroMemory(&hints, sizeof(hints));
    hints.ai_family = AF_INET;       // Specifies the IPv4 address family
    hints.ai_socktype = SOCK_STREAM; // Specifies a stream socket (TCP)
    hints.ai_protocol = IPPROTO_TCP; // Specifies the TCP protocol

    addrinfo *result = nullptr;
    DWORD returnValue = getaddrinfo("www.google.com", "http", &hints, &result);

    if (returnValue != 0) {
        cerr << "yummy error" << endl;
        return;
    }

    addrinfo *ptr = result;
    SOCKET ConnectSocket = INVALID_SOCKET;

    ConnectSocket = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol);
    if (ConnectSocket == INVALID_SOCKET) {
        cerr << "yummy error 2 electric boogaloo";
        freeaddrinfo(result);
        WSACleanup();
        return;
    }

    DWORD connectReturnValue = connect(ConnectSocket, ptr->ai_addr, (int) ptr->ai_addrlen);
    if (connectReturnValue == SOCKET_ERROR) {
        closesocket(ConnectSocket);
        ConnectSocket = INVALID_SOCKET;
        freeaddrinfo(result);
        WSACleanup();
        return;
    }

    const char *sendBuff = "GET / HTTP/1.1\r\n"
                           "Host: www.google.com\r\n"
                           "\r\n";
    connectReturnValue = send(ConnectSocket, sendBuff, (int) strlen(sendBuff), 0);
    if (connectReturnValue == SOCKET_ERROR) {
        closesocket(ConnectSocket);
        ConnectSocket = INVALID_SOCKET;
        freeaddrinfo(result);
        WSACleanup();
        return;
    }

    connectReturnValue = shutdown(ConnectSocket, SD_SEND);
    if (connectReturnValue == SOCKET_ERROR) {
        closesocket(ConnectSocket);
        ConnectSocket = INVALID_SOCKET;
        freeaddrinfo(result);
        WSACleanup();
        return;
    }

    char recvbuf[512];
    do {
        connectReturnValue = recv(ConnectSocket, recvbuf, 512, 0);
        if (connectReturnValue > 0) {
            cout << recvbuf;
        } else {
            cout << "closed" << endl;
        }
    } while (connectReturnValue > 0);

    cout << endl << endl;

    closesocket(ConnectSocket);
    freeaddrinfo(result);
    WSACleanup();
}