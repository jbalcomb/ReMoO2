/* CHAT.C - network chat messages (Master of Orion II 1.31, D:\MOX\OTHERS\CHAT.C). Reconstructed from ORION2.EXE;
   function and global names are Simtex's (debug info), record fields and parameter names are ours. */

#include <string.h>

struct s_chat_msg {                     /* ours: one chat line, 0x52 bytes */
    char player;
    char text[0x51];
};

struct s_chat_info {                    /* ours: the chat history */
    struct s_chat_msg msg[14];
    int count;                          /* +0x47c */
};

struct s_player {
    char f000[0x28];
    char type;                          /* +0x28: 100 = remote (network) player - ours */
    char f029[0x2b - 0x29];
    short net_id;                       /* +0x2b: Mox_Send_Message's destination - ours */
    char f02d[0xea9 - 0x2d];
};

extern struct s_player *player;
extern short NUM_PLAYERS;
void Mox_Send_Message(int dest, int type, char *data, unsigned short size);
void Mox_Update(void);

struct s_chat_info *chat_info;

void Receive_Chat_Msg(int from, char *text)
{
    if (chat_info->count == 14) {
        memmove(chat_info->msg, &chat_info->msg[1], 13 * sizeof(struct s_chat_msg));
        chat_info->count = 13;
    }
    chat_info->msg[chat_info->count].player = from;
    strcpy(chat_info->msg[chat_info->count].text, text);
    chat_info->count++;
}

void Send_Chat_Msg(char *text)
{
    int i;

    for (i = NUM_PLAYERS; i > 0; ) {
        i--;
        if (player[i].type == 100) {
            Mox_Send_Message(player[i].net_id, 0x27, text, strlen(text) + 1);
            Mox_Update();
        }
    }
}

void Send_GNN_Chat_Msg(char *text)
{
    int len;
    int i;

    for (i = NUM_PLAYERS; i > 0; ) {
        i--;
        if (player[i].type == 100) {
            len = strlen(text);
            if (len > 0x50) {
                len = 0x50;
                text[len] = 0;
            }
            Mox_Send_Message(player[i].net_id, 0x2d, text, len + 1);
            Mox_Update();
        }
    }
}
