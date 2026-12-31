/* simmodem.h - the engine's modem layer interface (E:\WLIBS\simmodem.h in the modem modules' include lists: name
   and place Simtex's; the structs from their type records, the prototypes from the debug info - layout ours).
   Byte-packed: commlib.h leaves pack(1) on (s_modem_comm is 17 bytes). */
#ifndef SIMMODEM_H
#define SIMMODEM_H
extern PORT *open_game_port;     /* simmodem.c's; motrans.c uses them (this extern also sets the globals' debug order) */
extern char modemInitialized;
struct s_modem_comm {
    int port_number;
    long baud_rate;
    char parity;
    int word_length;
    int stop_bits;
};

struct s_modem_init_string {
    char clear[30];
    char init[30];
    char hang_up[30];
    char number[40];
    char tone_dialing;
};

int Init_Modem(struct s_modem_comm *settings, void (*receiveMessage)(unsigned short, unsigned short, unsigned short, unsigned char *));
void Uninit_Modem();
void Modem_Output();
int Modem_Read_Char();
int Modem_Answer();
int Modem_Dial_Number(struct s_modem_init_string *init);
void Get_Modem_Error(char *modem_error);
int Modem_Connected();
int Modem_Hang_Up(struct s_modem_init_string *init);
int Modem_Reset(struct s_modem_init_string *init);
void Modem_Write_Char(char key);
int Modem_Open_Port(struct s_modem_comm *settings);
void Modem_Close_Port();
#endif
