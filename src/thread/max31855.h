#ifndef MAX31855_H
#define MAX31855_H

#include <QObject>
#include <QString>
#include <QDebug>

#include <stdint.h>
#include <stdio.h>
#include <linux/spi/spidev.h>

class MAX31855 : public QObject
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

public:
    MAX31855(QObject *parent = 0);
    MAX31855(QString name, QObject *parent= 0);
    ~MAX31855();

    void init();
    double getTemperature();
	bool jig_test();

private:
    QString device_name;
    spi_tool_t *spi_tool;
    void spi_init(const char *dev, uint32_t hz);
	void spi_deinit();
    int spi_read(uint8_t* write_value, uint16_t write_size, uint8_t* read_value, uint16_t read_size);
    double readInternal(uint8_t *values);
	double readCelsius(uint8_t *values);
};

#endif
