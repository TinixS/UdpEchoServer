#include <iostream>
#include <windows.h>
#include <winsock.h>

using namespace std;

class StartClient
{
public:
    SOCKET socket = (AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    StartClient()
    {
    }

    ~StartClient()
    {
    }
};

int main()
{
    HANDLE childeRead = NULL;
    HANDLE childWrite = NULL;
    HANDLE parentRead = NULL;
    HANDLE parendWrite = NULL;

    SECURITY_ATTRIBUTES sa = {};
    sa.bInheritHandle = TRUE;
    sa.nLength = sizeof(sa);

    BOOL childPipe = CreatePipe(
        &childeRead,
        &childWrite,
        &sa,
        0
    );

    BOOL parentPipe = CreatePipe(
        &parentRead,
        &parendWrite,
        &sa,
        0
    );

    STARTUPINFOA si = {};
    PROCESS_INFORMATION pi = {};

    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;

    char message[] = "/K";

    BOOL clientUdp = CreateProcessA(
        "C:\\Windows\\System32\\cmd.exe",
        message,
        NULL,
        NULL,
        TRUE,
        CREATE_NEW_CONSOLE,
        NULL,
        NULL,
        &si,
        &pi
    );

    if (clientUdp)
    {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}