#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "./lcd.h"

#define I2C_DEV "/dev/i2c-1"
#define ADC_ADDR 0x68
#define LCD_ADDR 0x27

int main() {
    int i2c_fd;
    uint8_t buf[4];
    
    if ((i2c_fd = open(I2C_DEV, O_RDWR)) < 0) {
        perror("open");
        exit(1);
    }

    if (ioctl(i2c_fd, I2C_SLAVE, LCD_ADDR) < 0) {
        perror("ioctl LCD");
        exit(1);
    }


    lcd_init(i2c_fd);

    while (1) {
        if (ioctl(i2c_fd, I2C_SLAVE, ADC_ADDR) < 0) {
            perror("ioctl ADC");
            exit(1);
        }

        uint8_t config = 0b10010000; 
        write(i2c_fd, &config, 1);

        do
        {
            read(i2c_fd, buf, 2);
            printf("Data not ready for ADC 1\n");
        } while (buf[0] >> 7 != 0);
         

        // read(i2c_fd, buf, 2);
        buf[0] = (buf[0] & 0b00001111) << 4;
        buf[1] = (buf[1] & 0b00001111) << 4;
        buf[2] = (buf[2] & 0b00001111) << 4;
        buf[3] = (buf[3] & 0b00001111) << 4;



        int16_t value1 = buf[0] << 12 | buf[1] << 8 | buf[2] <<4 | buf[3];

        config = 0b10110000; 
        write(i2c_fd, &config, 1);
        do
        {
            read(i2c_fd, buf, 2);
            printf("Data not ready for ADC 2\n");
        } while (buf[0] >> 7 != 0);
        // read(i2c_fd, buf, 2);
        int16_t value2 = (buf[0] << 8) | buf[1];

        printf("ADC1: %d, ADC2: %d\n", value1, value2);


        if (ioctl(i2c_fd, I2C_SLAVE, LCD_ADDR) < 0) {
            perror("ioctl LCD");
            exit(1);
        }

        
        char str[9];
        sprintf(str, "ADC1: %d", value1);
        lcd_printf(i2c_fd, str, strlen(str), 0, 0);
        sprintf(str, "ADC2: %d", value2);
        lcd_printf(i2c_fd, str, strlen(str), 1, 0);


        sleep(1);
    }

    close(i2c_fd);
    return 0;
}

