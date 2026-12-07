#ifndef MY_POP3_SERVER_H
#define MY_POP3_SERVER_H

#include "tcpserver.h"
#include "serverconfig.h"

// Vì ServerConfig là lớp trừu tượng, ta cần một lớp con để hiện thực nó
class MyConfig : public ServerConfig {
public:
    bool loadAccountsFromFile(const string& filename) override;
};

class MyPop3Server : public TCPServer
{
public:
    MyPop3Server(unsigned short port);
    ~MyPop3Server();

    // Hàm này không có trong TCPServer nên KHÔNG ĐƯỢC dùng override
    bool loadAccountsFromFile(const string& filename);

protected:
    // Hàm này override từ TCPServer
    void startNewSession(TcpSocket slave) override;
};

#endif
