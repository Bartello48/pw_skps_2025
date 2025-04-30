CC=$(CROSS_COMPILE)gcc
all: lcd_reader

lcd_reader : package.c
	$(CC) $(CFLAGS) -o lcd_reader lcd.c package.c
