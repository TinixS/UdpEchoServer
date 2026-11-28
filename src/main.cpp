#include <iostream>
#include <windows.h>
#include <winsock.h>

using namespace std;

class StartServer
{
public:
    SOCKET socket = (AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    StartServer()
    {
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
        "\\\\.\\pipe\\Client",
        PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_MESSAGE,
        2,
        NULL,
        NULL,
        NMPWAIT_USE_DEFAULT_WAIT,
        &sa);

    char message[] = "/K echo hello, user!";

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
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}