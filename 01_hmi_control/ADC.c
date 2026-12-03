/**********************************************************************
*   Bibliothèques des fonctions gérant l'ADC
***********************************************************************
*    Fichiers requis:   ADC.h
***********************************************************************
*    Cablages et notes:		décrire les connexions lié à l'ADC
* - RA0 (AN0) relié au Potentiomètre (Réglage de la vitesse)
* - Vref+ = Vdd (5V), Vref- = Vss (GND)

***********************************************************************/
#include "ADC.h"

/************************************************************************
;	explication de la fonction:		
;		Configure l'ADC pour une lecture sur 8 bits (unsigned char).
;		- Utilise la "Justification à Gauche" (Left Justified).
;		- Les 8 bits de poids fort sont stockés dans ADRESH.
;		
;	Appel:		Aucun
;	Retour:		Aucun
*************************************************************************/
void init_ADC(void)
{
   /* 1. Configuration de la broche */
    TRISAbits.TRISA0 = 1;   // RA0 configuree en entrée (pour le potentiometre)
   
   /* 2. Configuration des references de tension et des ports (ADCON1) */
    // Bit 5 (VCFG1) = 0 : Vref- = Vss (GND)
    // Bit 4 (VCFG0) = 0 : Vref+ = Vdd (5V)
    // Bits 3-0 (PCFG) = 1110 : AN0 en analogique, toutes les autres (AN1-AN12) en numérique
    ADCON1 =  0b00001110;     
 
   /* 3. Configuration du temps d'acquisition et de l'horloge (ADCON2) */
    // Bit 7 (ADFM) = 0 : Justification a gauche (Pour lecture 8 bits via ADRESH)
    // Bit 6        = 0 : Non utilise
    // Bits 5-3 (ACQT) = 101 : Temps d'acquisition = 12 TAD.
    //        (Cela assure que le condensateur interne a le temps de se charger completement.
    //         Le minimum requis est souvent autour de 2.4us, 12 TAD est une marge de securite).
    // Bits 2-0 (ADCS) = 010 : Horloge de conversion = Fosc/32.
    //        Calcul de Tad (Time Analog to Digital) :
    //        Si Fosc = 8 MHz (Quartz standard EasyPIC) :
    //        Tad = 32 / 8MHz = 4 us.
    //        La condition Datasheet est 0.7us < Tad < 25us.
    //        Ici 4 us > 0.7 us -> La configuration est valide et securisee.
    ADCON2 = 0b00101010;     
                              
   /* 4. Activation et selection du canal (ADCON0) */
    // Bits 5-2 (CHS) = 0000 : Selection du canal 0 (AN0)
    // Bit 1 (GO/DONE) = 0   : Pas de conversion en cours (Idle)
    // Bit 0 (ADON)    = 1   : Activation du module ADC (Enabled)                    
    ADCON0 = 0b00000001;     
                              
}

/************************************************************************
;	explication de la fonction:		
;		Lance la conversion et retourne les 8 bits de poids fort.
;		
;	Appel:		Aucun
;	Retour:		Valeur (unsigned char) : 0 à 255
*************************************************************************/
unsigned char acquisition_ADC(void)      //Depart conversion
{
    ADCON0bits.GO_DONE = 1;     // Lancer la conversion
    while(ADCON0bits.GO_DONE == 1)     // Attendre la fin
    {
    }
	return ADRESH;        // Lire seulement les 8 bits de poids fort (ADRESH)
}


