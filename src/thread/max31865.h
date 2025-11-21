#ifndef MAX31865_H
#define MAX31865_H

#include <QObject>
#include <QString>
#include <QDebug>

#include <stdint.h>
#include <stdio.h>
#include <linux/spi/spidev.h>

class MAX31865 : public QObject
{
    Q_OBJECT
private:
    typedef struct _spi_tool_t
    {
        int fd;
        uint32_t mode;
        uint8_t bits;
        uint32_t hz;
        struct spi_ioc_transfer xfer[2];
    } spi_tool_t;

    enum regAddr {
        CONFIGURATION_REG = 0x00,
        RTD_MSB_REG = 0x01,
        RTD_LSB_REG = 0x02,
        HIGH_FAULT_MSB_REG = 0x03,
        HIGH_FAULT_LSB_REG = 0x04,
        LOW_FAULT_MSB_REG = 0x05,
        LOW_FAULT_LSB_REG = 0x06,
        FAULT_STATUS_REG = 0x07,
    };

    typedef union
    {
        uint8_t config_value;
        struct
        {
            uint8_t notch_filter_sel:1;
            uint8_t fault_status_clear:1;
            uint8_t fault_cycle_control:2;
            uint8_t wire:1;
            uint8_t shot:1;
            uint8_t conv_mode:1;
            uint8_t v_bias:1;
        } config_reg;
    } MAX31865_CONFIG;

    typedef union
    {
        uint16_t rtd_value;
        struct
        {
            uint8_t rtd_lsbs;
            uint8_t rtd_msbs;
        } msbs_lsbs;

        struct
        {
            uint16_t rtd_fault:1;
            uint16_t rtd_data:15;
        } value;
    } MAX31865_RTD;

    typedef union// little edian 이어서 반대로 저장됨
    {
        uint8_t fault_status;
        struct
        {
            uint8_t reserved:2;
            uint8_t voltage_fault:1;
            uint8_t rtdin_m_open:1;
            uint8_t refin_m_open:1;
            uint8_t refin_m_big:1;
            uint8_t rtd_low_threshold:1;
            uint8_t rtd_high_threshold:1;
        } fault_definition;
    } MAX31865_FAULT_STATUS;

public:
    MAX31865(QObject *parent = 0);
    MAX31865(QString name, QObject *parent= 0);
    ~MAX31865();

    void init();
	uint8_t getConf();
    double getTemperature();
	bool jig_test();

private:
    QString device_name;

    double rtd_temperature;
    double Ref_R;

    double rtd_R0;
    double rtd_A;
    double rtd_B;

    spi_tool_t *spi_tool;

    void spi_deinit();
    void spi_init(const char *dev, uint32_t hz);
    int spi_write(uint8_t* write_value, uint16_t write_size);
    int spi_read(uint8_t* write_value, uint16_t write_size, uint8_t* read_value, uint16_t read_size);
    void write_config();
    void write_threshold();
    MAX31865_RTD read_rtd_adc();
    MAX31865_FAULT_STATUS read_fault_status();
    double CalcTemperature(MAX31865_RTD rtd);
};

#endif // MAX31865_H
