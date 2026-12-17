#ifndef _MODULE_H_
#define _MODULE_H_

// comment out for CBUS
#define VLCB
// Enable FCU compatibility
#define FCU_COMPAT

#include "statusLeds.h"

//
// VLCB Service options first
//
// The data version stored at NV#0
#define APP_NVM_VERSION 1
#define NUM_SERVICES 8

// The hardware
#define CANMIO
/*******************************************************************
 * IO pin configuration
 */
// Number of IO pins
#ifdef CANXIO
    #define NUM_IO 24
    #define NUM_IO_MAIN 16  // pins on the main board
#else
#ifdef CANCDU
    #define NUM_IO 14
    #define NUM_IO_MAIN 8  // pins on the main board
#else
    #define NUM_IO 16
    #define NUM_IO_MAIN 8  // pins on the main board
#endif
#endif

#if defined(_18FXXQ83_FAMILY_)
#define IVT_BASE      0x900
#define IVT_BASE_U    0x00
#define IVT_BASE_H    0x09
#define IVT_BASE_L    0x00
#endif

//
// NV service
//
#if defined(_18F66K80_FAMILY_)
#define NV_ADDRESS  0xFF80
#define NV_NVM_TYPE FLASH_NVM_TYPE
#endif
#if defined(_18FXXQ83_FAMILY_)
#define NV_ADDRESS  0x200
#define NV_NVM_TYPE EEPROM_NVM_TYPE
#endif
#define NV_CACHE

//
// CAN service
//
#define CANID_ADDRESS  0x3FE    // 1 byte
#define CANID_NVM_TYPE EEPROM_NVM_TYPE
#define CAN_INTERRUPT_PRIORITY 0    // all low priority
#define CAN_CLOCK_MHz   64
// Number of buffers
#if defined(_18F66K80_FAMILY_)
#define CAN_NUM_RXBUFFERS   32  
#define CAN_NUM_TXBUFFERS   8
#endif
#if defined(_18FXXQ83_FAMILY_)
#define CAN_NUM_RXBUFFERS   8
#endif
//
// BOOT service
//
#define BOOT_FLAG_ADDRESS   0x3FF
#define BOOT_FLAG_NVM_TYPE EEPROM_NVM_TYPE
#define BOOTLOADER_PRESENT

//
// EVENT TEACH SERVICE
//
//
#define EVENT_TABLE_WIDTH   10  // This the the width of the table - not the 
                                // number of EVs per event as multiple rows in
                                // the table can be used to store an event
#define EV_FILL             0
#define NO_ACTION           0

#if defined(_18FXXQ83_FAMILY_)
#define EVENT_TABLE_ADDRESS               0x1F000
#endif
#if defined(_18F66K80_FAMILY_)
#ifdef __18F25K80
#define EVENT_TABLE_ADDRESS               0x6F80      //(AT_NV - sizeof(EventTable)*PARAM_NUM_EVENTS) Size=256 * 22 = 5632(0x1600) bytes
#endif
#ifdef __18F26K80
    #ifdef CANXIO
        #define EVENT_TABLE_ADDRESS       0xE940      //(AT_NV - sizeof(EventTable)*PARAM_NUM_EVENTS) Size=256 * 22 = 4096(0x1000) bytes   FF40 - 1600 = E940 (note eventable size currently 16 but allow for max of 22)
    #else
        #define EVENT_TABLE_ADDRESS       0xEF80      //(AT_NV - sizeof(EventTable)*PARAM_NUM_EVENTS) Size=256 * 22 = 5632(0x1600) bytes
    #endif    
#endif
#endif

#define EVENT_TABLE_NVM_TYPE    FLASH_NVM_TYPE
#define EVENT_HASH_TABLE
// These are chosen so we don't use too much memory 32*20 = 640 bytes.
// Used to size the hash table used to lookup events in the events2actions table.
#define EVENT_HASH_LENGTH   32
#define EVENT_CHAIN_LENGTH  20
#define CONSUMED_EVENTS
//
// EVENT PRODUCER SERVICE
#define PRODUCED_EVENTS
#define EVENT_PRODUCED_EVENT_HASH
#define HAPPENING_SIZE      1   // Happenings are 1 byte
#define HAPPENING_BASE      1   // start at 1
#define MAX_HAPPENING       (7+NUM_IO*4)
//
// EVENT CONSUMER2Q SERVICE
#define HANDLE_DATA_EVENTS
#define ACTION_NORMAL_QUEUE_SIZE 	64	// MUST BE A POWER OF TWO
                                // The size needs to be big enough to store all the pending actions 
                                // Need to allow +1 to separate the ends of the cyclic buffer so need to 
                                // move the next power of two since cyclic wrapping is done with a bitmask.
                                // 64 is safer as we have wait actions
#define ACTION_EXPEDITED_QUEUE_SIZE 8   // MUST BE A POWER OF TWO
#define ACTION_SIZE 1       // Actions are 1 byte

//
// MNS service
//
// Processor clock speed
#define clkMHz      64
// 2 bytes for the module's node number
#define NN_ADDRESS  0x3FC 
#define NN_NVM_TYPE EEPROM_NVM_TYPE
// 1 byte for the version number
#define VERSION_ADDRESS    0x3FA
#define VERSION_NVM_TYPE   EEPROM_NVM_TYPE
// 1 byte for the mode
#define MODE_ADDRESS    0x3FB
#define MODE_NVM_TYPE   EEPROM_NVM_TYPE
// 1 byte for the mode flags
#define MODE_FLAGS_ADDRESS    0x3F9
#define MODE_FLAGS_NVM_TYPE   EEPROM_NVM_TYPE
// Parameters
#define PARAM_MANU              MANU_MERG
#ifdef CANBIP
#define PARAM_MODULE_ID         MTYP_CANBIP
#define PARAM_MAJOR_VERSION     4
#define PARAM_MINOR_VERSION     'd'
#define PARAM_BUILD_VERSION     10
// Module name - must be 7 characters
#define NAME    "BIP    "
#else
#ifdef CANXIO
#define PARAM_MODULE_ID         MTYP_CANXIO
#define PARAM_MAJOR_VERSION     4
#define PARAM_MINOR_VERSION     'd'
#define PARAM_BUILD_VERSION     10
// Module name - must be 7 characters
#define NAME    "XIO    "
#else
#ifdef CANCDU
#define PARAM_MODULE_ID         MTYP_CANCDU_U
#define PARAM_MAJOR_VERSION     4
#define PARAM_MINOR_VERSION     'd'
#define PARAM_BUILD_VERSION     10
// Module name - must be 7 characters
#define NAME    "CDU_U  "
#else
#define PARAM_MODULE_ID         MTYP_CANMIO
#define PARAM_MAJOR_VERSION     4
#define PARAM_MINOR_VERSION     'd'
#define PARAM_BUILD_VERSION     10
// Module name - must be 7 characters
#define NAME    "MIO    "
#endif
#endif
#endif

#define PARAM_NUM_NV            (15+7*NUM_IO)
#define PARAM_NUM_EVENTS        255
#define PARAM_NUM_EV_EVENT      20

// LEDs and PB                                 // GREEN is 0 YELLOW is 1
#if defined(_18F66K80_FAMILY_)
#define APP_setPortDirections(){ANCON0=ANCON1=0; TRISBbits.TRISB6=TRISBbits.TRISB7=0,TRISAbits.TRISA2=1;}
#endif
#if defined(_18FXXQ83_FAMILY_)
#define APP_setPortDirections(){ANSELA=ANSELB=0; TRISBbits.TRISB6=TRISBbits.TRISB7=0,TRISAbits.TRISA2=1;}
#endif
#define APP_writeLED1(state)   (LATBbits.LATB7=state)   // GREEN true is on
#define APP_writeLED2(state)   (LATBbits.LATB6=state)   // YELLOW true is on 
#define APP_pbPressed()        (!(PORTAbits.RA2))       // where the push button is connected. True when pressed

/******************************************************************************
* Now the VLCBlib_PIC options
*******************************************************************************/
//#define ASYNC_EEPROM            BUFFER
#define STRINGENT_TX_QUEUE_DRAIN
#define VLCB_VDD_GUARD          0x0B
#define VLCB_VDD_WRITE_GUARD


/******************************************************************************
* Now the Universal options
*******************************************************************************/
/*********************** MODULE OPTIONS **************************/
    
// Whether to support AREQ and ASRQ commands
#define AREQ_SUPPORT

// Whether to enable servos
#define SERVO

// Whether to enable BOUNCE
#define BOUNCE

// Whether to enable MULTI and ANALOGUE inputs
#define MULTI
#if defined(_18FXXQ83_FAMILY_)
#define ANALOGUE
#define LEDSW
#endif


// enable this for additional validation checks
//#define SAFETY

#endif
