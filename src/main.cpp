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
    HANDLE parentWrite = NULL;

    SECURITY_ATTRIBUTES sa = {};
    sa.bInheritHandle = TRUE;
    sa.nLength = sizeof(sa);
    STARTUPINFOA si = {};
    PROCESS_INFORMATION pi = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;

    BOOL childPipe = CreatePipe(
        &childeRead,
        &childWrite,
        &sa,
        0);
    BOOL parentPipe = CreatePipe(
        &parentRead,
        &parentWrite,
        &sa,
        0);

    si.hStdInput = childeRead;
    si.hStdOutput = childWrite;
    si.hStdError = childWrite;
    char message[] = "/K echo hello, user!";

    BOOL clientUdp = CreateProcessA(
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

    if (clientUdp)
    {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}