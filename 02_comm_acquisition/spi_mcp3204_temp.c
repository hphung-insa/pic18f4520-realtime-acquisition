/**********************************************************************
- Programme réalisant :
  - Lecture de la température (capteur LM35 + ADC MCP3204 en SPI)
  - et affichage de la valeur sur un LCD 2x16.
***********************************************************************
- Nom de fichier : TP3_SPI_temperature.C
- Date de création : 23/10/2026
- Dernière modification : 23/10/2026
- Auteurs : PHUNG Huu Quoc Huy - PHAN Nguyen Tuong Van - TOKPO Fawaz
- Etablissement : INSA CENTRE VAL DE LOIRE
- Année d'étude : 4ème année
- Groupe TP : 3
***********************************************************************
- Fichiers requis : xc.h (pic18f4520.h)
  - spi.h (spi.c à inclure dans le projet)
  - lcd.h (lcd.c à inclure dans le projet)
***********************************************************************
- Câblages et notes :
  - câblage entre µC et LCD :
    - RB0 à RB3 reliées à 4 bits de données
    - RB4 relié à RS (register select)
    - non relié à RW (read/write)
    - RB5 relié à E (enable)
  - câblage entre µC et MCP3204 :
    - RC3 (SCK) relié à CLK
    - RC5 (SDO) relié à DIN
    - RC4 (SDI) relié à DOUT
    - RE0 relié à /CS
  - la tension à convertir sur le MCP3204 est ch1-ch0
***********************************************************************/

#define _XTAL_FREQ 8000000 // définition de la fréquence du Quartz

/* Définition du fichier header contenant les caractéristiques du microcontroleur (et les fonctions delay) */
#include <xc.h>

/* autres fichiers header associés au projet */
#include "LCD.h"
#include "spi.h"

/* Configuration des bits systèmes */
#pragma config WDT = OFF, OSC = HS, MCLRE = ON, LVP = OFF

// déclaration des fonctions
unsigned int LectureTemperature_ADC_SPI(void);
void ConversionBCDTemperature(unsigned int temp, unsigned char *digits);
void AffichageTemperature(unsigned char *digits_temp);
void DelayMs(unsigned int N);

// définition de la broche de sélection de l'esclave pour la SPI
#define SPI_CS LATEbits.LATE0 // /CS du MCP3204 sur RE0

/************************************************************************
- void main(void)
- fonction : Programme principal permettant de lire et afficher la température
- Argument : aucun
- Retour : aucun
*************************************************************************/
void main(void)
{
    /*************** variables locales à main *****************/
    unsigned int Temperature;
    unsigned char digits_temp[4] = {0, 0, 0, 0};

    /*************** initialisations *****************/
    InitLCD();  // initialisation du LCD
    spi_init(); // initialisation de la SPI
    WriteStringConstToLCD((const unsigned char *)"TEMPERATURE :");

    /*** boucle infinie ***/
    while(1)
    {
        Temperature = LectureTemperature_ADC_SPI();        // lecture de la température
        ConversionBCDTemperature(Temperature, digits_temp); // conversion en 4 digits
        GotoLine2ToLCD(3);
        AffichageTemperature(digits_temp);
        DelayMs(500);
    }
}

/************************************************************************
; unsigned int LectureTemperature_ADC_SPI(void)
; fonction : lecture de la valeur température convertie par l'ADC MCP3204
;            communication par liaison SPI, correction éventuelle par coefficient
; Appel : rien
; Retour : la valeur de la température (sur 16 bits limité à 12 bits)
*************************************************************************/
unsigned int LectureTemperature_ADC_SPI(void)
{
    unsigned int result = 0;
    unsigned char resultH = 0, resultL = 0;

    SPI_CS = 0;                       // on sélectionne le MCP3204 (/CS = 0)
    echangeSPI(0b00000100);           // bit de start + mode différentiel (SGL/DIFF=0), D2=0
    resultH = echangeSPI(0b01000000); // on envoie D1=0, D0=1 (CH1-CH0) et on reçoit B11 à B8
    resultL = echangeSPI(0x00);       // octet bidon, on reçoit B7 à B0
    SPI_CS = 1;                       // fin de la conversion (/CS = 1)

    resultH = resultH & 0x0F;                                    // on garde seulement B11 à B8
    result = ((unsigned int)resultH) * 256 + resultL;            // on regroupe les 12 bits
    result = (unsigned int)(((unsigned long)result * 122) / 100); // coefficient 1,22 -> 1/10e de °C

    return result;
}

/************************************************************************
; void ConversionBCDTemperature(unsigned int temp, unsigned char *digits)
; fonction : conversion de la valeur convertie 12 bits temp (0 à 4095) en 1/10e de degré
;            en BCD sur 4 digits Centaines, Dizaines, Unités, Dixièmes (0 à 9)
; Argument : - temp est la valeur de la température (avec 12 bits significatifs)
;            - *digits est l'adresse du tableau des 4 digits de la température
; Retour : aucun (le tableau des digits est modifié)
*************************************************************************/
void ConversionBCDTemperature(unsigned int temp, unsigned char *digits)
{
    digits[0] = 0; // centaines
    while(temp >= 1000) // 1000 dixièmes = 100 °C
    {
        temp = temp - 1000;
        digits[0]++;
    }

    digits[1] = 0; // dizaines
    while(temp >= 100) // 100 dixièmes = 10 °C
    {
        temp = temp - 100;
        digits[1]++;
    }

    digits[2] = 0; // unités
    while(temp >= 10) // 10 dixièmes = 1 °C
    {
        temp = temp - 10;
        digits[2]++;
    }

    digits[3] = temp; // le reste = dixièmes de degré
}

/************************************************************************
; void AffichageTemperature(unsigned char *digits_temp)
; fonction : affiche la température en 1/10e de degré sur le LCD
;            le message affiché est de la forme : "XXX,X°C"
; Argument : adresse (pointeur) du tableau des 4 digits de la température
; Retour : rien
*************************************************************************/
void AffichageTemperature(unsigned char *digits_temp)
{
    if(digits_temp[0] == 0)
    {
        WriteDataToLCD(' ');
    }
    else
    {
        WriteBCDToLCD(digits_temp[0]);
    }

    if((digits_temp[0] == 0) && (digits_temp[1] == 0))
    {
        WriteDataToLCD(' ');
    }
    else
    {
        WriteBCDToLCD(digits_temp[1]);
    }

    WriteBCDToLCD(digits_temp[2]);
    WriteDataToLCD(',');
    WriteBCDToLCD(digits_temp[3]);
    WriteStringConstToLCD((const unsigned char *)"°C");
}

void DelayMs(unsigned int N)
{
    unsigned int i;
    for(i = 0; i < N; i++) __delay_ms(1);
}