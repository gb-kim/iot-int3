#pragma once

#include "util/TimeUtil.h"

#include <stdint.h>
#include <time.h>
#include <string>


class DxgUsbDongle
{
private:
    DxgUsbDongle();
    ~DxgUsbDongle();

public:
    static DxgUsbDongle* getInstance();

public:
    int32_t checkUsbDongle();

private:
    int32_t is_valid_key_file();
    int32_t get_usb_info(uint16_t *venderID, uint16_t *productID, char* szSerialNumber);
    int32_t read_key_file(std::string path, char** ppData, int32_t *nSize);

private:
    static DxgUsbDongle      *m_pInstance;

private:
    std::string               m_strKeyCode;
    uint32_t                  m_nVenderID;
    uint32_t                  m_nProductID;
    std::string               m_strSerialNumber;
};
