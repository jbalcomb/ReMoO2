#include "..\net.h"
#include <time.h>
#include "..\apitypes.h"
#include "..\core.h"
#include <stdio.h>

/* F:\WLIBS\net\netcode.c - the game's network layer over two transports: connection_type 0 = IPX (comcore.c /
   transprt.c over net.c), 1 / 2 = modem or null modem (motrans.c / simmodem.c). Games are found by the game
   name each station announces (netGameList), joined or created by name. Names Simtex's (debug info); layout
   ours. */

extern int tpSending, tpRecNum, tpRecSrc, tpLastSendSuccessful;
extern char connected_to_id;

char IPX_Installed(void);
#pragma aux IPX_Installed = \
    "push es" \
    "mov eax, 7a00h" \
    "int 2fh" \
    "pop es" \
    value [al];

const char __based(__segname("_CODE")) netLobby[10] = "MOO2\xec";

int netInitialized = 0;
int netGameOpen = 1;
char globalGameID[20] = "";
int numCurrentGames = 0;
int connection_type;

NetGameData netGameList[16];




















int Net_Init(int type, int gameID, void (*receiveMessage)(unsigned short, unsigned short, unsigned short, unsigned char *), struct s_modem_comm *modem_settings)
{
    connection_type = type;

    if (type == 0) {

        if (netInitialized)
            return 1;

        if (!IPX_Installed())
            return 0;





        strcpy(globalGameID, netLobby);

        netGameOpen = 1;
        switch (ComInit(450, netLobby, 1, receiveMessage)) {

            case 1:
                netInitialized = 1;
                return 1;


            case -201:
                return 0;


            case -202:
                return 0;


            case -203:
                return 0;


            default:
                return 0;
        }

    } else if (type == 1 || type == 2) {
        return Init_Modem(modem_settings, receiveMessage);
    }
    return 0;
}


void Net_Uninit()
{
    if (connection_type == 0) {

        if (netInitialized) {




            ComEnd();
            netInitialized = 0;
        }

    } else if (connection_type == 1 || connection_type == 2)
        Uninit_Modem();
}


void Net_Update()
{
    static int reentrant = 0;

    if (reentrant == 0) {


        reentrant = 1;

        if (connection_type == 0) {

            if (netInitialized)
                ComDoComms();

        } else if (connection_type == 1 || connection_type == 2)
            Modem_Update();

        reentrant = 0; }
}


int Net_Is_Sending()
{
    return tpSending;
}


int Net_Send_Message(int dest, unsigned short userType, void *data, unsigned short dataSize)
{
    if (connection_type == 0) {

        if (!netInitialized)
            return 0;

        while (tpSending)
            Net_Update();

        ComSendUserMessage(data, dataSize, dest, 101, 2, userType);




        return 1;


    } else if (connection_type == 1 || connection_type == 2) {

        Modem_Send_Message(dest, userType, data, dataSize);
        return 1;
    }

    return 0;
}


int Net_Status()
{
    int status = 0;

    if (connection_type == 0) {

        if (tpSending)
            status |= 1;

        if (tpRecNum != 0 && tpRecSrc != 0)
            status |= 2;

        if (tpLastSendSuccessful)
            status |= 4;

    } else if (connection_type == 1 || connection_type == 2)
        status = Modem_Status();

    return status;
}


int Net_Get_Users(char *userList)
{
    int i = 0;
    DosStationDesc *st = stations.stationTable;

    if (connection_type == 0) {

        while (st != NULL) {

            if (strcmp(st->stationdesc.gameId, globalGameID) == 0) {

                if (userList != NULL)
                    userList[i] = st->stationdesc.stationId;

                i++;
            }
            st = st->next;
        }

        return i;

    } else if (connection_type == 1 || connection_type == 2) {

        if (userList != NULL) {

            userList[0] = thisHost;
            userList[1] = connected_to_id;
        }

        return 2;
    }

    return 0;
}


void Set_Null_Modem_Slave(void)
{
    thisHost = 2;
    connected_to_id = 1;
}


void Set_Null_Modem_Host(void)
{
    thisHost = 1;
    connected_to_id = 2;
}


int Net_Is_User_Valid(int id)
{
    DosStationDesc *st = stations.stationTable;

    if (connection_type == 0) {

        while (st != NULL) {

            if (st->stationdesc.stationId == id)
                return 1;

            st = st->next;
        }

    } else if (connection_type == 1 || connection_type == 2) {

        if (id == 1 || id == 2)

            return 1;
    }


    return 0;
}


int Net_Host_ID()
{
    return thisHost;
}



int Net_Update_Game_List()
{
    int i, j;
    int onlist;
    DosStationDesc *st;
    st = stations.stationTable;

    numCurrentGames = 0;

    while (st != NULL) {

        onlist = 0;
        for (i = 0; i < numCurrentGames; i++)
            if (strcmp(netGameList[i].name, st->stationdesc.gameId) == 0) {

                onlist = 1;
                netGameList[i].open = st->stationdesc.open;
            }

        if (onlist == 0 && strcmp(netLobby, st->stationdesc.gameId) != 0 && (st->stationdesc.open & 1)) {

            strcpy(netGameList[numCurrentGames].name, st->stationdesc.gameId);
            netGameList[numCurrentGames].open = st->stationdesc.open;
            ++numCurrentGames;
        }

        st = st->next;
    }

    for (i = 0; i < numCurrentGames; i++)
        for (j = i + 1; j < numCurrentGames; j++) {
            char temp[20];
            char open;


            if (stricmp(netGameList[i].name, netGameList[j].name) > 0) {

                strcpy(temp, netGameList[i].name);
                open = netGameList[i].open;

                strcpy(netGameList[i].name, netGameList[j].name);
                netGameList[i].open = netGameList[j].open;

                strcpy(netGameList[j].name, temp);
                netGameList[j].open = open;
            }
        }

    return numCurrentGames;
}


int Net_Get_Game_Count()
{
    Net_Update_Game_List();

    return numCurrentGames;
}


char *Net_Get_Game_Name(int game)
{
    Net_Update_Game_List();

    if (game >= 0 && game < numCurrentGames)
        return netGameList[game].name;

    netGameList[numCurrentGames].name[0] = '\0';

    return netGameList[numCurrentGames].name;
}


int Net_Get_Game_Status(int game)
{
    Net_Update_Game_List();

    if (game >= 0 && game < numCurrentGames)
        return netGameList[game].open;

    return 0;
}


int Net_Join_Game(char *gameName, char *password, char *playerName)
{
    int i;
    DosStationDesc *st = stations.stationTable;

    Net_Update_Game_List();

    for (i = 0; i < numCurrentGames; i++)
        if (strcmp(gameName, netGameList[i].name) == 0) {

            if ((netGameList[i].open & 1) == 0)
                return 0;

            while (st != NULL) {

                if (st->stationdesc.stationId == thisHost)
                    strcpy(st->stationdesc.gameId, gameName);

                st = st->next;
            }
            strcpy(globalGameID, gameName);
            return 1;
        }

    return 0;
}


int Net_Create_Game(int gameId, char *gameName, int numPlayers, char *password, char *playerName)
{
    int i;
    DosStationDesc *st = stations.stationTable;

    Net_Update_Game_List();

    for (i = 0; i < numCurrentGames; i++)
        if (strcmp(gameName, netGameList[i].name) == 0)
            return 0;

    strcpy(globalGameID, gameName);

    while (st != NULL) {

        if (st->stationdesc.stationId == thisHost)
            strcpy(st->stationdesc.gameId, gameName);

        st = st->next;
    }

    return 1;
}


int Net_Get_Player_Count()
{
    int retval = 0;
    DosStationDesc *st = stations.stationTable;

    while (st != NULL) {

        if (strcmp(globalGameID, st->stationdesc.gameId) == 0)
            retval++;

        st = st->next;
    }

    return retval;
}


void Net_Enable_New_Players(void)
{
    if (globalGameID[0] == '\0')
        exit(1);

    if ((netGameOpen & 1) == 0)
        ++netGameOpen;
}


void Net_Disable_New_Players(void)
{
    if (globalGameID[0] == '\0')
        exit(1);

    if (netGameOpen & 1)
        ++netGameOpen;
}


int Net_New_Players_Enabled(void)
{
    return netGameOpen & 1;
}
