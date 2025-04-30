#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define I2C_DEV "/dev/i2c-1"
#define ADC_ADDR 0x68 // przykładowo, sprawdź i2cdetect
#define LCD_ADDR 0x27 // przykładowo, sprawdź i2cdetect

int main() {
    int i2c_fd;
    uint8_t buf[4];
    
    // Otwieramy i2c
    if ((i2c_fd = open(I2C_DEV, O_RDWR)) < 0) {
        perror("open");
        exit(1);
    }

    while (1) {
        // ADC - ustaw adres
        if (ioctl(i2c_fd, I2C_SLAVE, ADC_ADDR) < 0) {
            perror("ioctl ADC");
            exit(1);
        }

        uint8_t config = 0b10010000; // One-shot, channel 1, 16bit, gain x1
        write(i2c_fd, &config, 1);

        usleep(70000); // czekamy 70ms

        read(i2c_fd, buf, 2);
        int16_t value1 = (buf[0] << 8) | buf[1];

        // Drugi kanał?
        config = 0b11010000; // One-shot, channel 2, 16bit, gain x1
        write(i2c_fd, &config, 1);
        usleep(70000);
        read(i2c_fd, buf, 2);
        int16_t value2 = (buf[0] << 8) | buf[1];

        printf("ADC1: %d, ADC2: %d\n", value1, value2);

        // LCD - ustaw adres
        if (ioctl(i2c_fd, I2C_SLAVE, LCD_ADDR) < 0) {
            perror("ioctl LCD");
            exit(1);
        }

        // Tutaj wywołujesz funkcje do pisania na LCD:
        // lcd_set_cursor(0, 0);
        // lcd_printf("ADC1: %d", value1);
        // lcd_set_cursor(1, 0);
        // lcd_printf("ADC2: %d", value2);

        sleep(1);
    }

    close(i2c_fd);
    return 0;
}


#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#define LCD_BACKLIGHT 0x08
#define ENABLE 0x04
#define LCD_CMD 0
#define LCD_DATA 1

static int lcd_fd = -1; // file descriptor

void lcd_toggle_enable(uint8_t bits) {
    usleep(500);
    uint8_t buf = bits | ENABLE;
    write(lcd_fd, &buf, 1);
    usleep(500);
    buf = bits & ~ENABLE;
    write(lcd_fd, &buf, 1);
    usleep(500);
}

void lcd_send_byte(uint8_t bits, uint8_t mode) {
    uint8_t high = mode | (bits & 0xF0) | LCD_BACKLIGHT;
    uint8_t low = mode | ((bits << 4) & 0xF0) | LCD_BACKLIGHT;

    write(lcd_fd, &high, 1);
    lcd_toggle_enable(high);

    write(lcd_fd, &low, 1);
    lcd_toggle_enable(low);
}

void lcd_send_command(uint8_t cmd) {
    lcd_send_byte(cmd, LCD_CMD);
}

void lcd_send_data(uint8_t data) {
    lcd_send_byte(data, LCD_DATA);
}

void lcd_init(int fd) {
    lcd_fd = fd;

    usleep(50000); // 50ms

    lcd_send_command(0x33); // initialization
    lcd_send_command(0x32); // set to 4-bit mode
    lcd_send_command(0x06); // cursor move direction
    lcd_send_command(0x0C); // display On, cursor Off, blink Off
    lcd_send_command(0x28); // 2 line display
    lcd_send_command(0x01); // clear display
    usleep(5000);
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t row_offsets[] = { 0x00, 0x40, 0x14, 0x54 };
    lcd_send_command(0x80 | (col + row_offsets[row]));
}

void lcd_clear() {
    lcd_send_command(0x01);
    usleep(5000);
}

void lcd_printf(const char *str) {
    while (*str) {
        lcd_send_data((uint8_t)*str++);
    }
}
