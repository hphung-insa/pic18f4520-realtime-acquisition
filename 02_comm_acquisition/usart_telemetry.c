/************************ CARTOUCHE *******************************************
- Nom du fichier : TP_USART_Complet.c
- Microcontroleur : PIC18F4520
- Carte à utiliser : carte easyPIC + PC avec câble convertisseur USB-série TTL
  (simulation imprimante de ticket)
  Côté 18F4520        Côté PC (ou imprimante)
  Masse      relié à  Masse
  TX (RC6)   relié à  RX
  RX (RC7)   relié à  TX        (Version 4 : XON/XOFF)
  RC5        relié à  RTS/SBUSY (Version 3 : contrôle de flux matériel)
- Explication du programme : Regroupe les 4 étapes du TP USART (V1 à V4).
  Modifier la macro VERSION_TP ci-dessous (1, 2, 3 ou 4) pour choisir le mode.
- Date de création : 22/09/2026
- Dernière modification : 07/10/2026
- Auteurs : PHUNG Huu Quoc Huy, PHAN Nguyen Tuong Van, TOKPO Fawaz
- Groupe de TP : 3
******************************************************************************/

/* Choix de la version à compiler : 1, 2, 3 ou 4 */
#define VERSION_TP 4

/* Définition du fichier header contenant les caractéristiques du microcontroleur */
#include <pic18f4520.h>

/* Configuration des bits systèmes */
#pragma config WDT = OFF, OSC = HS, MCLRE = ON, LVP = OFF

/********************** déclarations prototypes des fonctions *********************/
void init_USART(void);
void SendChar_USART(unsigned char byte);
unsigned char CalcParityBitEven(unsigned char Byte);
void ParityEven8(unsigned char Byte);
void ParityOdd8(unsigned char Byte);
void SendString_USART(unsigned char * text);
void SendStringConst_USART(const unsigned char * text);
void TempoUneMilliSeconde(void);
void TempoNMilliSeconde(unsigned int N);

/************************************************************************
; void main(void)
; fonction : Programme principal
; Argument : aucun
; Retour : aucun
*************************************************************************/
void main(void)
{
    /*************** variables locales à main *****************/
#if VERSION_TP >= 2
    unsigned char text1[] = "Bonjour!\n";
    unsigned char text2[] = "Bienvenue à l'INSA!\n";
#endif

    /*************** initialisations *****************/
    T0CON = 0b11010010; // initialisation TIMER0 pour temporisation (ne pas commenter)
    init_USART();       // initialisation de l'USART

    /*** boucle infinie ***/
    while(1)
    {
#if VERSION_TP == 1
        SendChar_USART('k');    // Envoi du caractère 'k'
        TempoNMilliSeconde(5);  // Pause de 5 ms pour bien visualiser l'état de repos
#else
        SendStringConst_USART((const unsigned char *)"Bonjour!\n");
        SendStringConst_USART((const unsigned char *)"Bienvenue a l'INSA!\n");
#endif
    }
}

/************************************************************************
; void init_USART(void)
; fonction : initialise l'USART selon la version sélectionnée
; Argument : aucun
; Retour : aucun
*************************************************************************/
void init_USART(void)
{
#if VERSION_TP <= 2
    TRISC = TRISC | 0b11000000; // RC6 et RC7 en entrée pour l'USART
#else
    TRISC = TRISC | 0b11100000; // RC6, RC7 en entrée + RC5 en entrée (RTS / SBUSY)
#endif

    BAUDCON &= 0b11110111;      // Baud Rate Generator (BRG) en 8 bits

#if VERSION_TP == 1
    // V1 : 4800 bauds, 9 bits (8 bits + parité impaire), mode asynchrone, basse vitesse
    TXSTA = 0b01100000;         // TX9=1, TXEN=1, SYNC=0, BRGH=0
    RCSTA = 0b10000000;         // SPEN=1, RX9=0, CREN=0
    SPBRG = 25;                 // 4800 bauds
#elif VERSION_TP == 2 || VERSION_TP == 3
    // V2 & V3 : 9600 bauds, 8 bits sans parité, réception désactivée
    TXSTA = 0b00100000;         // TX9=0, TXEN=1, SYNC=0, BRGH=0
    RCSTA = 0b10000000;         // SPEN=1, RX9=0, CREN=0
    SPBRG = 12;                 // 9600 bauds
#elif VERSION_TP == 4
    // V4 : 9600 bauds, 8 bits sans parité, réception continue activée (XON/XOFF)
    TXSTA = 0b00100000;         // TX9=0, TXEN=1, SYNC=0, BRGH=0
    RCSTA = 0b10010000;         // SPEN=1, RX9=0, CREN=1
    SPBRG = 12;                 // 9600 bauds
#endif
}

/************************************************************************
; void SendChar_USART(unsigned char byte)
; fonction : envoie un caractère sur la ligne de transmission de l'USART
; Argument : le code ASCII du caractère est passé en paramètre
; Retour : aucun
*************************************************************************/
void SendChar_USART(unsigned char byte)
{
#if VERSION_TP == 1
    // ParityEven8(byte);       // à décommenter si format 8 bits + parité paire
    ParityOdd8(byte);           // format 8 bits + parité impaire
#elif VERSION_TP == 3
    while (PORTCbits.RC5 == 1); // attendre tant que le PC est occupé (RTS/SBUSY = 1)
#elif VERSION_TP == 4
    // Gestion d'erreur d'Overrun (OERR)
    if (RCSTAbits.OERR == 1)
    {
        RCSTAbits.CREN = 0;
        RCSTAbits.CREN = 1;
    }

    // Contrôle de flux logiciel XON / XOFF
    if (PIR1bits.RCIF == 1)
    {
        if (RCREG == 0x13)      // XOFF reçu ?
        {
            while (1)
            {
                if (RCSTAbits.OERR == 1)
                {
                    RCSTAbits.CREN = 0;
                    RCSTAbits.CREN = 1;
                }
                if (PIR1bits.RCIF == 1)
                {
                    if (RCREG == 0x11) // XON reçu ?
                    {
                        break;
                    }
                }
            }
        }
    }
#endif

    while (!PIR1bits.TXIF);     // attendre que le registre d'émission TXREG soit vide
    TXREG = byte;               // charger le caractère pour déclencher l'envoi matériel
}

/************************************************************************
; void SendString_USART(unsigned char * text)
; fonction : envoie une chaîne de caractères sur la ligne TX
*************************************************************************/
void SendString_USART(unsigned char * text)
{
    unsigned char i = 0;
    while (text[i] != '\0')
    {
        SendChar_USART(text[i]);
        i++;
    }
}

/************************************************************************
; void SendStringConst_USART(const unsigned char * text)
; fonction : envoie une chaîne de caractères constante sur la ligne TX
*************************************************************************/
void SendStringConst_USART(const unsigned char * text)
{
    unsigned char i = 0;
    while (text[i] != '\0')
    {
        SendChar_USART(text[i]);
        i++;
    }
}

/************************************************************************
; unsigned char CalcParityBitEven(unsigned char Byte)
; fonction : calcule le bit de parité paire d'un octet (résultat en bit 0)
*************************************************************************/
unsigned char CalcParityBitEven(unsigned char Byte)
{
    unsigned char ParityByte, Byte2;
    Byte2 = Byte;
    ParityByte = Byte;
    ParityByte = ParityByte >> 1;
    ParityByte = ParityByte ^ Byte2;
    Byte2 = ParityByte;
    ParityByte = ParityByte >> 2;
    ParityByte = ParityByte ^ Byte2;
    Byte2 = ParityByte >> 4;
    ParityByte = ParityByte ^ Byte2;
    return ParityByte;
}

/************************************************************************
; void ParityEven8(unsigned char Byte)
; fonction : place le bit de parité paire dans TX9D (9ème bit)
*************************************************************************/
void ParityEven8(unsigned char Byte)
{
    unsigned char ParityByte;
    ParityByte = CalcParityBitEven(Byte);
    TXSTAbits.TX9D = ParityByte;
}

/************************************************************************
; void ParityOdd8(unsigned char Byte)
; fonction : place le bit de parité impaire dans TX9D (9ème bit)
*************************************************************************/
void ParityOdd8(unsigned char Byte)
{
    unsigned char ParityByte;
    ParityByte = CalcParityBitEven(Byte);
    TXSTAbits.TX9D = ~ParityByte;
}

/************************************************************************
; void TempoUneMilliSeconde(void)
; fonction : réalise une temporisation de 1 ms via Timer 0
*************************************************************************/
void TempoUneMilliSeconde(void)
{
    TMR0L = 0;
    while (TMR0L < 250);
}

/************************************************************************
; void TempoNMilliSeconde(unsigned int N)
; fonction : réalise une temporisation de N ms
*************************************************************************/
void TempoNMilliSeconde(unsigned int N)
{
    unsigned int i;
    for (i = 0; i < N; i++) TempoUneMilliSeconde();
}