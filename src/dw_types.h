#ifndef DW_TYPES_H
#define DW_TYPES_H


#include <stdint.h>
#include "dw_features.h"


#define DW_UNUSED(x) (void)x
#define DW_MODEL_PREFIX        "iot_"

namespace dwtype
{
    enum { INVALID_TEMPERATURE = 999 };
    enum { INVALID_HUMIDITY    = 999 };

    enum { SERIAL_BUFF_SIZE = 20 };
    enum { AI_CH_MAX    =  8 };
    enum { AO_CH_MAX    =  8 };
    enum { DI_CH_MAX    =  4 };
    enum { DO_CH_MAX    =  10 };
    enum { DLOOP_CH_MAX =  2 };

    enum { SLAVE_CH_MAX = 16 };
    enum { SLAVE_CH_MAX_OLD = 10 };
    enum { SLAVE_CNT_MAX = 10};
    
    enum SLAVE_TYPE {
        E_SLAVE_TYPE_CT8AI2 = 0,  // default
        E_SLAVE_TYPE_CT8AI8,
        E_SLAVE_TYPE_CT12AI4,
        E_SLAVE_TYPE_AI16
    };

    enum { STACK_MAX = 4 };

    /////////////////////////////////////////////////
    // Serial Communication Parameter
    /////////////////////////////////////////////////
    typedef enum
    {
        COM_TYPE_232,
        COM_TYPE_422,
        COM_TYPE_485,
    } COM_TYPE;

    typedef enum
    {
        BPS_9600   = 9600,
        BPS_19200  = 19200,
        BPS_38400  = 38400,
        BPS_57600  = 57600,
        BPS_115200 = 115200,
        BPS_230400 = 230400,
        BPS_460800 = 460800,
        BPS_921600 = 921600,
    } COM_BPS;

    typedef enum
    {
        PARITYBITS_NONE = 0,
        PARITYBITS_EVEN = 1,
        PARITYBITS_ODD  = 2
    } COM_PARITYBITS;

    typedef enum
    {
        DATABITS_CS_7 = 7,
        DATABITS_CS_8 = 8,
    } COM_DATABITS;

    typedef enum
    {
        STOPBITS_A = 1,
        STOPBITS_B = 2,
    } COM_STOPBITS;

    typedef enum {
        E_COMM_TYPE_ANALOG = 0,
        E_COMM_MODBUS,
        E_COMM_TYPE_RTD,    //  Resistance Temperature Detector
        E_COMM_TYPE_TC,     //  ThermoCouple
    } COMM_TYPE;

//    typedef struct{
//        int channel;
//        char itemCode;
//        double value;
//    } st_serial_data;

} // end of name space


#endif // DW_TYPES_H
