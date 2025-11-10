#include <xc.h>
#define _XTAL_FREQ 4000000

void LCD_CMD(unsigned char lcd_cmd) {
    RC0 = 0;
    PORTD = lcd_cmd;  
    RC1 = 1;
    __delay_us(1);
    RC1 = 0;
    __delay_ms(2);
}

void LCD_DATA(unsigned char lcd_data) {
    RC0 = 1;
    PORTD = lcd_data;
    RC1 = 1;
    __delay_us(1);
    RC1 = 0;
    __delay_ms(2);
}

void sendString(char string[], size_t length) {
    for (int i = 0; i < length; i++) {
        LCD_DATA(string[i]);
    }
}

void main(void) {
    TRISD = 0;    
    TRISC = 0;     
    PORTD = 0;
    PORTC = 0;

    __delay_ms(20);

    LCD_CMD(0x38);
    LCD_CMD(0x0C);
    LCD_CMD(0x06);
    LCD_CMD(0x01);
    __delay_ms(2);

    char string[] = {'H','E','L','L','O'};
    size_t length = sizeof(string) / sizeof(string[0]);
    sendString(string, length);

    while (1);
}
