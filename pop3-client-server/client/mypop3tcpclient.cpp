#include "mypop3tcpclient.h"
#include <iostream>
#include <cstring>
#include <sstream> // Thư viện chuẩn có sẵn trong project (dùng trong cli.cpp)

using namespace std;

MyPop3TcpClient::MyPop3TcpClient() {}

MyPop3TcpClient::~MyPop3TcpClient() {}

bool MyPop3TcpClient::isResponseOK(const string& response)
{
    return (response.substr(0, 3) == "+OK");
}

vector<string> MyPop3TcpClient::receiveMultiLine()
{
    vector<string> lines;
    char buffer[2048];
    while (true)
    {
        int bytes = recvGetLine(buffer, sizeof(buffer));
        if (bytes <= 0) break;

        // Dòng kết thúc chỉ có dấu "."
        if (strcmp(buffer, ".") == 0) break;

        lines.push_back(string(buffer));
    }
    return lines;
}

bool MyPop3TcpClient::connectToServer(const string& server, unsigned short port)
{
    if (this->open(server, port))
    {
        char buffer[512];
        if (recvGetLine(buffer, sizeof(buffer)) > 0) return isResponseOK(buffer);
    }
    return false;
}

bool MyPop3TcpClient::sendUser(const string& username)
{
    string cmd = "USER " + username + "\r\n";
    if (sendStringRequest(cmd) <= 0) return false;
    char buffer[512];
    recvGetLine(buffer, sizeof(buffer));
    return isResponseOK(buffer);
}

bool MyPop3TcpClient::sendPass(const string& password)
{
    string cmd = "PASS " + password + "\r\n";
    if (sendStringRequest(cmd) <= 0) return false;
    char buffer[512];
    recvGetLine(buffer, sizeof(buffer));
    return isResponseOK(buffer);
}

vector<int> MyPop3TcpClient::getListIds()
{
    vector<int> ids;
    string cmd = "LIST\r\n";
    if (sendStringRequest(cmd) <= 0) return ids;

    char buffer[512];
    recvGetLine(buffer, sizeof(buffer));
    if (!isResponseOK(buffer)) return ids;

    vector<string> lines = receiveMultiLine();
    for (const string& line : lines) {
        stringstream ss(line);
        int id;
        ss >> id;
        if (id > 0) ids.push_back(id);
    }
    return ids;
}

string MyPop3TcpClient::getSubject(int msgId)
{
    string cmd = "TOP " + to_string(msgId) + " 0\r\n";
    sendStringRequest(cmd);

    char buffer[512];
    recvGetLine(buffer, sizeof(buffer));

    if (!isResponseOK(buffer)) return "(No Subject or Error)";

    vector<string> headers = receiveMultiLine();
    string subject = "(No Subject)";

    for (const string& line : headers) {
        if (line.size() > 8 && line.substr(0, 8) == "Subject:") {
            subject = line.substr(8);
            if(!subject.empty() && subject[0] == ' ') subject.erase(0, 1);
            break;
        }
    }
    return subject;
}

bool MyPop3TcpClient::retrieveMessage(int msgId)
{
    string cmd = "RETR " + to_string(msgId) + "\r\n";
    if (sendStringRequest(cmd) <= 0) return false;

    char buffer[1024];
    recvGetLine(buffer, sizeof(buffer));
    if (!isResponseOK(buffer)) return false;

    cout << "---------------------------------------" << endl;
    cout << "Noi dung thu so " << msgId << ":" << endl;
    vector<string> lines = receiveMultiLine();
    for(const string& s : lines) {
        cout << s << endl;
    }
    cout << "---------------------------------------" << endl;
    return true;
}

bool MyPop3TcpClient::quit()
{
    string cmd = "QUIT\r\n";
    sendStringRequest(cmd);
    char buffer[512];
    recvGetLine(buffer, sizeof(buffer));
    this->close();
    return true;
}

bool MyPop3TcpClient::isRead(int msgId)
{
    return (readList.find(msgId) != readList.end());
}

void MyPop3TcpClient::markAsRead(int msgId)
{
    readList.insert(msgId);
}
