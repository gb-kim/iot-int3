#pragma once


///////////////////////////////////////////////////////////////////////////////////////////////////
// HOST OS FEATURE (should be disabled)
///////////////////////////////////////////////////////////////////////////////////////////////////
#define F_RUN_ON_WINDOWS                     (FEATURE_DESKTOP)


///////////////////////////////////////////////////////////////////////////////////////////////////
// FEATURE DEFINITION
///////////////////////////////////////////////////////////////////////////////////////////////////
#define F_USE_BPMA_FILTER_FOR_SIG_DATA       (1)
#define F_USE_KALMAN_FILTER_FOR_SIG_DATA     (0)

#define F_USE_CONBUF_FILTER                  (0)
#define F_USE_QSERIAL_READY_READ_SIGNAL      (1)


///////////////////////////////////////////////////////////////////////////////////////////////////
// DEBUGGING FEATURE DEFINITION
///////////////////////////////////////////////////////////////////////////////////////////////////
#define F_USE_THREAD_MONITORING              (0)  // thread loop monitoring log for debugging
#define F_USE_THREAD_TICK_CHECK              (1)  // thread tick check for debugging
#define F_USE_DEBUG_MSG_FOR_DBC              (0)
#define F_USE_RS485_MASTER_DEBUG_MSG         (0)  // rs485 master thread debug message
#define F_USE_CONSOLE_DATA_TREND_MSG         (0)  // show data trend in console terminal

#define F_USE_TEMPORARY_DEBUG_MSG            (0)


// use this only for exhibition purpose
#define F_RUN_ON_EXHIBITION_MODE             (0)

// use Againg Test Mode
#define F_RUN_ON_AGAING_TEST_MODE            (0)


///////////////////////////////////////////////////////////////////////////////////////////////////
// Program Version
///////////////////////////////////////////////////////////////////////////////////////////////////
#define PROGRAM_VERSION    SW_VER    // real sw version which should be hidden on the program UI
#define PROGRAM_NAME    "IOT"
#define PROGRAM_REVISION    "0"
#define PROGRAM_PROTOCOL_VERSION PROTOCOL_VER
