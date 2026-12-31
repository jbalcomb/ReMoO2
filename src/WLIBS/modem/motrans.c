#include <stdio.h>
#include <commlib.h>
#include "..\commlib.h"
#include <time.h>
#include "..\simmodem.h"
#include "..\wsimtex.h"

struct s_modem_packet {
    char type;
    char compressed;
    int packet_number;
    int max_packets;
    int size;
    int packet_crc;
    unsigned short user_type;
    unsigned int message_num;
};

/* globals: three symbol-handle buffers for the 4-byte ones (the original's debug / _BSS order), padded with the
   module's own declarations - layout ours */
char modemTransportInitialized = 0;
char mtp_receiving = 0;
struct s_modem_packet modem_packet;
char *modem_transmit_compress_buffer;
extern void (*modemUserRecFunc)(unsigned short, unsigned short, unsigned short, unsigned char *);
extern char connected_to_id;
extern int connection_type;
void *malloc(size_t size); void free(void *ptr);

int mtp_total_message_sent, mtp_total_packets_sent;
char *modem_receive_buffer;
int mtp_receive_packet, mtp_user_type, modem_receive_buffer_size, mtp_message_size, mtp_total_packets;
char *modem_receive_compress_buffer;
int modem_receive_buffer_full = 0;
int modem_amount_received, mtp_burst_position;
void *memcpy(void *dst, void *src, size_t size);
void Compress_Data(char *src, int size, char *dst, int *out_size);
void Uncompress_Data(char *src, int size, char *dst, int *out_size);
char InitModemTransportLayer(int size); void UninitModemTransportLayer(void);
void Send_Receive_Ack(unsigned int message_num); void Send_Receive_Nack(unsigned int message_num);
void Modem_Send_Message(int dest, unsigned short userType, void *data, unsigned short dataSize);
int Modem_Status(void); int Send_Modem_Message(unsigned short userType, void *modem_message_buffer, int size);
int Get_Received_Ack(void); void Modem_Clear(void); void Modem_Update(void);

FILE *ronnie;
unsigned int send_message_num = 0;
int Receive_Modem_Packet(void);

/* E:\WLIBS\modem\motrans.c - the modem transport layer: messages cut into 512-byte packets with a 24-byte header
   and a byte-sum check, ack / nack per packet, compression of messages of 256 bytes and more, the receive side
   reassembling into modem_receive_buffer and handing complete messages to modemUserRecFunc. Names Simtex's (debug
   info); layout ours. Compiled DOS-hosted (tools/doscc.py) for the c:\gcl520\h include paths. */



















char InitModemTransportLayer(int size)
{
    if (size == 0)
    {
        return 0;
    }
    modem_receive_buffer = malloc(size);
    modem_receive_compress_buffer = malloc(size);
    modem_transmit_compress_buffer = malloc(size);
    if (modem_receive_buffer == 0 || modem_transmit_compress_buffer == 0 || modem_receive_compress_buffer == 0)
    {
        return 0;
    }
    modem_receive_buffer_size = size;
    modemTransportInitialized = 1;
    modem_amount_received = 0;
    ClearRXBuffer(open_game_port);
    send_message_num = 0;
    return 1;
}

void UninitModemTransportLayer(void)
{
    if (modem_receive_buffer != 0)
    {
        free(modem_receive_buffer);
    }
    modem_amount_received = 0;
    modem_receive_buffer_size = 0;
    modemTransportInitialized = 0;
}

void Send_Receive_Ack(unsigned int message_num)
{
    struct s_modem_packet ack_modem_packet;

    ack_modem_packet.type = 0x65;
    ack_modem_packet.packet_number = 0;
    ack_modem_packet.max_packets = 1;
    ack_modem_packet.size = 0;
    ack_modem_packet.packet_crc = 0;
    ack_modem_packet.message_num = message_num;



    open_game_port->write_buffer(open_game_port, (char *)&ack_modem_packet, 24);
}
void Send_Receive_Nack(unsigned int message_num)
{
    struct s_modem_packet nack_modem_packet;


    nack_modem_packet.type = 0x66;
    nack_modem_packet.packet_number = 0;
    nack_modem_packet.max_packets = 1;
    nack_modem_packet.size = 0;
    nack_modem_packet.packet_crc = 0;
    nack_modem_packet.message_num = message_num;
    open_game_port->write_buffer(open_game_port, (char *)&nack_modem_packet, 24);
}

void Modem_Send_Message(int dest, unsigned short userType, void *data, unsigned short dataSize)
{
    if (modemInitialized != 0)
    {


        Send_Modem_Message(userType, data, dataSize); }
}
int Modem_Status(void)
{
    int status;

    status = 0;

    status |= 4;

    if (mtp_receiving != 0)
    {
        status |= 2;
    }
    return status;
}
int Send_Modem_Message(unsigned short userType, void *modem_message_buffer, int size)
{
    char *buffer;
    char done;
    int i;
    int space;
    struct s_modem_packet send_modem_packet;
    int output_size;



    buffer = modem_message_buffer;
    output_size = size;

    if (size == 0 || open_game_port == 0)
        return 0;

    if (size >= 256)
    {
        output_size = modem_receive_buffer_size;
        Compress_Data(buffer, size, modem_transmit_compress_buffer, &output_size);
        send_modem_packet.compressed = 1;

    } else {

        memcpy(modem_transmit_compress_buffer, buffer, size);
        send_modem_packet.compressed = 0;
    }

    buffer = modem_transmit_compress_buffer;
    size = output_size;

    mtp_total_packets = 0;
    mtp_total_message_sent = 0;
    mtp_message_size = size;
    mtp_total_packets_sent = 0;

    if (size > 512)
    {
        mtp_total_packets = size / 512;
        if (size % 512 > 0)
        {
            mtp_total_packets++;
        }

    } else {

        if (size % 512 > 0)
        {
            mtp_total_packets = 1;
        }
    }

    send_message_num++;
    done = 0;

    while (done == 0)
    {
        do
        {
            send_modem_packet.type = 0x64;
            send_modem_packet.packet_number = mtp_total_packets_sent;
            send_modem_packet.max_packets = mtp_total_packets;
            send_modem_packet.user_type = userType;
            send_modem_packet.message_num = send_message_num;
            if (send_modem_packet.max_packets - 1 == send_modem_packet.packet_number)
            {
                if (size % 512 > 0)
                {
                    send_modem_packet.size = size % 512;

                } else {

                    send_modem_packet.size = 512;
                }

            } else {

                send_modem_packet.size = 512;
            }

            send_modem_packet.packet_crc = 0;
            for (i = 0; i < send_modem_packet.size; i++)
            {
                send_modem_packet.packet_crc += buffer[send_modem_packet.packet_number * 512 + i];
            }

            open_game_port->write_buffer(open_game_port, (char *)&send_modem_packet, 24);
            open_game_port->write_buffer(open_game_port, buffer + send_modem_packet.packet_number * 512, send_modem_packet.size);
            space = open_game_port->space_used_in_TX_buffer(open_game_port);
            while (space != 0)
            {
                space = open_game_port->space_used_in_TX_buffer(open_game_port);
            }
        } while (Get_Received_Ack() == 0);


        if (send_modem_packet.max_packets - 1 == send_modem_packet.packet_number)
        {
            done = 1;
        }
        mtp_total_packets_sent++;
    }
    return 0;
}
int Get_Received_Ack(void)
{
    modem_packet.type = 0;

    Receive_Modem_Packet();
    if (modem_packet.type == 0x65 && modem_packet.message_num == send_message_num)
    {
        return 1;
    }
    return 0;
}
void Modem_Clear(void)
{
    ClearRXBuffer(open_game_port);
    open_game_port->clear_TX_buffer(open_game_port);
}
void Modem_Update(void)
{
    if (modemInitialized != 0)
    {



        if (modemTransportInitialized != 0)
        {
            if (connection_type == 1)
            {
                if (Modem_Connected() == 0) return;
            }



            if (open_game_port->space_used_in_RX_buffer(open_game_port) >= sizeof(struct s_modem_packet))
            {
                Receive_Modem_Packet();
                if (modem_receive_buffer_full == 1)
                {
                    modemUserRecFunc(connected_to_id, mtp_user_type, modem_amount_received, modem_receive_buffer);
                    modem_receive_buffer_full = 0; }
            }
        }
    }
}

int Receive_Modem_Packet(void)
{
    char done;
    int i, crc_check;
    unsigned int space; int size;
    unsigned int time_out, old_time, old_space;
    char debug_message[512];
    static unsigned int last_message_num = 0; time_out = 2000;





    done = 0;

    old_time = clock();
    old_space = 0;

    while (done == 0)
    {
        space = open_game_port->space_used_in_RX_buffer(open_game_port);

        if (space == old_space)
        {
            if (clock() - old_time >= time_out)
            {
                return 0;
            }

        } else {

            old_time = clock();
            old_space = space;
        }


        if (space >= sizeof(struct s_modem_packet))
        {
            open_game_port->read_buffer(open_game_port, (char *)&modem_packet, 24);
            switch (modem_packet.type)
            {
                case 0x64:
                    sprintf(debug_message, "Type: MODEM_PACKET\n");

                    break;
                case 0x65:
                    sprintf(debug_message, "Type: MODEM_RECEIVED_ACK\n");

                    break;
                case 0x66:
                    sprintf(debug_message, "Type: MODEM_RECEIVED_NACK\n");

                    break;

                default:
                    sprintf(debug_message, "clearing buffer");
                    ClearRXBuffer(open_game_port);
                    fclose(ronnie);
            }


            sprintf(debug_message, "Receiving %d of %d\n", modem_packet.packet_number, modem_packet.max_packets - 1);

            if (modem_packet.type != 0x64)
            {
                done = 1;
                return 1;
            }


            while (open_game_port->space_used_in_RX_buffer(open_game_port) < modem_packet.size);


            if (mtp_receiving == 0)
            {
                mtp_user_type = modem_packet.user_type;
                mtp_receiving = 1;
                modem_amount_received = 0;
                mtp_receive_packet = 0;
            }
            open_game_port->read_buffer(open_game_port, modem_receive_compress_buffer + modem_packet.packet_number * 512, modem_packet.size);
            modem_amount_received += modem_packet.size;
            done = 1;

            crc_check = 0;
            for (i = 0; i < modem_packet.size; i++)
            {
                crc_check += modem_receive_compress_buffer[modem_packet.packet_number * 512 + i];
            }
            if (crc_check != modem_packet.packet_crc)
            {

                Send_Receive_Nack(modem_packet.message_num);
                return 1;
            }


            if (modem_packet.max_packets - 1 == modem_packet.packet_number)
            {
                mtp_receiving = 0;
                if (modem_packet.compressed == 1)
                {
                    Uncompress_Data(modem_receive_compress_buffer, modem_amount_received, modem_receive_buffer, &size);
                    sprintf(debug_message, "Decompressed from %d to %d\n", modem_amount_received, size);

                    modem_amount_received = size;

                } else {

                    memcpy(modem_receive_buffer, modem_receive_compress_buffer, modem_amount_received);
                }
                if (modem_packet.message_num > last_message_num)
                {
                    modem_receive_buffer_full = 1;
                    last_message_num = modem_packet.message_num;
                }

            }
            Send_Receive_Ack(modem_packet.message_num);
            mtp_receive_packet++;

            return 1;
        }

    }
    return 0;
}
