/* commlib.h - stand-in for Greenleaf CommLib 5.20's commlib.h (c:\gcl520\h\commlib.h in motrans.c's include list;
   Simtex kept a copy as E:\WLIBS\commlib.h, which simmodem.c includes). Ours, not Greenleaf's text: only what the
   two modem modules need - the types from their debug type records (struct sizes 135 / 72 / 6: byte-packed, the
   pack left on as the modules' own structs show), the routines from the calls' code (register convention). */
#ifndef _COMMLIB_DOT_H
#define _COMMLIB_DOT_H

#include <gfcustom.h>
#include <compiler.h>

#pragma pack(1)

typedef void (*PORT_DUMPER)(char *);
typedef void (*CHAR_PRINTER)(char);

typedef struct _tag_port PORT;

struct _tag_farptr {
    unsigned int offset;
    unsigned short selector;
};

typedef union {
    char __far *p;
    struct _tag_farptr s;
} GF_FARPTR32;

typedef enum {
    OUT_OF_MEMORY = -1,
    GREENLEAF = 0,
    BIOS,
    EXTENDED_BIOS,
    FOSSIL,
    DIGIBOARD_COMXI,
    DIGIBOARD_PCXE,
    DIGIBOARD_UNIVERSAL,
    GREENLEAF_FAST,
    MODEM_ASSIST,
    PHAR_LAP_286,
    RATIONAL_SYSTEMS_DOS_16M,
    SPARKLE,
    ARNET,
    STARGATE,
    MICROSOFT_WINDOWS,
    MICROSOFT_WIN32,
    MICROSOFT_WIN32S,
    NASI,
    OTHER
} DRIVER_TYPE;

typedef enum trigger_level {
    TRIGGER_DISABLE = 0,
    TRIGGER_01 = 1,
    TRIGGER_04 = 0x41,
    TRIGGER_08 = 0x81,
    TRIGGER_14 = 0xc1
} TRIGGER_LEVEL;

struct GFINSTANCEDATAtag {
    int (*_PortIdleFunctionPtr)(PORT *);
    int (*_AbortModemFunctionPtr)(PORT *);
    void *(*_XferFileOpenFunctionPtr)(void *, char *, char *);
    int (*_AbortXferFunctionPtr)(void *);
    int _AbortedTransfer;
    void *_xfer_last_status;
    int _DefaultAbortKey;
    char *(*_UserErrorNameFunctionPtr)(int);
    TRIGGER_LEVEL Default16550TriggerLevel;
    TRIGGER_LEVEL DefaultFast16550TriggerLevel;
    long hm_delay_value;
    char __far *hm_match_string;
    void (*hm_character_printer)(char);
    int _hm_abort_key;
    int _aserror;
    unsigned int _DefaultRXBufferSize;
    unsigned int _DefaultTXBufferSize;
    int hTask;
    int nRefCount;
};

struct _tag_port {
    GF_FARPTR32 driver;
    struct _tag_port *next_port;
    int handle;
    int status;
    DRIVER_TYPE driver_type;
    int dialing_method;
    unsigned int count;
    int (*read_char)(struct _tag_port *);
    int (*peek_char)(struct _tag_port *);
    int (*write_char)(struct _tag_port *, int);
    int (*port_close)(struct _tag_port *);
    int (*port_set)(struct _tag_port *, long, char, int, int);
    int (*use_xon_xoff)(struct _tag_port *, int);
    int (*use_rts_cts)(struct _tag_port *, int);
    int (*use_dtr_dsr)(struct _tag_port *, int);
    int (*set_dtr)(struct _tag_port *, int);
    int (*set_rts)(struct _tag_port *, int);
    long (*space_free_in_TX_buffer)(struct _tag_port *);
    long (*space_used_in_TX_buffer)(struct _tag_port *);
    long (*space_free_in_RX_buffer)(struct _tag_port *);
    long (*space_used_in_RX_buffer)(struct _tag_port *);
    int (*clear_TX_buffer)(struct _tag_port *);
    int (*write_buffer)(struct _tag_port *, char *, unsigned int);
    int (*read_buffer)(struct _tag_port *, char *, unsigned int);
    int (*dump_port_status)(struct _tag_port *, PORT_DUMPER);
    int (*send_break)(struct _tag_port *, int);
    int (*get_modem_status)(struct _tag_port *);
    int (*get_line_status)(struct _tag_port *);
    int (*clear_line_status)(struct _tag_port *);
    int (*block)(struct _tag_port *, int);
    void (*clear_error)(struct _tag_port *);
    void __far *user_data;
    struct GFINSTANCEDATAtag __far *lpThis;
};

PORT *PortOpenGreenleafFast(int port, long baud_rate, char parity, int word_length, int stop_bits);
int SetDefaultBufferSize(unsigned int rx_size, unsigned int tx_size);
int ClearRXBuffer(PORT *port);
int GetCd(PORT *port);

#include <modem.h>
#endif
