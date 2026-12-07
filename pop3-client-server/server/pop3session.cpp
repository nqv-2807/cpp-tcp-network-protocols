#include "pop3session.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <string>

using namespace std;

Pop3Session::Pop3Session(const TcpSocket& s, ServerConfig* c) : Session(s, c)
{
    state = AUTHORIZATION;
    currentUser = "";
}

Pop3Session::~Pop3Session()
{
}

void Pop3Session::sendResponse(const string& msg)
{
    try {
        slave.send(msg);
    } catch (...) {
        quitSession = true;
    }
}

void Pop3Session::run()
{
    sendResponse("+OK POP3 Server Ready\r\n");

    char buffer[SERVER_CMD_BUF_LEN];
    string cmdArgv[SERVER_CMD_ARG_NUM];
    int cmdArgc;

    while (!quitSession && slave.isAlive())
    {
        int bytes = slave.recvLine(buffer, SERVER_CMD_BUF_LEN);
        if (bytes <= 0) break;

        string line(buffer);
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) {
            line.pop_back();
        }
        if (line.empty()) continue;

        cmdArgc = 0;
        stringstream ss(line);
        string word;
        while (ss >> word && cmdArgc < SERVER_CMD_ARG_NUM) {
            cmdArgv[cmdArgc++] = word;
        }

        if (cmdArgc == 0) continue;

        string cmd = cmdArgv[0];
        transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);

        if (cmd == "USER") doUser(cmdArgv, cmdArgc);
        else if (cmd == "PASS") doPass(cmdArgv, cmdArgc);
        else if (cmd == "QUIT") doQuit(cmdArgv, cmdArgc);
        else if (cmd == "LIST") doList(cmdArgv, cmdArgc);
        else if (cmd == "RETR") doRetr(cmdArgv, cmdArgc);
        else if (cmd == "DELE") doDele(cmdArgv, cmdArgc);
        else if (cmd == "NOOP") doNoop(cmdArgv, cmdArgc);
        else if (cmd == "UIDL") doUidl(cmdArgv, cmdArgc);
        else if (cmd == "TOP")  doTop(cmdArgv, cmdArgc);
        else doUnknown(cmdArgv, cmdArgc);
    }
}

void Pop3Session::doUnknown(string argv[], int argc)
{
    sendResponse("-ERR Unknown command\r\n");
}

void Pop3Session::doUser(string argv[], int argc)
{
    if (argc < 2) { sendResponse("-ERR User required\r\n"); return; }
    string user = argv[1];
    if (conf->isValidUser(user)) {
        currentUser = user;
        sendResponse("+OK User accepted\r\n");
    } else {
        sendResponse("-ERR User not found\r\n");
    }
}

void Pop3Session::doPass(string argv[], int argc)
{
    if (currentUser.empty()) { sendResponse("-ERR User first\r\n"); return; }
    string pass = (argc >= 2) ? argv[1] : "";

    if (conf->authenticate(currentUser, pass)) {
        state = TRANSACTION;
        loadMockEmails(currentUser); // Nạp mail
        sendResponse("+OK Logged in\r\n");
    } else {
        currentUser = "";
        sendResponse("-ERR Auth failed\r\n");
    }
}

void Pop3Session::doList(string argv[], int argc)
{
    if (state != TRANSACTION) { sendResponse("-ERR Login first\r\n"); return; }
    int count = 0;
    long totalSize = 0;
    for(const auto& m : userEmails) {
        if(!m.markedDeleted) { count++; totalSize += m.content.size(); }
    }
    sendResponse("+OK " + to_string(count) + " messages (" + to_string(totalSize) + " octets)\r\n");
    for (const auto& m : userEmails) {
        if (!m.markedDeleted) {
            sendResponse(m.id + " " + to_string(m.content.size()) + "\r\n");
        }
    }
    sendResponse(".\r\n");
}

void Pop3Session::doRetr(string argv[], int argc)
{
    if (state != TRANSACTION) { sendResponse("-ERR Login first\r\n"); return; }
    if (argc < 2) { sendResponse("-ERR Msg ID required\r\n"); return; }
    string msgId = argv[1];
    for (const auto& m : userEmails) {
        if (m.id == msgId && !m.markedDeleted) {
            sendResponse("+OK " + to_string(m.content.size()) + " octets\r\n");
            sendResponse("Subject: " + m.subject + "\r\n");
            sendResponse("\r\n");
            sendResponse(m.content + "\r\n");
            sendResponse(".\r\n");
            return;
        }
    }
    sendResponse("-ERR Message not found\r\n");
}

void Pop3Session::doTop(string argv[], int argc)
{
    if (state != TRANSACTION) { sendResponse("-ERR Login first\r\n"); return; }
    if (argc < 2) { sendResponse("-ERR Msg ID required\r\n"); return; }
    string msgId = argv[1];
    for (const auto& m : userEmails) {
        if (m.id == msgId && !m.markedDeleted) {
            sendResponse("+OK Top of message\r\n");
            sendResponse("Subject: " + m.subject + "\r\n");
            sendResponse("\r\n");
            sendResponse(".\r\n");
            return;
        }
    }
    sendResponse("-ERR Message not found\r\n");
}

void Pop3Session::doDele(string argv[], int argc)
{
    if (state != TRANSACTION) { sendResponse("-ERR Login first\r\n"); return; }
    if (argc < 2) { sendResponse("-ERR Msg ID required\r\n"); return; }
    string msgId = argv[1];
    for (auto& m : userEmails) {
        if (m.id == msgId && !m.markedDeleted) {
            m.markedDeleted = true;
            sendResponse("+OK Message " + msgId + " deleted\r\n");
            return;
        }
    }
    sendResponse("-ERR Message not found\r\n");
}

void Pop3Session::doUidl(string argv[], int argc)
{
     if (state != TRANSACTION) { sendResponse("-ERR Login first\r\n"); return; }
     sendResponse("+OK\r\n");
     for (const auto& m : userEmails) {
        if (!m.markedDeleted) {
            sendResponse(m.id + " " + m.id + "\r\n");
        }
    }
    sendResponse(".\r\n");
}

void Pop3Session::doNoop(string argv[], int argc)
{
    sendResponse("+OK\r\n");
}

void Pop3Session::doQuit(string argv[], int argc)
{
    state = UPDATE;
    sendResponse("+OK Bye\r\n");
    quitSession = true;
}

// --- LOGIC TẠO EMAIL ĐA DẠNG (Không dùng rand(), chỉ dùng vòng lặp) ---
void Pop3Session::loadMockEmails(const string& username)
{
    userEmails.clear();

    if (username == "user1") {
        // Mail cố định
        userEmails.push_back({"1", "Chao mung", "Welcome to POP3 Server V3.", false});
        userEmails.push_back({"2", "Bao mat", "Vui long doi mat khau ngay lap tuc.", false});

        // Mảng chủ đề mẫu
        const char* subjects[] = {
            "Hop khan", "Khuyen mai Shopee", "Bao cao tuan",
            "Tin tuc Covid", "Moi di dam cuoi", "Co hoi dau tu",
            "Canh bao dang nhap", "Hoa don tien dien"
        };
        const char* contents[] = {
            "Moi ban den phong hop 203 ngay lap tuc.",
            "Giam gia 50% cho tat ca mat hang hom nay.",
            "Gui bao cao tien do du an truoc 5h chieu.",
            "Tinh hinh dich benh dang phuc tap.",
            "Chu nhat nay moi ban den du tiec cuoi.",
            "Dau tu coin ngay hom nay de x10 tai khoan.",
            "Tai khoan cua ban vua dang nhap tu Somali.",
            "Vui long thanh toan tien dien thang 12."
        };
        int numTopics = 8;

        // Vòng lặp tạo mail (ID 3 -> 15)
        for (int i = 3; i <= 15; i++) {
            string id = to_string(i);
            int index = i % numTopics; // Dùng phép chia lấy dư để xoay vòng chủ đề
            string subject = subjects[index];
            string content = string(contents[index]) + "\r\n(Ref ID: " + id + ")";
            userEmails.push_back({id, subject, content, false});
        }

        // Mail nội dung dài
        string longContent = "Day la email co noi dung rat dai:\r\n";
        for (int k = 1; k <= 10; k++) {
            longContent += "Dong thu " + to_string(k) + ": Lorem ipsum dolor sit amet.\r\n";
        }
        longContent += "--- Het ---";
        userEmails.push_back({"16", "Thu noi dung dai", longContent, false});
    }
    else if (username == "user2") {
        userEmails.push_back({"1", "Hop du an", "9h sang nay hop du an.", false});
        userEmails.push_back({"2", "Luong thuong", "Ban nhan duoc luong thang 13.", false});
        userEmails.push_back({"3", "Nghi phep", "Don xin nghi phep da duoc duyet.", false});
        userEmails.push_back({"4", "Company Trip", "Moi dang ky di du lich he.", false});
        userEmails.push_back({"5", "IT Support", "Lich bao tri may tinh.", false});
    }
    else if (username == "admin") {
        userEmails.push_back({"100", "System Log", "Server running OK.", false});
    }
}
