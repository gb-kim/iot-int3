#ifndef BASEUSB_H
#define BASEUSB_H

#include <stdint.h>
#include "dw_features.h"
#include "dw_types.h"
#ifdef FEATURE_USE_USB_IF
#include <libusb-1.0/libusb.h>
#endif
class BaseUsb
{
private:
    enum
    {
        E_USB_CLIME = 0,
        E_USB_RELEASE,
    };

public:
    BaseUsb();

    void                    setDevPath(uint16_t vender, uint16_t product);
#ifdef FEATURE_USE_USB_IF
    libusb_device_handle*   openUsb();
    void                    closeUsb();
#endif
private:
    uint16_t    m_dev_vender_id;
    uint16_t    m_dev_product_id;

#ifdef FEATURE_USE_USB_IF
    libusb_device *m_dev;
    libusb_device_handle *m_dev_handle;
#endif

};

#endif // BASEUSB_H
