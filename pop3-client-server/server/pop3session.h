#ifndef POP3_SESSION_H
#define POP3_SESSION_H

#include "session.h"
#include "serverconfig.h"
#include <vector>
#include <string>

// Cấu trúc Email giả lập
struct Email {
    string id;
    string subject;
    string content;
    bool markedDeleted;
};

class Pop3Session : public Session
{
private:
    // Trạng thái POP3
    enum State {
        AUTHORIZATION,
        TRANSACTION,
        UPDATE
    };

    State state;
    string currentUser;
    vector<Email> userEmails; // Danh sách mail của user hiện tại

public:
    Pop3Session(const TcpSocket& slave, ServerConfig* conf);
    virtual ~Pop3Session();

    // Hàm chính chạy vòng lặp xử lý lệnh
    void run();

    // Xử lý lệnh không xác định (kế thừa từ Session)
    void doUnknown(string cmd_argv[], int cmd_argc);

private:
    // Các hàm xử lý lệnh cụ thể
    void doUser(string argv[], int argc);
    void doPass(string argv[], int argc);
    void doList(string argv[], int argc);
    void doRetr(string argv[], int argc);
    void doDele(string argv[], int argc);
    void doNoop(string argv[], int argc);
    void doQuit(string argv[], int argc);
    void doUidl(string argv[], int argc);
    void doTop(string argv[], int argc); // Hỗ trợ lệnh TOP cho Client của bạn

    // Hàm hỗ trợ
    void sendResponse(const string& msg);
    void loadMockEmails(const string& username);
};

#endif
