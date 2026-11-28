#include <iostream>
#include <windows.h>
#include <winsock2.h>

using namespace std;

class StartServer
{
public:
    StartServer()
    {
        int serverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        sockaddr_in serverAddr = {};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(1234);
        serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
        int udpBind = bind(
            serverSocket,
            (sockaddr *)&serverAddr,
            sizeof(serverAddr));
        sockaddr_in clientAddr = {};
        int clientAddrSize = sizeof(clientAddr);
    }

    ~StartServer()
    {
    }
};

int main()
{
    HANDLE childeRead = NULL;
    HANDLE childWrite = NULL;
    HANDLE parentRead = NULL;
    HANDLE parentWrite = NULL;

    SECURITY_ATTRIBUTES sa = {};
    sa.bInheritHandle = TRUE;
    sa.nLength = sizeof(sa);
    STARTUPINFOA si = {};
    PROCESS_INFORMATION pi = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;

    HANDLE serverPipe = CreateNamedPipeA(
        "\\\\.\\pipe\\pipe",
        PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_MESSAGE,
        2,
        NULL,
        NULL,
        NMPWAIT_USE_DEFAULT_WAIT,
        &sa);

    char message[] = "/K echo hello, user! > \\\\.\\pipe\\pipe";

    BOOL serverUdp = CreateProcessA(
        "C:\\Windows\\System32\\cmd.exe",
        message,
        NULL,
        NULL,
        TRUE,
        CREATE_NEW_CONSOLE,
        nullptr,
        nullptr,
        &si,
        &pi);

    if (serverUdp)
    {
        if (ConnectNamedPipe(serverPipe, NULL))
            ;
        // CloseHandle(pi.hProcess);
        // CloseHandle(pi.hThread);
    }
}