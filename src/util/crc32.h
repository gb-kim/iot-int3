#ifndef CRC32_H
#define CRC32_H

namespace dutil
{
    unsigned int crc32(unsigned int crc, const void *buf, int size);
}

#endif // CRC32_H
