#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdio.h>

#pragma comment(lib, "Ws2_32.lib")

int Client()
{
    FreeConsole();
    BOOL open_Console = AllocConsole();

    if (open_Console)
    {
        FILE *file;

        freopen_s(&file, "CONOUT$", "w", stdout);
        freopen_s(&file, "CONOUT$", "w", stderr);
        freopen_s(&file, "CONIN$", "r", stdin);

        std::cout << "UDP client started!" << std::endl;
    }
    else
    {
        GetLastError();
    }

    WSADATA wsData;

    int stat = WSAStartup(MAKEWORD(2, 2), &wsData);
    if (stat != 0)
    {
        std::cout << "Error initializaion WinSock" << std::endl;
        std::cout << WSAGetLastError() << std::endl;
        return 1;
    }
    else
    {
        std::cout << "WinSock initializaion succes" << std::endl;
    }
    SOCKET client_Socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_Socket == INVALID_SOCKET)
    {
        std::cout << "Error initializaion socket: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }
    else
    {
        std::cout << "Client socket is initializaion" << std::endl;
    }
    sockaddr_in clientInfo = {};
    clientInfo.sin_family = AF_INET;
    clientInfo.sin_port = htons(1234);
    in_addr ip_to_num{};
    stat = inet_pton(AF_INET, "127.0.0.1", &ip_to_num);
    if (stat <= 0)
    {
        std::cout << "Error in IP" << std::endl;
    }
    clientInfo.sin_addr = ip_to_num;

    stat = connect(client_Socket, (sockaddr *)&clientInfo, sizeof(clientInfo));
    if (stat != 0)
    {
        std::cout << "Error connect socket";
        closesocket(client_Socket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];
    std::string user_Message;

    while (true)
    {
        std::getline(std::cin, user_Message);

        int send_Message = send(client_Socket, user_Message.c_str(), (int)user_Message.size(), 0);
        if (send_Message == SOCKET_ERROR)
        {
            std::cout << "Error send: " << WSAGetLastError() << std::endl;
            continue;
        }

        int received = recv(client_Socket, buffer, sizeof(buffer), 0);
        if (received == SOCKET_ERROR)
        {
            std::cout << "Error recv: " << WSAGetLastError() << std::endl;
            continue;
        }

        std::cout << "Server replied: ";
        std::cout.write(buffer, received);
        std::cout << std::endl;
    }
}