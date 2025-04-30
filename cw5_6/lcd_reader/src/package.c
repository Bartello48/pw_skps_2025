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
    lcd_printf(i2c_fd, "TEST", 5, 0, 0);
    sleep(10);

    while (1) {
        if (ioctl(i2c_fd, I2C_SLAVE, ADC_ADDR) < 0) {
            perror("ioctl ADC");
            exit(1);
        }

        uint8_t config = 0b10010000; 
        write(i2c_fd, &config, 1);

        usleep(70000); 

        read(i2c_fd, buf, 2);
        int16_t value1 = (buf[0] << 8) | buf[1];

        config = 0b11010000; 
        write(i2c_fd, &config, 1);
        usleep(70000);
        read(i2c_fd, buf, 2);
        int16_t value2 = (buf[0] << 8) | buf[1];

        printf("ADC1: %d, ADC2: %d\n", value1, value2);


        if (ioctl(i2c_fd, I2C_SLAVE, LCD_ADDR) < 0) {
            perror("ioctl LCD");
            exit(1);
        }

        
        char str[9];
        sprintf(str, "ADC1: %d", value1);
        lcd_printf(i2c_fd, str, sizeof(str)/sizeof(char), 0, 0);
        sprintf(str, "ADC1: %d", value2);
        lcd_printf(i2c_fd, str, sizeof(str)/sizeof(char), 1, 0);


        sleep(1);
    }

    close(i2c_fd);
    return 0;
}

