#include "DxgUsbDongle.h"
#include "util/FileUtil.h"
#include "util/LogUtil.h"
#include "util/TimeUtil.h"
#include "util/StrUtil.h"
#include "util/aes.h"

#include <string.h>
#include <unistd.h>

#if defined(FEATURE_BOARD_ONLY)
#include "libusb-1.0/libusb.h"
#endif


#define F_USE_USB_DONGLE_DEBUG_MSG    (0)  // local feature

#if (F_USE_USB_DONGLE_DEBUG_MSG)
    #define DBG_PRINTF(fmt, ...)    printf(fmt, ##__VA_ARGS__)
#else
    #define DBG_PRINTF(fmt, ...)
#endif

#define MEM_FREE(p)          { if (p) free(p) ; p = nullptr; }
#define SAFE_FREE(p)         { if (p) delete p; p = nullptr; }


#define  AES_ENC_KEY    { 0x44, 0x58, 0x47, 0x2E, 0x58, 0x47, 0x41, 0x54,   \
                          0x45, 0x2E, 0x31, 0x35, 0x30, 0x34, 0x30, 0x39 }
#define  AES_ENC_IV     { 0x01, 0x02, 0x03, 0x44, 0xAA, 0xBB, 0xEE, 0xDD,  \
                          0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF }


DxgUsbDongle* DxgUsbDongle::m_pInstance = nullptr;

DxgUsbDongle::DxgUsbDongle()
{
    m_strKeyCode = "";
    m_nVenderID = 0;
    m_nProductID = 0;
    m_strSerialNumber = "";
}

DxgUsbDongle::~DxgUsbDongle()
{
    if (m_pInstance != nullptr)
    {
        delete m_pInstance;
        m_pInstance = nullptr;
    }
}

DxgUsbDongle* DxgUsbDongle::getInstance()
{
    if (m_pInstance == nullptr)
    {
        m_pInstance = new DxgUsbDongle();
    }
    return m_pInstance;
}

#include <QDebug>
int32_t DxgUsbDongle::checkUsbDongle()
{
    char      usbRootDir[256] = {0};
    int32_t   nRet = -2;

    if (dutil::check_dongwoo_usb(usbRootDir, true))
    {
        nRet = is_valid_key_file();
        m_strKeyCode = "";
        m_nVenderID = 0;
        m_nProductID = 0;
        m_strSerialNumber = "";
    }

    return nRet;
}

int32_t DxgUsbDongle::is_valid_key_file()
{
    char     szUsbRootDir[256] = {0};
    char     szFilePath[256] = {0};
    char     *pData = nullptr;
    int32_t  nSize = 0;
    char     *ptr = nullptr;
    uint16_t ndVender = 0;
    uint16_t ndProduct = 0;
    char     szSerialNumber[256] = {0};
    int32_t  nRet = 0;

    // 1> read & parse key file
    if (dutil::check_dongwoo_usb(szUsbRootDir, true) == false)
        return -1;

    sprintf(szFilePath, "%s/DXG-XGATE.MONITOR.KEY", szUsbRootDir);

    nRet = read_key_file(szFilePath, &pData, &nSize);

    if (nRet != 0)
    {
        DBG_PRINTF("error: read_key_file function (nRet: %d)\r\n", nRet);
        return -2;
    }

    ptr = strtok(pData, ",");
    if (ptr == nullptr) return -2;
    m_strKeyCode = ptr;

    ptr = strtok(nullptr, ",");
    if (ptr == nullptr) return -2;
    m_nVenderID = static_cast<uint32_t>(atoi(ptr));

    ptr = strtok(nullptr, ",");
    if (ptr == nullptr) return -2;
    m_nProductID = static_cast<uint32_t>(atoi(ptr));

    ptr = strtok(nullptr, ",");
    if (ptr == nullptr) return -2;
    m_strSerialNumber = ptr;

    if (pData)
        free(pData);

    if (get_usb_info(&ndVender, &ndProduct, szSerialNumber) != 0)
        return -2;

    // Considering the time difference between equipment, add 10 hour.

    if (m_strKeyCode != "150409") return -2;
    if (m_nVenderID  != ndVender) return -2;
    if (m_nProductID != ndProduct) return -2;
    if (m_strSerialNumber.length() != strlen(szSerialNumber)) return -2;
    if (strncmp(m_strSerialNumber.c_str(), szSerialNumber, m_strSerialNumber.length()) != 0) return -2;

    return 0;
}

int32_t DxgUsbDongle::get_usb_info(uint16_t *venderID, uint16_t *productID, char* szSerialNumber)
{
#if defined(FEATURE_BOARD_ONLY)
    libusb_context *ctx = nullptr; // libusb session context
    libusb_device **devs;
    int r; // for results
    ssize_t cnt; // number of usb devices found

    r = libusb_init(&ctx); // open session
    if (r < 0) {
        printf("Error: initialization failed: %d\r\n", r);
        return -1;
    }
    // set the verbosity level of debug messages
    libusb_set_debug(ctx, 3);
    // get a list of all found USB devices
    cnt = libusb_get_device_list(ctx, &devs);
    if (cnt < 0) {
        printf("Error: USB device list not received.\r\n");
        return -2;
    }
    libusb_device_descriptor desc{};
    for (int i = 0; i < cnt; i++) {
        libusb_device_handle *handle;
        auto *data = new uint8_t[33]();
        r = libusb_get_device_descriptor(devs[i], &desc);

        if (r < 0) {
            printf("Error: Device handle not received, code: %d\r\n", r);
            continue;
        }

        if (desc.idVendor == 0x2457 && desc.idProduct == 0x1016) continue; // HR2000+
        if (desc.idVendor == 0x0547 && desc.idProduct == 0x2006) continue; // MOMO

        if (desc.bDeviceClass == LIBUSB_CLASS_PER_INTERFACE) // USB Memory Device Class
        {
            DBG_PRINTF("0x%04X, 0x%04X, ", desc.idVendor, desc.idProduct);

            *venderID = desc.idVendor;
            *productID = desc.idProduct;

            try {
                libusb_open(devs[i], &handle);
                if (handle != nullptr) {
                    if (libusb_get_string_descriptor_ascii(handle, desc.iSerialNumber, data, 31) >= 0) {
                        data[32] = '\0';
                        sprintf(szSerialNumber, "%s", data);
                        DBG_PRINTF("%s\r\n", szSerialNumber);
                    }
                }
                libusb_close(handle);
            } catch (libusb_error &e) {
                printf("error\r\n");
            }
        }
    }
    // release the memory allocated by the get device list function
    libusb_free_device_list(devs, 1);
    libusb_exit(ctx); // close session,

    return 0;
#else
    DW_UNUSED(venderID);
    DW_UNUSED(productID);
    DW_UNUSED(szSerialNumber);
    return -1;
#endif
}

int32_t DxgUsbDongle::read_key_file(std::string path, char** ppData, int32_t *nSize)
{
    struct AES_ctx  ctx;
    uint8_t         aeskey[] = AES_ENC_KEY;
    uint8_t         aesiv[]  = AES_ENC_IV;

    if (dutil::IsFileExist(path) == false) return -1;

    // allocate zero-terminated string buffer
    uint8_t*  pBuf = nullptr;
    int32_t   nBuf = dutil::GetFileSize(path);

    if (nBuf <= 0) return -2;

    pBuf = static_cast<uint8_t*>(calloc(static_cast<size_t>(nBuf + 1), sizeof(char)));
    if (pBuf == nullptr) return -3;

    if (dutil::ReadFile(path, reinterpret_cast<char*>(pBuf), nBuf) != 0)
    {
        MEM_FREE(pBuf)
        return -4;
    }

    *nSize = nBuf;

    if ((nBuf % AES_BLOCKLEN) != 0 )
        return -5;

    AES_init_ctx_iv(&ctx, aeskey, aesiv);
    AES_CBC_decrypt_buffer(&ctx, pBuf, static_cast<uint32_t>(nBuf));
    *nSize = static_cast<int>(strlen(reinterpret_cast<char*>(pBuf)));

    *ppData = reinterpret_cast<char*>(pBuf);

    return 0;
}
