#ifndef SEED128_CBC_H
#define SEED128_CBC_H

#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>


typedef unsigned int        DWORD;
typedef unsigned short      WORD;
typedef unsigned char       BYTE;

typedef enum _SEED_ENC_DEC
{
    KISA_DECRYPT,
    KISA_ENCRYPT,
}KISA_ENC_DEC;

typedef struct kisa_seed_key_st
{
    DWORD key_data[32];
} KISA_SEED_KEY;

typedef struct kisa_seed_info_st
{
    KISA_ENC_DEC    encrypt;
    DWORD           ivec[4];
    KISA_SEED_KEY   seed_key;
    DWORD           cbc_buffer[4];
    int             buffer_length;
    DWORD           cbc_last_block[4];
    int             last_block_flag;
} KISA_SEED_INFO;

namespace dutil
{
    int SEED_CBC_Encrypt(BYTE *pbszPlainText, int nPlainTextLen, BYTE *pbszCipherText );
    int SEED_CBC_Decrypt(BYTE *pbszCipherText, int nCipherTextLen, BYTE *result );
}

#endif // SEED128_CBC_H
