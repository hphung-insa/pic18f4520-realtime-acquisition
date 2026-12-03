/************************ CARTOUCHE à COMPLETER *******************************
- Nom du fichier : TP4_I2C_horodateur.C
- Microcontroleur : 18F4520
- Carte à utiliser : carte mère easyPIC v7 avec micro PIC18F4520
  + Afficheur LCD (2 lignes 16 caractères)
  + carte fille "RTC2 Click" avec Horodateur DS1307
  par liaison I2C (connexion par MikroBus)
- Date de création : 16/11/2026
- Dernière modification : 16/11/2026
- Auteurs : PHUNG Huu Quoc Huy - PHAN Nguyen Tuong Van - TOKPO Fawaz
- Etablissement : INSA CENTRE VAL DE LOIRE
- Année d'étude : 4ème année
- Groupe TP : 3
*************************************************************************************
- Programme réalisant :
  - la mise à l'heure du DS1307 par la liaison I2C
  - la lecture de la date et de l'heure (secondes à année) par I2C
  - l'affichage du jour, de la date et de l'heure sur le LCD
  - la sortie SQW/OUT du DS1307 réglée à 1 Hz (registre CONTROL)
*************************************************************************************
- Fichiers requis : xc.h
  - i2c.h (i2c.c à inclure dans le projet)
  - lcd.h (lcd.c à inclure dans le projet)
*************************************************************************************
- Câblages et notes :
  - câblage entre µC et LCD :
    - RB0 à RB3 reliées à 4 bits de données
    - RB4 relié à RS (register select)
    - non relié à RW (read/write)
    - RB5 relié à EN (enable)
  - câblage entre µC et DS1307 :
    - RC3 (broche 18) relié à SCL
    - RC4 (broche 23) relié à SDA
***********************************************************************/

#define _XTAL_FREQ 8000000 // définition de la fréquence du Quartz

/* Définition du fichier header contenant les caractéristiques du microcontroleur */
#include <xc.h>

/* autres fichiers header associés au projet */
#include "LCD.h"
#include "i2c.h"

/* Configuration des bits systèmes */
#pragma config WDT = OFF, OSC = HS, MCLRE = ON, LVP = OFF

/********************** déclarations des fonctions *********************/
void Mise_a_Heure_Horodateur(unsigned char *tableau);
void Lecture_Heure_Horodateur(unsigned char *tableau);
void Aff_LCD_Date_Heure(unsigned char *tableau);
void lcd_aff_bcd_2digits(char val);
void lcd_aff_JourSemaine(char JSem);
void DelayMs(unsigned int N);

/************************************************************************
- void main(void)
- fonction : Programme principal permettant de mettre l'horodateur à l'heure,
  puis de lire et d'afficher la date et l'heure sur le LCD toutes les 500 ms
- Argument : aucun
- Retour : aucun
*************************************************************************/
void main(void)
{
    /*************** variables locales à main *****************/
    unsigned char tableau_mise_a_heure[7];  // valeurs envoyées au DS1307
    unsigned char tableau_lecture_heure[7]; // valeurs lues dans le DS1307

    /*************** initialisations *****************/
    I2C_init(); // initialisation de la liaison I2C

    tableau_mise_a_heure[0] = 0x53; // valeur initiale des secondes : 53 (bit CH = 0, horloge active)
    tableau_mise_a_heure[1] = 0x28; // valeur initiale des minutes : 28
    tableau_mise_a_heure[2] = 0x10; // valeur initiale des heures : 10 (mode 24 h)
    tableau_mise_a_heure[3] = 0x01; // valeur initiale du jour de la semaine : 1 (lundi)
    tableau_mise_a_heure[4] = 0x04; // valeur initiale du jour du mois : 04
    tableau_mise_a_heure[5] = 0x11; // valeur initiale du mois : 11 (novembre)
    tableau_mise_a_heure[6] = 0x24; // valeur initiale de l'année : 24 (2024)

    Mise_a_Heure_Horodateur(tableau_mise_a_heure); // on envoie la mise à l'heure au DS1307 (une seule fois)
    InitLCD();                                     // initialisation du LCD

    /*** boucle infinie ***/
    while(1)
    {
        Lecture_Heure_Horodateur(tableau_lecture_heure); // on lit l'heure dans le DS1307
        Aff_LCD_Date_Heure(tableau_lecture_heure);       // on l'affiche sur le LCD
        // Aff_LCD_Date_Heure(tableau_mise_a_heure);
        // ATTENTION pour commencer affiche la mise à l'heure!!!
        // à supprimer par la suite
        DelayMs(500); // attente de 500 ms avant la prochaine lecture
    }
}

/************************************************************************
; S/P Mise_a_Heure_Horodateur
; fonction : réalise la mise à l'heure de l'horodateur par la liaison I2C
; Appel : le pointeur du tableau de mise à l'heure (7 valeurs) est passé en paramètre
; Retour : rien
;************************************************************************/
void Mise_a_Heure_Horodateur(unsigned char *tableau)
{
    unsigned char i; // compteur pour la boucle

    I2C_Start();               // condition START
    I2C_SendByteToSlave(0xD0); // adresse du DS1307 (1101000) + bit R/W = 0 (écriture)
    I2C_TestAckFromSlave();    // on attend l'ACK du DS1307
    I2C_SendByteToSlave(0x00); // adresse du 1er registre à écrire : 00h (secondes)
    I2C_TestAckFromSlave();    // on attend l'ACK du DS1307

    for(i = 0; i < 7; i++) // on envoie les 7 octets : secondes, minutes, heures, jour semaine, date, mois, année
    {
        I2C_SendByteToSlave(tableau[i]); // envoi de l'octet n° i (le pointeur du DS1307 s'incrémente tout seul)
        I2C_TestAckFromSlave();          // on attend l'ACK du DS1307
    }

    I2C_SendByteToSlave(0x80); // 8ème octet : va dans le registre CONTROL (07h), règle SQW/OUT
    I2C_TestAckFromSlave();    // on attend l'ACK du DS1307
    I2C_Stop();                // condition STOP : fin de la trame
}

/************************************************************************
; S/P Lecture_Heure_Horodateur
; fonction : réalise la lecture de l'horodateur par la liaison I2C
; Appel : le pointeur du tableau de lecture de l'heure (7 valeurs) est passé en paramètre
; Retour : le tableau contient les secondes, minutes, heures,
;          jour de la semaine, jour du mois, mois, année
;************************************************************************/
void Lecture_Heure_Horodateur(unsigned char *tableau)
{
    unsigned char i; // compteur pour la boucle

    I2C_Start();               // condition START
    I2C_SendByteToSlave(0xD0); // adresse du DS1307 + bit W : on commence par écrire
    I2C_TestAckFromSlave();    // on attend l'ACK du DS1307
    I2C_SendByteToSlave(0x00); // on place le pointeur du DS1307 sur le registre 00h (secondes)
    I2C_TestAckFromSlave();    // on attend l'ACK du DS1307

    I2C_ReStart();             // condition RESTART : on change de sens sans libérer le bus
    I2C_SendByteToSlave(0xD1); // adresse du DS1307 + bit R/W = 1 (lecture)
    I2C_TestAckFromSlave();    // on attend l'ACK du DS1307

    for(i = 0; i < 6; i++) // les 6 premiers octets : secondes à mois
    {
        tableau[i] = I2C_ReadByteFromSlave(); // on lit l'octet envoyé par le DS1307
        I2C_SendAckToSlave();                 // ACK : on en veut encore
    }

    tableau[6] = I2C_ReadByteFromSlave(); // dernier octet : l'année
    I2C_SendNAckToSlave();                // NACK : c'est le dernier, le DS1307 doit s'arrêter
    I2C_Stop();                           // condition STOP : fin de la trame
}

/************************************************************************
; S/P Aff_LCD_Date_Heure
; fonction : réalise l'affichage de la date et l'heure sur le LCD
; Appel : le pointeur du tableau de lecture de l'heure (7 valeurs) est passé en paramètre
; Retour : rien
;************************************************************************/
void Aff_LCD_Date_Heure(unsigned char *tableau)
{
    unsigned char Sec, Min, Heure, JSem, Jour, Mois, Annee; // une variable par valeur (toutes en BCD)

    Sec   = tableau[0]; // secondes
    Min   = tableau[1]; // minutes
    Heure = tableau[2]; // heures
    JSem  = tableau[3]; // jour de la semaine (1 à 7)
    Jour  = tableau[4]; // jour du mois
    Mois  = tableau[5]; // mois
    Annee = tableau[6]; // année (2 chiffres)

    ClearLCDScreen();          // on efface l'écran et le curseur revient en haut à gauche
    lcd_aff_JourSemaine(JSem); // ligne 1 : jour de la semaine (ex: Lun )
    lcd_aff_bcd_2digits(Jour); // jour du mois
    WriteDataToLCD('/');       // séparateur
    lcd_aff_bcd_2digits(Mois); // mois
    WriteDataToLCD('/');       // séparateur
    lcd_aff_bcd_2digits(Annee);// année

    GotoLine2ToLCD(0);          // curseur au début de la ligne 2
    lcd_aff_bcd_2digits(Heure); // heures
    WriteDataToLCD(':');        // séparateur
    lcd_aff_bcd_2digits(Min);   // minutes
    WriteDataToLCD(':');        // séparateur
    lcd_aff_bcd_2digits(Sec);   // secondes
}

/************************************************************************
; S/P lcd_aff_bcd_2digits
; fonction : affiche une valeur BCD 2 digits (0 à 99) sur le LCD
; Appel : la valeur BCD 2 digits val est passée en paramètre
; Retour : la fonction ne renvoie rien
*************************************************************************/
void lcd_aff_bcd_2digits(char val)
{
    unsigned char c;          // variable pour un chiffre
    c = (val >> 4) & 0x0F;    // on garde le quartet de poids fort (les dizaines)
    WriteDataToLCD(c + 0x30); // +0x30 pour obtenir le code ASCII du chiffre, puis affichage
    c = val & 0x0F;           // on garde le quartet de poids faible (les unités)
    WriteDataToLCD(c + 0x30); // code ASCII puis affichage
}

/************************************************************************
; S/P lcd_aff_JourSemaine
; fonction : affiche sur le LCD le jour de la semaine (Lundi, mardi, ...)
; Appel : la valeur BCD 2 digits du jour de la semaine est passée en paramètre
; Retour : la fonction ne renvoie rien
*************************************************************************/
void lcd_aff_JourSemaine(char JSem)
{
    switch(JSem) // selon la valeur du jour (BCD de 1 à 7 = même valeur qu'en binaire)
    {
        case 1:  WriteStringConstToLCD((const unsigned char *)"Lun "); break; // lundi
        case 2:  WriteStringConstToLCD((const unsigned char *)"Mar "); break; // mardi
        case 3:  WriteStringConstToLCD((const unsigned char *)"Mer "); break; // mercredi
        case 4:  WriteStringConstToLCD((const unsigned char *)"Jeu "); break; // jeudi
        case 5:  WriteStringConstToLCD((const unsigned char *)"Ven "); break; // vendredi
        case 6:  WriteStringConstToLCD((const unsigned char *)"Sam "); break; // samedi
        case 7:  WriteStringConstToLCD((const unsigned char *)"Dim "); break; // dimanche
        default: WriteStringConstToLCD((const unsigned char *)"??? "); break; // valeur anormale
    }
}

void DelayMs(unsigned int N)
{
    unsigned int i; // compteur
    for(i = 0; i < N; i++) __delay_ms(1); // on répète une attente de 1 ms, N fois
}