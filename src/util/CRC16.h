#ifndef CRC16_H
#define CRC16_H

#define CRC16_INIT_VALUE    0xffff
#define CRC16_XOR_VALUE        0x0000

namespace dutil
{
    void make_crc_table();
    unsigned short getCRC16(char *buf, int len);
}

#endif // CRC16_H
