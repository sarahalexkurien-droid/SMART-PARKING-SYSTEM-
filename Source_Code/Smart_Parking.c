#include <xc.h>
#include <stdint.h>

#define _XTAL_FREQ 20000000

// CONFIGURATION BITS
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

// I2C LCD SETTINGS
#define LCD_ADDR 0x27

#define LCD_RS 0x01
#define LCD_EN 0x04
#define LCD_BL 0x08

// IR SENSORS
#define ENTRY RB0
#define EXIT_SENSOR RB4

// PUSH BUTTON
#define BUTTON RC0

// LEDs
#define GREEN RD0
#define RED RD1

#define MAX_SLOTS 5

// VARIABLES
unsigned char occupied = 0;

unsigned char entry_waiting = 0;
unsigned char gate_open = 0;

unsigned char previous_entry = 1;
unsigned char previous_exit = 1;

unsigned int press_ticks = 0;

unsigned char button_down = 0;
unsigned char reset_done = 0;


// ---------------- I2C FUNCTIONS ----------------

void I2C_Init()
{
    SSPCON = 0x28;
    SSPCON2 = 0x00;
    SSPSTAT = 0x00;

    SSPADD = 31;

    TRISC3 = 1;
    TRISC4 = 1;
}

void I2C_Wait()
{
    while ((SSPCON2 & 0x1F) || (SSPSTAT & 0x04));
}

void I2C_Start()
{
    I2C_Wait();
    SEN = 1;
}

void I2C_Stop()
{
    I2C_Wait();
    PEN = 1;
}

void I2C_Write(unsigned char data)
{
    I2C_Wait();
    SSPBUF = data;
}


// ---------------- LCD FUNCTIONS ----------------

void LCD_Send_Nibble(unsigned char nibble,
                     unsigned char rs)
{
    unsigned char data;

    data = nibble & 0xF0;

    if(rs)
        data |= LCD_RS;

    data |= LCD_BL;

    I2C_Start();

    I2C_Write(LCD_ADDR << 1);

    I2C_Write(data | LCD_EN);
    __delay_us(1);

    I2C_Write(data & ~LCD_EN);

    I2C_Stop();
}

void LCD_Send_Byte(unsigned char data,
                   unsigned char rs)
{
    LCD_Send_Nibble(data & 0xF0, rs);

    LCD_Send_Nibble((data << 4) & 0xF0, rs);
}

void LCD_Command(unsigned char cmd)
{
    LCD_Send_Byte(cmd, 0);
    __delay_ms(2);
}

void LCD_Char(unsigned char data)
{
    LCD_Send_Byte(data, 1);
}

void LCD_String(const char *str)
{
    while(*str)
    {
        LCD_Char(*str++);
    }
}

void LCD_Init()
{
    __delay_ms(20);

    LCD_Send_Nibble(0x30, 0);
    __delay_ms(5);

    LCD_Send_Nibble(0x30, 0);
    __delay_ms(1);

    LCD_Send_Nibble(0x30, 0);
    __delay_ms(1);

    LCD_Send_Nibble(0x20, 0);

    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);

    __delay_ms(2);
}


// ---------------- DISPLAY FUNCTIONS ----------------

void Display_Slots()
{
    LCD_Command(0x01);

    LCD_Command(0x80);
    LCD_String("Slots Available");

    LCD_Command(0xC0);
    LCD_String("Free: ");

    LCD_Char('0' + (MAX_SLOTS - occupied));

    LCD_String(" / 5");
}

void Parking_Full()
{
    LCD_Command(0x01);

    LCD_Command(0x80);
    LCD_String("Parking Full");

    LCD_Command(0xC0);
    LCD_String("No Slots Left");
}


// ---------------- MAIN PROGRAM ----------------

void main()
{
    ADCON1 = 0x06;

    TRISB = 0x11;
    TRISC = 0x19;
    TRISD = 0x00;

    PORTB = 0x00;
    PORTC = 0x00;
    PORTD = 0x00;

    GREEN = 0;
    RED = 0;

    I2C_Init();

    LCD_Init();

    Display_Slots();

    previous_entry = ENTRY;
    previous_exit = EXIT_SENSOR;

    while(1)
    {
        unsigned char current_entry = ENTRY;
        unsigned char current_exit = EXIT_SENSOR;
        unsigned char current_button = BUTTON;


        // 1. ENTRY SENSOR DETECTION

        if(previous_entry == 1 && current_entry == 0)
        {
            entry_waiting = 1;

            LCD_Command(0x01);
            LCD_String("Press Button");

            GREEN = 0;
            RED = 0;
        }


        // 2. EXIT SENSOR DETECTION

        if(previous_exit == 1 && current_exit == 0)
        {
            if(occupied > 0)
            {
                occupied--;
            }

            if(!gate_open)
            {
                if(occupied < MAX_SLOTS)
                    RED = 0;

                if(!entry_waiting)
                    Display_Slots();
            }
        }


        // 3. BUTTON PRESS DETECTION

        if(current_button == 0)
        {
            if(button_down == 0)
            {
                button_down = 1;
                press_ticks = 0;
                reset_done = 0;
            }

            if(press_ticks < 300)
            {
                press_ticks++;
            }


            // 4. ADMIN RESET (3 SECONDS)

            if(press_ticks >= 300 && !reset_done)
            {
                if(ENTRY == 1 && gate_open == 0)
                {
                    occupied = 0;

                    entry_waiting = 0;

                    GREEN = 0;
                    RED = 0;

                    LCD_Command(0x01);
                    LCD_String("Count Reset!");

                    __delay_ms(1000);

                    Display_Slots();

                    reset_done = 1;
                }
            }
        }


        // 5. BUTTON RELEASE

        else
        {
            if(button_down == 1)
            {
                button_down = 0;

                // SHORT BUTTON PRESS

                if(press_ticks > 0 &&
                   press_ticks < 300 &&
                   !reset_done &&
                   entry_waiting &&
                   ENTRY == 0)
                {
                    if(occupied < MAX_SLOTS)
                    {
                        GREEN = 1;
                        RED = 0;

                        gate_open = 1;

                        LCD_Command(0x01);
                        LCD_String("Slots Available");
                    }

                    else
                    {
                        GREEN = 0;
                        RED = 1;

                        Parking_Full();
                    }
                }

                press_ticks = 0;
            }
        }


        // 6. CAR PASSES ENTRY SENSOR

        if(gate_open == 1 && ENTRY == 1)
        {
            if(occupied < MAX_SLOTS)
            {
                occupied++;
            }

            gate_open = 0;
            entry_waiting = 0;

            GREEN = 0;

            if(occupied >= MAX_SLOTS)
                RED = 1;
            else
                RED = 0;

            if(occupied >= MAX_SLOTS)
                Parking_Full();
            else
                Display_Slots();
        }


        // 7. ENTRY SENSOR CLEARED WITHOUT ENTRY

        if(entry_waiting && ENTRY == 1 && !gate_open)
        {
            entry_waiting = 0;

            if(occupied >= MAX_SLOTS)
            {
                RED = 1;
                Parking_Full();
            }
            else
            {
                RED = 0;
                Display_Slots();
            }
        }


        // UPDATE PREVIOUS SENSOR STATES

        previous_entry = current_entry;
        previous_exit = current_exit;

        __delay_ms(10);
    }
}

