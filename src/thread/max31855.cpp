#include "max31855.h"

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <math.h>

/**
 * @brief constructor
 * @param parent object
 */
MAX31855::MAX31855(QObject *parent) : QObject(parent)
{
	spi_tool = NULL;
	device_name = "/dev/spidev4.1";

	spi_init(device_name.toStdString().c_str(), 15000000);
}

/**
 * @brief constructor
 * @param name device name
 * @param parent parent object
 */
MAX31855::MAX31855(QString name, QObject *parent) : QObject(parent)
{
	spi_tool = NULL;
	device_name = name;

	spi_init(device_name.toStdString().c_str(), 15000000);

	if (spi_tool == NULL)
	{
		qDebug("MAX31855(%s) init fail", device_name.toStdString().c_str());
	}
}

/**
 * @brief destructor
 */
MAX31855::~MAX31855()
{
	spi_deinit();
}

void MAX31855::spi_deinit()
{
	if (spi_tool)
	{
		if (spi_tool->fd > 0)
		{
			close(spi_tool->fd);
		}

		free(spi_tool);
	}
}

/**
 * @brief init spi driver
 * @param dev driver name
 * @param hz spi speed
 */
void MAX31855::spi_init(const char *dev, uint32_t hz)
{
	spi_tool = NULL;
	spi_tool = (spi_tool_t*) malloc(sizeof(spi_tool_t));

	if (!spi_tool) return;

	spi_tool->hz = hz;
	spi_tool->mode = 0;
	spi_tool->bits = 32;

	qDebug() << "Device Open : " << dev;
	qDebug() << "Device Speed : " << spi_tool->hz << "hz";
	qDebug() << "Device Mode : " << spi_tool->mode;
	qDebug() << "Device bpw : " << spi_tool->bits;

	if ((spi_tool->fd = open(dev, O_RDWR)) < 0)
	{
		spi_deinit();
		return;
	}

	if (ioctl(spi_tool->fd, SPI_IOC_WR_MODE32, &spi_tool->mode) < 0)
	{
		spi_deinit();
		return;
	}

	if (ioctl(spi_tool->fd, SPI_IOC_RD_MODE32, &spi_tool->mode) < 0)
	{
		spi_deinit();
		return;
	}

	if (ioctl(spi_tool->fd, SPI_IOC_WR_BITS_PER_WORD, &spi_tool->bits) < 0)
	{
		spi_deinit();
		return;
	}

	if (ioctl(spi_tool->fd, SPI_IOC_RD_BITS_PER_WORD, &spi_tool->bits) < 0)
	{
		spi_deinit();
		return;
	}

	if (ioctl(spi_tool->fd, SPI_IOC_WR_MAX_SPEED_HZ, &spi_tool->hz)<0)
	{
		spi_deinit();
		return;
	}

	if (ioctl(spi_tool->fd, SPI_IOC_RD_MAX_SPEED_HZ, &spi_tool->hz)<0)
	{
		spi_deinit();
		return;
	}
}

/**
 * @brief SPI read
 * @param write_value write message
 * @param write_size write message length
 * @param read_value read message
 * @param read_size read message length
 * @retval read count
 */
int MAX31855::spi_read(uint8_t* write_value, uint16_t write_size, uint8_t* read_value, uint16_t read_size)
{
	int status = 0;
	if (!spi_tool || !write_value || !read_value || spi_tool->fd <= 0)
	{
		return -1;
	}

	struct spi_ioc_transfer tr = {};
	tr.tx_buf = (unsigned long)write_value;
	tr.rx_buf = (unsigned long)read_value;
	tr.len = write_size + read_size;
	tr.delay_usecs = 0;
	tr.speed_hz = spi_tool->hz;
	tr.bits_per_word = spi_tool->bits;

	status = ioctl(spi_tool->fd, SPI_IOC_MESSAGE(1), &tr);

	if (status < 0)
	{
		return 0;
	}

	return read_size;
}

double MAX31855::getTemperature()
{
    double  tcValue = 100000;
    uint8_t temper[4] = {0, };
    int status = 0;
    status = spi_read(temper, 0, temper, 4);

//	if (isInternal) {
//		return readInternal(temper);
//	}

    if(status > 0)
    {
        tcValue = readCelsius(temper);
    }

    return tcValue;
}

double MAX31855::readInternal(uint8_t *values)
{
	uint32_t v;
	memcpy(&v, values, sizeof(uint32_t));
	v >>= 4;
	float internal = v & 0x7FF;

	if (v & 0x800) {
		int16_t tmp = 0xF800 | (v & 0x7FF);
		internal = tmp;
	}

	internal *= 0.0625;

//	qDebug() << "new temper " << internal;

	return internal;
}

double MAX31855::readCelsius(uint8_t *values)
{
	uint32_t v;
	memcpy(&v, values, sizeof(uint32_t));
	if (v & 0x7) {
		return 0;
	}

	if (v & 0x80000000) {
		v = 0xFFFFC000 | (( v >> 18 ) & 0x00003FFFF);
	} else { 
		v >>= 18;
	}
	double centigrade = v;
	centigrade *= 0.25;

//	qDebug() << "new Temper: " << centigrade;
	/* readFahrenheit */
//	qDebug() << "new Temper: " << centigrade*9.0/5.0+32;

	return centigrade;
}

bool MAX31855::jig_test()
{
	uint8_t config[4];
	uint32_t v;
	spi_read(config, 0, config, 4);

	memcpy(&v, config, sizeof(uint32_t));

	qDebug("%08X", v);
	if (v & 0x20000) {
		qDebug() << "Reserve bit Error";
		return false;
	}

	if (v & 0x8) {
		qDebug() << "Reserve bit Error";
		return false;
	}

	if (v & 0x10000) {
		qDebug() << "Fault bit Set";
		if (v & 0x4) {
			qDebug() << "Fault SCV bit Set";
			return false;
		}

		if (v & 0x2) {
			qDebug() << "Fault SCG bit Set";
			return false;
		}

		if (v & 0x1) {
			qDebug() << "Fault OC bit Set";
			return true;
		}
	}


	return true;
}
