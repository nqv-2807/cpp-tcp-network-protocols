#include <iostream>
#include "mypop3cli.h"

using namespace std;

int main(int argc, char* argv[])
{
    // Khoi tao Winsock neu can (Socket::startUp da lo o lop socket.cpp)
    try {
        Socket::startUp();

        MyPop3CLI cli;
        cli.run(argv, argc);

        Socket::cleanUp();
    }
    catch (exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
