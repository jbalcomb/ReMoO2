#include <stdio.h>
#include <time.h>
#include "..\commlib.h"
#include "..\simmodem.h"
#include "..\wsimtex.h"

void (*modemUserRecFunc)(unsigned short, unsigned short, unsigned short, unsigned char *);
PORT *open_game_port = 0;
char connected_to_id;
char modemInitialized = 0;

extern unsigned short thisHost;



int Init_Modem(struct s_modem_comm *settings, void (*receiveMessage)(unsigned short, unsigned short, unsigned short, unsigned char *))
{

    if (Modem_Open_Port(settings) == 0)

        return 0;

    if (InitModemTransportLayer(0x8000) == 0)

        return 0;

    modemUserRecFunc = receiveMessage;

    modemInitialized = 1;

    return 1;
}
void Uninit_Modem()
{
    if (modemInitialized != 0)
    {


        UninitModemTransportLayer();
        Modem_Close_Port(); }
}

void Modem_Output()
{
    int modem_char;
    int modem_output;

    modem_output = 0;
    while (open_game_port->peek_char(open_game_port) != -8)
    {
        modem_char = open_game_port->read_char(open_game_port);
        putch(modem_char);
        modem_output = 1;
    }
}

int Modem_Read_Char()
{
    char modem_char;

    if (open_game_port != 0)
    {
        if (open_game_port->peek_char(open_game_port) != -8)
        {
            return open_game_port->read_char(open_game_port);
        }
    }
}

int Modem_Answer()
{
    if (open_game_port != 0)
    {

        thisHost = 2;
        connected_to_id = 1;
        HMSendString(open_game_port, "AT S0=1");
        return 1;
    }
    return 0;
}
int Modem_Dial_Number(struct s_modem_init_string *init)
{
    char dial_string[45];
    char input_buffer[81];
    int ms_counter;


    thisHost = 1;
    connected_to_id = 2;


    if (open_game_port != 0)
    {
        HMSendString(open_game_port, init->clear);
        HMWaitForOK(10000, 0);
        HMSendString(open_game_port, init->init);
        HMWaitForOK(10000, 0);
        if (init->tone_dialing == 1)
        {
            HMSetDialingMethod(open_game_port, 0);
        }
        else
        {
            HMSetDialingMethod(open_game_port, 1);
        }

        ClearRXBuffer(open_game_port);
        if (HMDial(open_game_port, init->number) == 0)
        {
            return 1;
        }
    }
    return 0;
}

void Get_Modem_Error(char *modem_error)
{
    char temp_string[8];
    int esc;
    unsigned int start_time, time_out;

    time_out = 6000;
    start_time = clock();

    strcpy(modem_error, "");
    esc = 0;

    while (esc == 0)
    {
        HMInputLine(open_game_port, 60000, modem_error, 80);

        strupr(modem_error);

        if (strstr(modem_error, "NO ") != 0 || strstr(modem_error, "BUSY") != 0 || strstr(modem_error, "ERROR") != 0)
        {
            break;
        }

        if (Modem_Connected() == 1 || strstr(modem_error, "CONNECT") != 0)
        {
            esc = 1;
            strcpy(modem_error, "");
            break;
        }

        if (clock() - start_time >= time_out)
        {
            esc = 1;
            strcpy(modem_error, "");
            break;
        }
        strcpy(modem_error, "");

    }


}
int Modem_Connected()
{
    if (open_game_port != 0)
    {
        if (GetCd(open_game_port) != 0)
        {
            return 1;
        }
    }

    return 0;
}
int Modem_Hang_Up(struct s_modem_init_string *init)
{
    if (open_game_port != 0)
    {


        Modem_Write_Char('+');
        Modem_Write_Char('+');
        Modem_Write_Char('+');
        delay(10000);
        HMWaitForOK(10000, 0);
        HMSendString(open_game_port, init->hang_up);
        HMWaitForOK(10000, 0);
        HMSendString(open_game_port, init->clear);
        HMWaitForOK(10000, 0);
        HMSendString(open_game_port, init->init);
        HMWaitForOK(10000, 0);

        return 1;
    }
    return 0;

}
int Modem_Reset(struct s_modem_init_string *init)
{
    if (open_game_port != 0)
    {
        Modem_Write_Char('+');
        Modem_Write_Char('+');
        Modem_Write_Char('+');
        HMWaitForOK(10000, 0);
        HMSendString(open_game_port, init->clear);
        HMWaitForOK(10000, 0);
        HMSendString(open_game_port, init->init);
        HMWaitForOK(10000, 0);
        return 1;
    }
    return 0;

}

void Modem_Write_Char(char key)
{
    open_game_port->write_char(open_game_port, key);
}
int Modem_Open_Port(struct s_modem_comm *settings)
{
    SetDefaultBufferSize(0x2800, 0x2800);

    settings->parity = 'N';
    settings->word_length = 8;
    settings->stop_bits = 1;

    open_game_port = PortOpenGreenleafFast(settings->port_number, settings->baud_rate, settings->parity, settings->word_length, settings->stop_bits);
    if (open_game_port->status != 0)
    {
        open_game_port = 0;
        return 0;
    }
    return 1;
}

void Modem_Close_Port()
{
    if (open_game_port != 0)
    {
        open_game_port->port_close(open_game_port);
        open_game_port = 0;
    }
}

/* E:\WLIBS\modem\simmodem.c - the engine's modem layer over Greenleaf CommLib: open / close the serial port,
   answer / dial / hang up / reset a Hayes modem, read the result line, byte I/O. Names Simtex's (debug info);
   layout ours. Compiled DOS-hosted (tools/doscc.py) for the c:\gcl520\h include paths. */
