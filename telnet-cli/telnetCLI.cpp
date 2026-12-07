#include "telnetCLI.h"
#include <iostream>
#include <string>

using namespace std;


TelnetCLI::TelnetCLI() : CmdLineInterface("Microsoft Telnet> ")
{
    cmdDefaulID = 0;
    initCmd();
}

TelnetCLI::~TelnetCLI()
{
    // Destructor
}


void TelnetCLI::initCmd()
{
    addCmd("help",    CLI_CAST(&TelnetCLI::doHelp));
    addCmd("?",       CLI_CAST(&TelnetCLI::doHelp));
    addCmd("open",    CLI_CAST(&TelnetCLI::doOpen));
    addCmd("close",   CLI_CAST(&TelnetCLI::doClose));
    addCmd("display", CLI_CAST(&TelnetCLI::doDisplay));
    addCmd("set",     CLI_CAST(&TelnetCLI::doSet));
    addCmd("send",    CLI_CAST(&TelnetCLI::doSend));
    addCmd("status",  CLI_CAST(&TelnetCLI::doStatus));
    addCmd("unset",   CLI_CAST(&TelnetCLI::doUnset));
}

// --- Hien thuc cac ham xu ly ---

void TelnetCLI::doHelp(string cmd_argv[], int cmd_argc)
{
    cout << "Cac lenh duoc ho tro:" << endl;
    cout << " open hostname port : Mo ket noi den Server" << endl;
    cout << " close              : Dong ket noi hien tai" << endl;
    cout << " quit               : Thoat chuong trinh" << endl;
    cout << " display            : Hien thi thong so" << endl;
    cout << " set                : Thiet lap tuy chon" << endl;
    cout << " send               : Gui chuoi ky tu" << endl;
    cout << " status             : Xem trang thai ket noi" << endl;
    cout << " unset              : Huy thiet lap tuy chon" << endl;
    cout << " help / ?           : Xem tro giup" << endl;
}

void TelnetCLI::doOpen(string cmd_argv[], int cmd_argc)
{

    if (cmd_argc == 3)
    {

        string hostname = cmd_argv[1];
        int port;

        try
        {
            port = stoi(cmd_argv[2]);
            cout << "Command: open" << endl;
            cout << "Hostname: " << hostname << endl;
            cout << "Port: " << port << endl;

        }
        catch (exception &e)
        {
            cerr << "Error: tham so port khong hop le (phai la so)" << endl;
        }
    }
    else
    {
        cout << "Error: lenh sai" << endl;
        cout << "Usage: open <hostname> <port>" << endl;
    }
}

void TelnetCLI::doClose(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc == 1)
    {
        cout << "Command: close" << endl;
        cout << "Da dong ket noi hien tai." << endl;
    }
    else
    {
        cout << "Error: lenh sai" << endl;
        cout << "Usage: close" << endl;
    }
}

void TelnetCLI::doDisplay(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc == 1)
    {
        cout << "Command: display" << endl;
        cout << "Hien thi thong tin cau hinh hien tai..." << endl;
    }
    else
    {
        cout << "Error: lenh sai" << endl;
        cout << "Usage: display" << endl;
    }
}

void TelnetCLI::doSet(string cmd_argv[], int cmd_argc)
{
    if (cmd_argc > 1)
    {
        string option = cmd_argv[1];

        if(option == "localecho") {
            cout << "Da thiet lap: localecho" << endl;
        }
        else if(option == "logfile") {
            if(cmd_argc == 3) {
                cout << "Da thiet lap logfile: " << cmd_argv[2] << endl;
            }
            else {
                cout << "Loi: thieu ten file log. Usage: set logfile <filename>" << endl;
            }
        }
        else {
            cout << "Tuy chon '" << option << "' khong duoc ho tro." << endl;
        }

    }
    else
    {
        cout << "Error: lenh sai" << endl;
        cout << "Usage: set <option> [value]" << endl;
    }
}

void TelnetCLI::doSend(string cmd_argv[], int cmd_argc)
{
    if(cmd_argc >= 2)
    {
        cout << "Dang gui chuoi: ";
        for(int i=1; i < cmd_argc; i++)
            cout << cmd_argv[i] << " ";
        cout << endl;
    }
    else
    {
        cout << "Gui cai gi? Usage: send string" << endl;
    }
}

void TelnetCLI::doStatus(string cmd_argv[], int cmd_argc)
{
    cout << "Trang thai: Not Connected" << endl;
}

void TelnetCLI::doUnset(string cmd_argv[], int cmd_argc)
{
    if(cmd_argc >= 2)
    {
        cout << "Da huy thiet lap cho: " << cmd_argv[1] << endl;
    }
    else
    {
        cout << "Sai cu phap. Usage: unset option" << endl;
    }
}
