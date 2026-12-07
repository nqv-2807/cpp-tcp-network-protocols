#ifndef MYPOP3TCPCLIENT_H
#define MYPOP3TCPCLIENT_H

#include "tcpclient.h"
#include <string>
#include <vector>
#include <set> // Dùng set để lưu danh sách đã đọc (Thư viện chuẩn C++)

using namespace std;

class MyPop3TcpClient : public TcpClient
{
private:
    set<int> readList; // Danh sách ID mail đã đọc

public:
    MyPop3TcpClient();
    ~MyPop3TcpClient();

    // Các hàm giao thức
    bool connectToServer(const string& server, unsigned short port);
    bool sendUser(const string& username);
    bool sendPass(const string& password);
    bool quit();

    // Các hàm hỗ trợ đề tài
    vector<int> getListIds();
    string getSubject(int msgId);
    bool retrieveMessage(int msgId);

    // Quản lý trạng thái đọc
    bool isRead(int msgId);
    void markAsRead(int msgId);

private:
    bool isResponseOK(const string& response);
    vector<string> receiveMultiLine();
};

#endif // MYPOP3TCPCLIENT_H
