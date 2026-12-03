/*************************************************************************
fichier SPI.C
des S/P pour communiquer par la liaison SPI
ATTENTION! modifier le câblage du /CS de l'esclave dans spi_init
**************************************************************************/

/* fichiers à inclure */
#include <xc.h>
#include "spi.h"

/************************************************************************
; void spi_init(void)
; fonction : initialise la liaison SPI en mode maître
; Argument : aucun paramètre
; Retour : la fonction ne renvoie rien
*************************************************************************/
void spi_init(void)
{
    // définition des E/S des broches SPI prédéfinies SCK, SDO, SDI
    TRISCbits.TRISC3 = 0; /* SCK en sortie */
    TRISCbits.TRISC4 = 1; /* SDI en entrée */
    TRISCbits.TRISC5 = 0; /* SDO en sortie */

    // A MODIFIER SUIVANT CABLAGE
    // définir ici la(les) sortie(s) /CS de(s) l'esclave(s)
    ADCON1 = ADCON1 | 0b00001111; /* Port A et E en numérique */
    TRISEbits.TRISE0 = 0;         /* RE0 = /CS du MCP3204 en sortie */
    LATEbits.LATE0 = 1;           /* /CS = 1 */

    // Configuration de la SPI
    SSPSTAT = 0b01000000; /* SMP=0 (lecture au milieu), CKE=1 (envoi sur front descendant) */
    SSPCON1 = 0b00100000; /* SSPEN=1 (SPI activée), CKP=0 (horloge à 0 au repos), maître Fosc/4 = 2 MHz */
}

/************************************************************************
; unsigned char echangeSPI(unsigned char data)
; fonction : échange d'un octet par la liaison SPI en mode maître
; Argument : on passe en paramètre l'octet à envoyer
; Retour : on récupère l'octet reçu
*************************************************************************/
unsigned char echangeSPI(unsigned char data)
{
    SSPBUF = data;             /* on écrit l'octet : la transmission démarre */
    while(SSPSTATbits.BF == 0); /* on attend la fin de l'échange (buffer plein) */
    return SSPBUF;             /* on lit et on renvoie l'octet reçu */
}