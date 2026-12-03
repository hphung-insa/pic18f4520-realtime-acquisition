/**********************************************************************
*   Bibliothèques des fonctions gérant le timer
***********************************************************************
*    Fichiers requis:   timer.h
***********************************************************************/
#include "timer.h"

/************************************************************************
;	explication de la fonction:		
;		Initialise le module Timer0.
;		Configuration : Mode 8 bits, Horloge interne (Fosc/4), Prescaler 1:128.
;		
;	Appel:		Aucun (void)
;	Retour:		Aucun (void)
*************************************************************************/
void init_timer(void)
{
    
    T0CON = 0b11000110;
    /*
       TMR0ON = 1  -> Timer0 activé (ON)
       T08BIT = 1  -> Mode 8 bits (compte de 0 à 255)
       T0CS   = 0  -> Source d'horloge interne (Fosc/4)
       T0SE   = 0  -> Transition low-to-high (non utilisé en mode interne)
       PSA    = 0  -> Prescaler (diviseur) activé
       T0PS   = 110 -> Valeur du prescaler 1:128
    */
    TMR0L = 0;                // Initialisation du compteur à 0
}


/************************************************************************
;	explication de la fonction:		
;       Génère une temporisation de 10ms en attendant que le compteur
;       TMR0L atteigne la valeur 156.
;		
;	Appel:		Aucun (void)
;	Retour:		Aucun (void)
*************************************************************************/
void WaitForTimer0_10ms(void)
{
    // On remet le compteur à 0 pour commencer le comptage
    TMR0L = 0;  
    
    // Boucle d'attente :
    // Avec Fosc=8MHz et Prescaler 1:128, chaque "tick" dure 64µs.
    // Pour 10ms (10000µs), il faut 10000 / 64 = 156 ticks.
    // Tant que TMR0L est inférieur à 156, on attend.
    while (TMR0L < 156)
    {
        // Ne rien faire, juste attendre
    }
    
    // Note: Une fois la boucle terminée, environ 10ms se sont écoulées.
     
}



