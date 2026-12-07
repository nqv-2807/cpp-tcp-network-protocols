#ifndef MYPOP3CLI_H
#define MYPOP3CLI_H

#include "cli.h"
#include "mypop3tcpclient.h"

class MyPop3CLI : public CmdLineInterface
{
private:
    MyPop3TcpClient client;

public:
    MyPop3CLI();
    ~MyPop3CLI();

protected:
    void initCmd();

private:
    // Các lệnh theo yêu cầu đề tài
    void doLogin(string cmd_argv[], int cmd_argc);
    void doGet(string cmd_argv[], int cmd_argc);
    void doRead(string cmd_argv[], int cmd_argc);
    void doQuit(string cmd_argv[], int cmd_argc);
    void doHelp(string cmd_argv[], int cmd_argc);
};

#endif // MYPOP3CLI_H
