#include <iostream>
#include <string>

int Server();
int Client();

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "Usage: UdpEcho.exe [server/client]\n";
        return 1;
    }

    std::string mode = argv[1];

    if (mode == "server")
        return Server();

    if (mode == "client")
        return Client();

    std::cout << "Unknown mode\n";
    return 1;
}