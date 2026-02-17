/***************
 * main.c Reads analog voltage and writes
* both digital value and corresponding voltage result 
* to the serial port and the SSD1306 OLED
Ralph Waddell
april 26, 2025
 */


#include "my_adc_lib.h"
#include "my_uart_lib.h"
#include "SSD1306.h"
#include "i2c.h"

#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include <stdbool.h>

#define TOO_HOT_F   80.0

int main(void) {
    // PD6 LED output
    DDRD  |=  (1<<DDD6);
    // PD2 button input w/ pull-up
    DDRD  &= ~(1<<DDD2);
    PORTD |=  (1<<PORTD2);

    uart_init();
    adc_init();
    OLED_Init();

    char buf[8];
    while (1) {
        // update volts value continuously
        //calculate temperature in C and F using volts
        unsigned int raw = get_adc();  
        double volts = raw * V_REF / 1023.0;
        double tempC = (volts - 0.5) * 100.0;
        double tempF = tempC * 9.0 / 5.0 + 32.0;

        // check for button press to toggle units
        bool showC = !(PIND & (1<<PIND2));
        double  outTemp = showC ? tempC : tempF;
        char    unit    = showC ? 'C'   : 'F';

        // check if too hot, if so turn on LED
        if (tempF > TOO_HOT_F) PORTD |=  (1<<PORTD6);
        else                   PORTD &= ~(1<<PORTD6);

        //format to one decimal place
        dtostrf(outTemp, 4, 1, buf);
        buf[4] = unit;
        buf[5] = '\0';

        send_string("Temp: ");
        send_string(buf);
        uart_send('\r');
        uart_send('\n');

        OLED_GoToLine(2);
        OLED_DisplayString("Temp:");
        OLED_GoToLine(4);
        OLED_DisplayString(buf);

        _delay_ms(500);
    }
}