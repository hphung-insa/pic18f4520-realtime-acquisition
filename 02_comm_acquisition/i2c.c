#include <xc.h>
#include "i2c.h"

/***********************************************************************
;***********************************************************************
; fonctions I2C pour XC8 MICROCHIP - mode maître uniquement
; les brochages sont à définir dans I2C.h
;***********************************************************************
;**********************************************************************/

/***********************************************************************
; void I2C_init(void)
; fonction : initialise le module MSSP en mode I2C maître
; Argument : rien
; Retour : rien
;**********************************************************************/
void I2C_init(void)
{
    SCL_DIR = I2C_INPUT;   // RC3 (SCL) en entrée : le module MSSP la contrôle ensuite
    SDA_DIR = I2C_INPUT;   // RC4 (SDA) en entrée : idem
    SSPCON1 &= 0xF0;       // on met à 0 les 4 bits SSPM3:SSPM0 (sans toucher aux autres)
    SSPCON1 |= 0b1000;     // SSPM = 1000 : mode I2C maître, horloge = FOSC/(4*(SSPADD+1))
    SSPCON1bits.SSPEN = 1; // on active le module MSSP (SDA et SCL pilotées par le module)
    SSPSTAT = 0b10000000;  // SMP = 1 : mode standard 100 kHz, CKE = 0
    SSPADD = 19;           // 8 MHz / (4*(19+1)) = 100 kHz
}

/***********************************************************************
; void I2C_WaitMSSP(void)
; fonction : attend la fin des différents envois (procédures) sur l'I2C
; (utilisé pour I2C_Start, I2C_Stop, I2C_SendByte, etc...)
; Argument : rien
; Retour : rien
;**********************************************************************/
void I2C_WaitMSSP(void)
{
    while(PIR1bits.SSPIF == 0); // on attend que le drapeau SSPIF passe à 1 (opération terminée)
    PIR1bits.SSPIF = 0;         // on remet le drapeau à 0 pour la prochaine opération
}

/***********************************************************************
; void I2C_Start(void)
; fonction : génère une condition de start sur la liaison I2C en mode maître
; (front descendant de SDA pendant que SCL est à l'état haut)
; Argument : rien
; Retour : rien
;**********************************************************************/
void I2C_Start(void)
{
    SSPCON2bits.SEN = 1; // SEN = 1 : le module génère la condition START
    I2C_WaitMSSP();      // on attend la fin du START
}

/***********************************************************************
; void I2C_Stop(void)
; fonction : génère une condition de stop sur la liaison I2C en mode maître
; (front montant de SDA pendant que SCL est à l'état haut)
; Argument : rien
; Retour : rien
;**********************************************************************/
void I2C_Stop(void)
{
    SSPCON2bits.PEN = 1; // PEN = 1 : le module génère la condition STOP
    I2C_WaitMSSP();      // on attend la fin du STOP
}

/***********************************************************************
; void I2C_ReStart(void)
; fonction : génère une condition de Restart sur la liaison I2C en mode maître
; Argument : rien
; Retour : rien
;**********************************************************************/
void I2C_ReStart(void)
{
    SSPCON2bits.RSEN = 1; // RSEN = 1 : le module génère la condition RESTART
    I2C_WaitMSSP();       // on attend la fin du RESTART
}

/***********************************************************************
; void I2C_SendAckToSlave(void)
; fonction : envoi d'un Acknowledge du maitre vers l'esclave sur l'I2C
; Argument : rien
; Retour : rien
;**********************************************************************/
void I2C_SendAckToSlave(void)
{
    SSPCON2bits.ACKDT = ACK; // ACKDT = 0 : le bit envoyé sera un ACK
    SSPCON2bits.ACKEN = 1;   // ACKEN = 1 : le module envoie le bit d'acquittement
    I2C_WaitMSSP();          // on attend la fin de l'envoi
}

/***********************************************************************
; void I2C_SendNAckToSlave(void)
; fonction : envoi d'un Not Acknowledge du maitre vers l'esclave sur l'I2C
; Argument : rien
; Retour : rien
;**********************************************************************/
void I2C_SendNAckToSlave(void)
{
    SSPCON2bits.ACKDT = NACK; // ACKDT = 1 : le bit envoyé sera un NACK
    SSPCON2bits.ACKEN = 1;    // ACKEN = 1 : le module envoie le bit d'acquittement
    I2C_WaitMSSP();           // on attend la fin de l'envoi
}

/***********************************************************************
; void I2C_TestAckFromSlave(void)
; fonction : Test de l'acknowledge de l'esclave vers le maitre sur l'I2C
; ATTENTION! boucle de rétention (infinie) ici si pas de réponse de l'esclave
; Argument : rien
; Retour : rien
;**********************************************************************/
void I2C_TestAckFromSlave(void)
{
    while(SSPCON2bits.ACKSTAT == 1); // ACKSTAT = 0 : l'esclave a répondu ACK ; = 1 : pas de réponse, on attend
}

/***********************************************************************
; void I2C_SendByteToSlave(unsigned char byte)
; fonction : envoi d'un octet du maitre vers l'esclave (mode write) de l'I2C
; Argument : l'octet à envoyer est passé en paramètre
; Retour : rien
;**********************************************************************/
void I2C_SendByteToSlave(unsigned char byte)
{
    SSPBUF = byte;  // écrire dans SSPBUF lance l'envoi des 8 bits (MSB en premier)
    I2C_WaitMSSP(); // on attend la fin de l'envoi (8 bits + bit d'ACK)
}

/***********************************************************************
; unsigned char I2C_ReadByteFromSlave(void)
; fonction : lecture d'un octet de l'esclave vers le maitre (mode read) de l'I2C
; Argument : rien
; Retour : l'octet lu est renvoyé
;**********************************************************************/
unsigned char I2C_ReadByteFromSlave(void)
{
    SSPCON2bits.RCEN = 1; // RCEN = 1 : le module passe en réception d'un octet
    I2C_WaitMSSP();       // on attend que les 8 bits soient reçus
    return SSPBUF;        // l'octet reçu est dans SSPBUF, on le renvoie
}