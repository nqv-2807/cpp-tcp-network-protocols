#include "mypop3cli.h"
#include <iostream>
#include <cstdlib>

using namespace std;

MyPop3CLI::MyPop3CLI() : CmdLineInterface("POP3Client>")
{
    initCmd();
    cout << "CHAO MUNG DEN VOI CLIENT POP3 (De tai 9)" << endl;
    cout << "Cac lenh: login, get, read, quit" << endl;
    cout << "Go 'help' de xem huong dan chi tiet." << endl;
}

MyPop3CLI::~MyPop3CLI()
{
    if(client.isConnected()) client.close();
}

void MyPop3CLI::initCmd()
{
    addCmd("login", CLI_CAST(&MyPop3CLI::doLogin));
    addCmd("get",   CLI_CAST(&MyPop3CLI::doGet));
    addCmd("read",  CLI_CAST(&MyPop3CLI::doRead));
    addCmd("quit",  CLI_CAST(&MyPop3CLI::doQuit));
    addCmd("help",  CLI_CAST(&MyPop3CLI::doHelp));
    addCmd("exit",  CLI_CAST(&MyPop3CLI::doQuit));
}

// Lệnh: login <IP> <user> <pass>
void MyPop3CLI::doLogin(string cmd_argv[], int cmd_argc)
{
    // --- FIX: Tự động ngắt kết nối cũ nếu có ---
    if (client.isConnected()) {
        cout << "Dang ngat ket noi phien cu..." << endl;
        client.quit();
    }
    // ------------------------------------------

    if (cmd_argc < 4) {
        cout << "Loi cu phap! Dung: login <server_ip> <username> <password>" << endl;
        return;
    }

    string ip = cmd_argv[1];
    string user = cmd_argv[2];
    string pass = cmd_argv[3];
    unsigned short port = 21;

    cout << "Dang ket noi den " << ip << ":" << port << "..." << endl;

    if (client.connectToServer(ip, port))
    {
        cout << "Da ket noi. Dang gui User..." << endl;
        if (client.sendUser(user))
        {
             if (client.sendPass(pass))
             {
                 cout << "Dang nhap thanh cong!" << endl;
                 return;
             }
             else
             {
                 cout << "Sai mat khau!" << endl;
             }
        }
        else
        {
            cout << "Sai ten tai khoan!" << endl;
        }
        client.quit();
    }
    else
    {
        cout << "Khong the ket noi den Server!" << endl;
    }
}

// Lệnh: get (Lấy danh sách mail CHƯA ĐỌC)
void MyPop3CLI::doGet(string cmd_argv[], int cmd_argc)
{
    if (!client.isConnected()) {
        cout << "Ban chua dang nhap. Hay dung lenh login truoc." << endl;
        return;
    }

    cout << "Dang tai danh sach thu..." << endl;
    vector<int> ids = client.getListIds();
    int unreadCount = 0;

    cout << "\n--- DANH SACH THU CHUA DOC ---" << endl;
    cout << "ID\tTieu de (Subject)" << endl;

    for (int id : ids) {
        if (!client.isRead(id)) {
            string subject = client.getSubject(id);
            cout << id << "\t" << subject << endl;
            unreadCount++;
        }
    }

    if (unreadCount == 0) {
        cout << "(Khong co thu moi)" << endl;
    }
    cout << "------------------------------" << endl;
}

// Lệnh: read <id>
void MyPop3CLI::doRead(string cmd_argv[], int cmd_argc)
{
    if (!client.isConnected()) {
        cout << "Ban chua dang nhap." << endl;
        return;
    }
    if (cmd_argc < 2) {
        cout << "Loi cu phap! Dung: read <id>" << endl;
        return;
    }

    int msgId = atoi(cmd_argv[1].c_str());

    if (client.retrieveMessage(msgId)) {
        client.markAsRead(msgId);
        cout << ">> Da danh dau thu " << msgId << " la DA DOC." << endl;
    } else {
        cout << "Khong tim thay thu co ID " << msgId << endl;
    }
}

void MyPop3CLI::doQuit(string cmd_argv[], int cmd_argc)
{
    if (client.isConnected()) {
        client.quit();
    }
    cout << "Ket thuc phien lam viec. Tam biet!" << endl;
    exit(0);
}

void MyPop3CLI::doHelp(string cmd_argv[], int cmd_argc)
{
    cout << "CAC LENH HO TRO:" << endl;
    cout << "  login <ip> <user> <pass> : Ket noi va dang nhap (Port 21)" << endl;
    cout << "  get                      : Hien danh sach thu CHUA DOC" << endl;
    cout << "  read <id>                : Doc noi dung thu va danh dau la DA DOC" << endl;
    cout << "  quit                     : Thoat chuong trinh" << endl;
}
