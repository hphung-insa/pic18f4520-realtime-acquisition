
// Function Declarations for Generic Functions.c

#ifndef __LCD
#define __LCD

// Define Pins
#define LCD_E    			LATBbits.LATB5      // Enable pin for LCD
#define LCD_RS	 			LATBbits.LATB4      // RS pin for LCD
#define LCD_Data_Bus_D4		LATBbits.LATB0		// Data bus bit 4
#define LCD_Data_Bus_D5		LATBbits.LATB1		// Data bus bit 5
#define LCD_Data_Bus_D6		LATBbits.LATB2		// Data bus bit 6
#define LCD_Data_Bus_D7		LATBbits.LATB3      // Data bus bit 7
#define LCD_Data_Bus		LATB                // Data bus


// Define Pins direction registers
#define LCD_E_Dir     			TRISBbits.TRISB5
#define LCD_RS_Dir   	 		TRISBbits.TRISB4
#define LCD_Data_Bus_Dir_D4   	TRISBbits.TRISB0
#define LCD_Data_Bus_Dir_D5     TRISBbits.TRISB1
#define LCD_Data_Bus_Dir_D6  	TRISBbits.TRISB2
#define LCD_Data_Bus_Dir_D7 	TRISBbits.TRISB3

// Constants
#define E_Delay     1  


// Function Declarations
void WriteCommandToLCD(unsigned char);
void WriteDataToLCD(unsigned char);
void InitLCD(void);
void WriteStringToLCD(unsigned char*);
void WriteStringConstToLCD(const unsigned char*);
void ClearLCDScreen(void);
void GotoLine1ToLCD(unsigned char p);
void GotoLine2ToLCD(unsigned char p);
void WriteBCDToLCD(unsigned char c);

#endif