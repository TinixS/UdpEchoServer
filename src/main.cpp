#include <iostream>
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

class StartServer
{
public:
    StartServer()
    {
    }

    ~StartServer()
    {
    }
};

int main()
{

    WSADATA wsData;
    int stat = WSAStartup(WORD MAKEWORD(2, 2), &wsData);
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
    sockaddr_in clientInfo{};
    int client_Info_Len = sizeof(clientInfo);
    int recieve = recvfrom(serverSocket, (char *)buffer, sizeof(buffer), NULL, (sockaddr *)&clientInfo, &client_Info_Len);
    if (recieve == SOCKET_ERROR)
    {
        std::cout << "Error recieve datagramm";
        WSACleanup();
        return 1;
    }

    int send_To_Client = sendto(serverSocket, (char *)buffer, recieve, 0, (sockaddr *)&clientInfo, client_Info_Len);


    // HANDLE childeRead = NULL;
    // HANDLE childWrite = NULL;
    // HANDLE parentRead = NULL;
    // HANDLE parentWrite = NULL;

    // SECURITY_ATTRIBUTES sa = {};
    // sa.bInheritHandle = TRUE;
    // sa.nLength = sizeof(sa);
    // STARTUPINFOA si = {};
    // PROCESS_INFORMATION pi = {};
    // si.cb = sizeof(si);
    // si.dwFlags = STARTF_USESTDHANDLES;

    // HANDLE serverPipe = CreateNamedPipeA(
    //     "\\\\.\\pipe\\pipe",
    //     PIPE_ACCESS_DUPLEX,
    //     PIPE_TYPE_MESSAGE,
    //     2,
    //     NULL,
    //     NULL,
    //     NMPWAIT_USE_DEFAULT_WAIT,
    //     &sa);

    // char message[] = "/K echo hello, user! > \\\\.\\pipe\\pipe";

    // BOOL serverUdp = CreateProcessA(
    //     "C:\\Windows\\System32\\cmd.exe",
    //     message,
    //     NULL,
    //     NULL,
    //     TRUE,
    //     CREATE_NEW_CONSOLE,
    //     nullptr,
    //     nullptr,
    //     &si,
    //     &pi);

    // if (serverUdp)
    // {
    //     if (ConnectNamedPipe(serverPipe, NULL))
    //         ;
    //     // CloseHandle(pi.hProcess);
    //     // CloseHandle(pi.hThread);
    // }
}