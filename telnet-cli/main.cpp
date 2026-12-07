#include <iostream>
#include "telnetCLI.h"

using namespace std;

int main(int argc, char* argv[])
{
    cout << "Welcome to Microsoft Telnet Client Simulator" << endl;
    cout << "Escape Character is 'CTRL+]'" << endl;

    TelnetCLI app;

    // Chay chuong trinh

    app.run(argv, argc);

    return 0;
}
