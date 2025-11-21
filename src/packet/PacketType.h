#ifndef PACKETTYPE_H_
#define PACKETTYPE_H_

namespace dwtype
{
    enum {
        E_CODE_STX = 0x02,
        E_CODE_ETX = 0x03,
        E_CODE_EOT = 0x04,
        E_CODE_ACK = 0x06,
        E_CODE_CR  = 0x0D,
        E_CODE_NAK = 0x15
    };

    enum{
        E_STATUS_NORMAL         = 0,
        E_STATUS_ABNORMAL       = 1,
        E_STATUS_COMM_ERR       = 2,
        E_STATUS_POWER_FAIL     = 4,
        E_STATUS_MAINTENANCE    = 8
    };

    enum{
        E_OPER_STATUS_NO        = 0,
        E_OPER_STATUS_YES       = 1
    };

    enum{
        E_PREV_STATUS_ABNORMAL  = 0,
        E_PREV_STATUS_NORMAL    = 1,
        E_PREV_STATUS_NONE      = 3,
        E_PREV_STATUS_ABNORMAL_PREVENTION = 8,
        E_PREV_STATUS_ABNORMAL_DISCHARGE = 9,
    };


    enum{
        E_ITEM_AMPERE           = 'A',
        E_ITEM_DIFFERENTIAL     = 'D',
        E_ITEM_TEMPERATURE      = 'T',
        E_ITEM_PH               = 'H',
    };

    enum{
        E_DATA_PFST = 0,
        E_DATA_PSEP,
        E_DATA_TTIM,
        E_DATA_PTIM,

        E_DATA_PUPG,
        E_DATA_TUPG,
        E_DATA_PVER,
        E_DATA_TVER,
        E_DATA_PSET,
        E_DATA_PFCC,
        E_DATA_PAST,
        E_DATA_PFCR,
        E_DATA_TFCR,
        E_DATA_PFRS,
        E_DATA_PRSI,

        // V 3.0
        E_DATA_TDAH,
        E_DATA_TNOH,
        E_DATA_TOFH,
        E_DATA_TDDH,
        E_DATA_TFDH,
        E_DATA_TCN2,

        E_DATA_PDUH,
        E_DATA_PDAT,
        E_DATA_PODT,
        E_DATA_PCN2,
        E_DATA_PRBT,

        E_DATA_TDAH_FOR_DISP,

    };

    enum{
        E_TAIL_LEN = 2,
        E_TOTAL_LEN = 4
    };
} // end of namespace


#endif // PACKETTYPE_H_
