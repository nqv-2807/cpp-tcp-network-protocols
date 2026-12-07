#include "mypop3server.h"
#include "pop3session.h"
#include <iostream>

// --- Hiện thực MyConfig ---
bool MyConfig::loadAccountsFromFile(const string& filename) {
    // 1. Tài khoản user1
    Account* u1 = new Account("user1");
    u1->setPassword("123456");
    addAccount(u1);

    // 2. Tài khoản user2 (RIÊNG BIỆT)
    Account* u2 = new Account("user2");
    u2->setPassword("123456");
    addAccount(u2);

    // 3. Admin
    Account* admin = new Account("admin");
    admin->setPassword("admin123");
    addAccount(admin);

    return true;
}

// --- Hiện thực MyPop3Server ---
MyPop3Server::MyPop3Server(unsigned short port) : TCPServer(port)
{
    this->conf = new MyConfig();
    loadAccountsFromFile("dummy_path.txt");
}

MyPop3Server::~MyPop3Server()
{
    if (conf) {
        delete conf;
        conf = nullptr;
    }
}

bool MyPop3Server::loadAccountsFromFile(const string& filename)
{
    if (conf) {
        bool res = conf->loadAccountsFromFile(filename);
        if (res) {
            cout << "Server Config: Da nap danh sach tai khoan (user1, user2, admin)." << endl;
        }
        return res;
    }
    return false;
}

void MyPop3Server::startNewSession(TcpSocket slave)
{
    cout << "Client ket noi tu: " << slave.getRemoteAddress() << endl;
    try {
        Pop3Session session(slave, conf);
        session.run();
    } catch (...) {
        cerr << "Loi Session." << endl;
    }
    cout << "Dong ket noi." << endl;
}
