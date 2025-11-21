#include "max31865.h"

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
MAX31865::MAX31865(QObject *parent) : QObject(parent)
{
	Ref_R = 4020.0;
	rtd_R0 = 1000.0;
	rtd_A = 0.0039083;
	rtd_B = -0.0000005775;

	spi_tool = NULL;
	device_name = "/dev/spidev4.0";

	spi_init(device_name.toStdString().c_str(), 15000000);

}

/**
 * @brief constructor
 * @param name device name
 * @param parent parent object
 */
MAX31865::MAX31865(QString name, QObject *parent) : QObject(parent)
{
    Ref_R = 4020.0;
	rtd_R0 = 1000.0;
	rtd_A = 0.0039083;
	rtd_B = -0.0000005775;

	spi_tool = NULL;
	device_name = name;

	spi_init(device_name.toStdString().c_str(), 15000000);

	if (spi_tool == NULL)
	{
		qDebug("MAX31865(%s) init fail", device_name.toStdString().c_str());
	}
	else
	{
		init();
	}
}

/**
 * @brief destructor
 */
MAX31865::~MAX31865()
{
	spi_deinit();
}

/**
 * @brief set default setting
 */
void MAX31865::init()
{
	write_threshold();//threshold 0xFFFF, 0x0000 set
	write_config();//config 설정
}

/**
 * @brief deinit spi driver
 */
void MAX31865::spi_deinit()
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

uint8_t MAX31865::getConf()
{
	uint8_t rtd_msbs[1] = {CONFIGURATION_REG};
	uint8_t read_value = 0;

	spi_read(rtd_msbs, 1, &read_value, 1);

	qDebug(" Config Value : %02X", read_value);
	return read_value;
}

/**
 * @brief init spi driver
 * @param dev driver name
 * @param hz spi speed
 */
void MAX31865::spi_init(const char *dev, uint32_t hz)
{
	spi_tool = NULL;
	spi_tool = (spi_tool_t*) malloc(sizeof(spi_tool_t));

	if (!spi_tool) return;

	spi_tool->hz = hz;
	spi_tool->mode = SPI_MODE_3;
	spi_tool->bits = 16;

//	qDebug() << "Device Open : " << dev;
//	qDebug() << "Device Speed : " << spi_tool->hz << "hz";
//	qDebug() << "Device Mode : " << spi_tool->mode;
//	qDebug() << "Device bpw : " << spi_tool->bits;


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
}

/**
 * @brief SPI write
 * @param write_value Write message
 * @param write_size Writhe message length
 * @retval write count
 */
int MAX31865::spi_write(uint8_t* write_value, uint16_t write_size)
{
	int status = 0;
	if (!spi_tool || !write_value || spi_tool->fd <= 0)
	{
		return -1;
	}
	struct spi_ioc_transfer tr = {};
	tr.tx_buf = (unsigned long)write_value;
	tr.rx_buf = 0;
	tr.len = write_size;
	tr.delay_usecs = 0;
	tr.speed_hz = spi_tool->hz;
	tr.bits_per_word = spi_tool->bits;
	tr.tx_nbits = 16;
	tr.rx_nbits = 0;

	status = ioctl(spi_tool->fd, SPI_IOC_MESSAGE(1), &tr);

//	qDebug(" write_value : [%02X] [%02X]", write_value[0], write_value[1]);

	if (status < 0)
	{
		return 0;
	}

	return write_size;
}

/**
 * @brief SPI read
 * @param write_value write message
 * @param write_size write message length
 * @param read_value read message
 * @param read_size read message length
 * @retval read count
 */
int MAX31865::spi_read(uint8_t* write_value, uint16_t write_size, uint8_t* read_value, uint16_t read_size)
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
	tr.tx_nbits = 8;
	tr.rx_nbits = 8;

	status = ioctl(spi_tool->fd, SPI_IOC_MESSAGE(1), &tr);

//	qDebug(" write_value : [%02X]", write_value[0]);
//	qDebug(" read_value : [%02X] [%02X]", read_value[0], read_value[1]);


	if (status < 0)
	{
		return 0;
	}

	return read_size;
}

/**
 * @brief default setting
 */
void MAX31865::write_config()
{
	MAX31865_CONFIG config;

	uint8_t conf_cmd[3];

	config.config_reg.v_bias = 1;
	config.config_reg.conv_mode = 1;
	config.config_reg.shot = 1;
	config.config_reg.wire = 1;
	config.config_reg.fault_cycle_control = 0;
	config.config_reg.fault_status_clear = 1;
	config.config_reg.notch_filter_sel = 0;

	conf_cmd[0] = config.config_value;
	conf_cmd[1] = 0x80|CONFIGURATION_REG;
	conf_cmd[2] = 0x00;

	spi_write(conf_cmd, 2);
}

/**
 * @brief set default threshold setting
 */
void MAX31865::write_threshold()
{
	unsigned char rtd_h_th_msb[2] = {0xFF,  0x80|HIGH_FAULT_MSB_REG};
	unsigned char rtd_h_th_lsb[2] = {0xFF,  0x80|HIGH_FAULT_LSB_REG};
	unsigned char rtd_l_th_msb[2] = {0x00,  0x80|LOW_FAULT_MSB_REG};
	unsigned char rtd_l_th_lsb[2] = {0x00,  0x80|LOW_FAULT_LSB_REG};

	spi_write(rtd_h_th_msb, 2);
	spi_write(rtd_h_th_lsb, 2);
	spi_write(rtd_l_th_msb, 2);
	spi_write(rtd_l_th_lsb, 2);
}

/**
 * @brief read rtd registance adc raw data
 * @retval adc value
 */
MAX31865::MAX31865_RTD MAX31865::read_rtd_adc()
{
	MAX31865_RTD rtd;

	uint8_t rtd_msbs[2] = {0xFF, RTD_MSB_REG};
	uint8_t rtd_lsbs[2] = {0xFF, RTD_LSB_REG};
	uint8_t read_value = 0;

	spi_read(rtd_msbs, 1, &read_value, 1);

	rtd.msbs_lsbs.rtd_msbs = read_value;

	spi_read(rtd_lsbs, 1, &read_value, 1);

	rtd.msbs_lsbs.rtd_lsbs = read_value;

//	qDebug("MAX31865 ADC = %02X%02X", rtd.msbs_lsbs.rtd_msbs, rtd.msbs_lsbs.rtd_lsbs);

	return rtd;
}

/**
 * @brief read fault status register
 * @retval fault status
 */
MAX31865::MAX31865_FAULT_STATUS MAX31865::read_fault_status()
{
	MAX31865_FAULT_STATUS fault_status;

	unsigned char rtd_fault[2] = {0xFF, FAULT_STATUS_REG};
	uint8_t read_value;

	spi_read(rtd_fault, 1, &read_value, 1);

	fault_status.fault_status = read_value;

	//qDebug("MAX31865 Fault status = %02X", fault_status.fault_status);

	return fault_status;
}

/**
 * @brief calcurate sensor temperature
 * @param rtd adc value
 * @retval sensor temperature
 */
double MAX31865::CalcTemperature(MAX31865_RTD rtd)
{
	double calc_a = 0.0;
	int16_t rtd_adc = 0;
	double rtd_r = 0.0;
	double rtd_temperature = 0.0;

	rtd_adc = rtd.value.rtd_data;
	rtd_r = (double)rtd_adc * Ref_R / 32768.0;

	calc_a = rtd_R0 * (4.0 * rtd_B * rtd_r + (rtd_A * rtd_A - 4.0 * rtd_B) * rtd_R0);

    rtd_temperature = (sqrt(calc_a) - rtd_A * rtd_R0) / (2 * rtd_B * rtd_R0);

	return rtd_temperature;
}

/**
 * @brief read input status
 * @param data input status
 * @retval probe temperaute
 */
double MAX31865::getTemperature()
{
	MAX31865_RTD rtd;
	MAX31865_FAULT_STATUS fault_status;

    double  rtdValue = 100000;

	write_config();
    rtd = read_rtd_adc();

	if (rtd.value.rtd_fault)
	{
		fault_status = read_fault_status();
//        qDebug("RTD falut(%02X)", fault_status.fault_status);
	}
    else
    {
        rtdValue = CalcTemperature(rtd);
    }

    return rtdValue;
}

bool MAX31865::jig_test()
{
	MAX31865_CONFIG config;

	uint8_t conf_cmd[3];

	config.config_reg.v_bias = 0;
	config.config_reg.conv_mode = 0;
	config.config_reg.shot = 0;
	config.config_reg.wire = 0;
	config.config_reg.fault_cycle_control = 0;
	config.config_reg.fault_status_clear = 0;
	config.config_reg.notch_filter_sel = 0;

	conf_cmd[0] = config.config_value;
	conf_cmd[1] = 0x80|CONFIGURATION_REG;
	conf_cmd[2] = 0x00;

	spi_write(conf_cmd, 2);
	if (getConf() & 0x20) {
		return true;
	} else {
		return false;
	}
}
