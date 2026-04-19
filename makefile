build:
	avr-gcc main.c -o main.out -Os -Wall -mmcu=attiny85 

all: build

flash: build
	avrdude -v -p t85 -c usbtiny -U flash:w:main.out