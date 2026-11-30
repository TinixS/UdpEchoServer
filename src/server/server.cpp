#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdio.h>

#pragma comment(lib, "Ws2_32.lib")

int Server()
{
    FreeConsole();
    BOOL open_Console = AllocConsole();

    if (open_Console)
    {
        FILE *file;

        freopen_s(&file, "CONOUT$", "w", stdout);
        freopen_s(&file, "CONOUT$", "w", stderr);
        freopen_s(&file, "CONIN$", "r", stdin);

        std::cout << "UDP Server started!" << std::endl;
        std::cout << "Waiting for connections..." << std::endl;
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
    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (serverSocket == INVALID_SOCKET)
    {
        std::cout << "Error initializaion socket: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }
    else
    {
        std::cout << "Server socket is initializaion" << std::endl;
    }
    sockaddr_in servInfo = {};
    servInfo.sin_family = AF_INET;
    servInfo.sin_port = htons(1234);
    in_addr ip_to_num{};
    stat = inet_pton(AF_INET, "127.0.0.1", &ip_to_num);
    if (stat <= 0)
    {
        std::cout << "Error in IP" << std::endl;
    }
    servInfo.sin_addr = ip_to_num;

    stat = bind(serverSocket, (sockaddr *)&servInfo, sizeof(servInfo));
    if (stat != 0)
    {
        std::cout << "Error bind socket on server";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }
    char buffer[1024];

    while (true)
    {
        sockaddr_in clientInfo{};
        int client_Info_Len = sizeof(clientInfo);
        int recieve = recvfrom(serverSocket, (char *)buffer, sizeof(buffer), NULL, (sockaddr *)&clientInfo, &client_Info_Len);
        if (recieve == SOCKET_ERROR)
        {
            std::cout << "Error recieve datagramm";
            WSACleanup();
            return 1;
        }

        std::cout << "your message is: ";
        std::cout.write(buffer, recieve);
        std::cout << std::endl;

        int send_To_Client = sendto(serverSocket, (char *)buffer, recieve, 0, (sockaddr *)&clientInfo, client_Info_Len);
    }
}