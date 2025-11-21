#ifndef PACKETTYPE_H_
#define PACKETTYPE_H_
#pragma once

namespace dwtype
{

    enum { CODE_STX = 0x02 };
    enum { CODE_ETX = 0x03 };
    enum { CODE_CR  = 0x0D };

    typedef enum tagSlaveID
    {
        SLAVE_ID_INTEGRATED_IOB,      // integrated I/O board
        SLAVE_ID_FILTER_WHEEL_MOTOR,  // filter wheel motor board which is used in DGA-X & DSM-XG
        SLAVE_ID_ACU_WHEEL_MOTOR,     // ACU wheel motor board which is used in DGA-X
        SLAVE_ID_TEC_BOARD,           // LGH80 tec board
        SLAVE_ID_MAX,
    } SlaveID;

    typedef enum tagMotorDir
    {
        MOTOR_DIR_CW = 0,  // clockwise direction
        MOTOR_DIR_CCW,     // counter clockwise direction
    } MotorDir;

    typedef enum tagCmdPacketType
    {
        IO_CMD_REQ,
        IO_CMD_RES,

        M_CMD_MOVE_REQ,
        M_CMD_MOVE_RES,
        M_CMD_MOVE_TO_SENSOR_REQ,
        M_CMD_MOVE_TO_SENSOR_RES,
        M_CMD_MOVE_TO_STEP_REQ,
        M_CMD_MOVE_TO_STEP_RES,
        M_CMD_STATUS_REQ,
        M_CMD_STATUS_RES,
        M_CMD_STOP_REQ,
        M_CMD_STOP_RES,

        TEC_CMD_REQ,
        TEC_CMD_RES

    } CmdPacketType;

    typedef enum tagCmdErrCode
    {
        ERR_NONE = 0,
        ERR_INVALID_PACKET,
        ERR_INVALID_CMD,
        ERR_INVALID_CMD_PARAM,
    } CmdErrCode;

} // end of namespace


#endif // PACKETTYPE_H_
