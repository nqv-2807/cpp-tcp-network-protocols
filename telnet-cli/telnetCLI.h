#ifndef TELNETCLI_H
#define TELNETCLI_H

#include "cli.h"

class TelnetCLI : public CmdLineInterface
{
    public:
        TelnetCLI();
        virtual ~TelnetCLI();
        virtual void initCmd();

    protected:
    private:

        void doHelp(string cmd_argv[], int cmd_argc);
        void doOpen(string cmd_argv[], int cmd_argc);
        void doClose(string cmd_argv[], int cmd_argc);
        void doDisplay(string cmd_argv[], int cmd_argc);
        void doSet(string cmd_argv[], int cmd_argc);
        void doSend(string cmd_argv[], int cmd_argc);
        void doStatus(string cmd_argv[], int cmd_argc);
        void doUnset(string cmd_argv[], int cmd_argc);
};

#endif // TELNETCLI_H
