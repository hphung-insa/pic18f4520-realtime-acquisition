/************************   CARTOUCHE à COMPLETER    *******************************
* Nom du fichier: TP2_LCD.C
* Microcontroleur : 18F4520
* Carte à utiliser : carte easyPIC v7 + Afficheur LCD. 
*	les connexions entre le microcontroleur et le LCD sont:
*			coté LCD								côté 18F4520
*				masse				relié à				masse
*				Données (D4 à D7)	relié à				__RB0-RB3_
*				E					relié à				__RB5___
*				R/W					non relié
*				RS					relié à				__RB4___
* Explication du programme :  Ce programme permet de initialiser un afficheur LCD pour y écrire
*  des caractères et du texte, gérer la position du curseur, et simuler l'évolution de l'affichage d'une température numérique.
*
*
*
* INSA CENTRE VAL DE LOIRE GSI
* Date de création : 23/10/2026		
* Dernière modification: 	23/10/2026
* Auteurs : PHUNG Huu Quoc Huy - PHAN Nguyen Tuong Van - TOKPO Fawaz				
* groupe de TP: 3
***************************************************************************************/
#define _XTAL_FREQ 8000000              // définition de la fréquence du Quartz

//Definition du fichier header contenant les caractéristiques du microcontroleur
//(et les fonctions delay)*/
#include <xc.h>
//autres fichiers header associé au projet 
#include "lcd.h"

//Configuration des bits systemes
#pragma config WDT = OFF, OSC = HS, MCLRE = ON, LVP = OFF

// définition des prototypes de fonction
void DelayMs(unsigned int N);

/**********************************************************************************************
***********************************************************************************************
*		void main(void)
* fonction : Programme principal permettant de  ___________________
*
* Argument : aucun
* Retour : aucun
************************************************************************************************
***********************************************************************************************/
void main(void)
{
	/*************** variables locales à main *****************/
    unsigned char c = 'A';
    unsigned char text[]="TEMP:";
    unsigned char digits_temp[3]={2,0,4};
    
	/*************** initialisations *****************/
	InitLCD();				// initialisation du LCD
    
    // étape 4
    //WriteStringToLCD(text);   
    // WriteStringConstToLCD((const unsigned char *)"TEMPERATURE:");


	/*** boucle infinie ***/
	while(1)
	{
        // étape 1
        //WriteDataToLCD('A');                     // écrire le caractère 'A' sur le LCD
        //DelayMs(200);
        
        // étape 2
        //WriteDataToLCD(c);        // écrire le caractère sur le LCD et incrémenter
        //c++;           
        //DelayMs(200);

        // étape 3
        //ClearLCDScreen();               // clear display
         //WriteDataToLCD(c);             // écrire le caractère sur le LCD et incrémenter
         //c++;                 
        //DelayMs(500);

        // étape 5
        //GotoLine2ToLCD(2);           // 2ème ligne 3ème position du LCD
        //WriteStringConstToLCD((const unsigned char *)"21,7°C");       // envoi du texte "21,7°C"
        //DelayMs(500);

        // étape 6
        //GotoLine2ToLCD(2);                 // 2ème ligne 3ème position du LCD
        //WriteBCDToLCD(digits_temp[0]);        // envoi dizaine
        //WriteBCDToLCD(digits_temp[1]);   // envoi unité
        //WriteDataToLCD(',');                // envoi ',' sur le LCD
         //WriteBCDToLCD(digits_temp[2]);              // envoi dizième
//        WriteStringConstToLCD((const unsigned char *)"°C");
//        DelayMs(500);
        
        // étape 7
//        digits_temp[2]++;
//        if(digits_temp[2]>9) {digits_temp[2]=0; digits_temp[1]++;}
//        if(digits_temp[1]>9) {digits_temp[1]=0; digits_temp[0]++;}
//        if(digits_temp[0]>9) {digits_temp[0]=0;}
        
  	}
}

void DelayMs(unsigned int N)
{
    unsigned int i;
    for(i=0;i<N;i++)   __delay_ms(1); 
}