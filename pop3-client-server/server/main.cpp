#include <iostream>
#include "socket.h"
#include "cli.h"
#include "mypop3server.h"

// Class Giao diện dòng lệnh quản lý Server
class ServerAdminCLI : public CmdLineInterface
{
private:
    MyPop3Server* server;
    unsigned short port;

public:
    ServerAdminCLI(unsigned short p) : CmdLineInterface("pop3-admin> ")
    {
        port = p;
        server = new MyPop3Server(port); // Nếu crash, nó sẽ crash tại dòng này

        addCmd("start", CLI_CAST(&ServerAdminCLI::doStart));
        addCmd("stop",  CLI_CAST(&ServerAdminCLI::doStop));
        addCmd("info",  CLI_CAST(&ServerAdminCLI::doInfo));
    }

    ~ServerAdminCLI()
    {
        if (server) delete server;
    }

    void doStart(string argv[], int argc)
    {
        if (server->isRunning()) {
            cout << "Server dang chay roi." << endl;
        } else {
            if (server->start()) {
                cout << "POP3 Server da khoi dong tai port " << port << endl;
            } else {
                cout << "Khong the khoi dong server (Co the loi Port hoac DLL)." << endl;
            }
        }
    }

    void doStop(string argv[], int argc)
    {
        if (server->isRunning()) {
            server->stop();
            cout << "Server da dung." << endl;
        } else {
            cout << "Server chua chay." << endl;
        }
    }

    void doInfo(string argv[], int argc)
    {
        cout << "Trang thai: " << (server->isRunning() ? "RUNNING" : "STOPPED") << endl;
    }
};

int main()
{
    try
    {
        // 1. Khởi động Winsock
        Socket::startUp();

        // 2. Cấu hình Port (Dùng 21 theo đề bài, hoặc 3000 nếu bị lỗi Bind)
        unsigned short port = 21;

        cout << "--- POP3 SERVER (Port " << port << ") ---" << endl;
        cout << "Lenh: start, stop, info, quit" << endl;

        // 3. Khởi tạo CLI
        ServerAdminCLI admin(port);

        // 4. Chạy vòng lặp lệnh (sẽ block tại đây)
        admin.run();

        Socket::cleanUp();
    }
    catch (SocketException &e)
    {
        cerr << "LOI SOCKET (Nghiem trong): " << e.what() << endl;
        cout << "\nAn phim bat ky de thoat...";
        cin.get(); // Dừng màn hình để xem lỗi
    }
    catch (exception &e)
    {
        cerr << "LOI HE THONG: " << e.what() << endl;
        cout << "\nAn phim bat ky de thoat...";
        cin.get();
    }
    catch (...)
    {
        cerr << "LOI KHONG XAC DIN (Crash)." << endl;
        cout << "\nAn phim bat ky de thoat...";
        cin.get();
    }

    return 0;
}
