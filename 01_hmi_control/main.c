/**********************************************************************
* Programme réalisant:
* Gestion d'animations lumineuses sur 6 LEDs (PORT B) avec
* vitesse variable contrôlée par un potentiomètre (ADC).
* Le choix de l'animation se fait via boutons poussoirs ou clavier.
* Un compteur d'étapes est affiché sur 3 afficheurs 7 segments.
* La base de temps est gérée par le TIMER0 (10ms).
***********************************************************************
*    Nom de fichier:     main.c
*    Date:          15/01/2026
*    Version:       1
*    Auteurs:  PHUNG Huu Quoc Huy & Rouchouse Guillaume & Philippot Amaury
*    Etablissement:      INSA CENTRE VAL DE LOIRE
*    Année d'étude:      3ème année GSI
*    Groupe TP: 1
***********************************************************************
* Fichiers requis:   pic18f4520.h    = definition des registres
* animations.h    = fonctions de gestion des motifs LED
* timer.h         = fonctions de gestion du TIMER0 (10ms)
* ADC.h           = fonctions de conversion Analogique/Numérique
* clavier.h       = fonctions de lecture du clavier matriciel
* 7_segments.h    = fonctions d'affichage multiplexé
***********************************************************************
*    Cablages et notes:			
* PORTB (RB0-RB5) relié à LEDs (Anode)
* PORTE (RE0, RE1) relié à Boutons Poussoirs (Navigation)
* PORTA (RA0)     relié à Potentiomètre (Entrée Analogique)
* PORTD (RD0-RD7) relié à Segments des afficheurs (a-g, dp)
* PORTA (RA1-RA3) relié à Transistors de sélection (DIS1-DIS3)
* PORTC           relié à Clavier matriciel
***********************************************************************/

/*Configuration des bits systemes*/
#pragma config WDT = OFF, OSC = HS, MCLRE = ON, LVP = OFF
/*Definition du fichier header contenant les caractéristiques du microcontroleur*/
#include <xc.h>     // équivalent à inclure "pic18f4520.h"
/* autres fichiers nécessaires */
#include "animations.h"
#include "timer.h"
// Définition pour la temporisation logicielle (si utilisée hors Timer0)
#define TEMPORISATION_LED 1560      
#include "ADC.h"
#include "clavier.h"
#include "7_segments.h"

/* déclaration des prototypes de fonctions (à modifier) */
void TempoCentiemeDeSeconde(unsigned int NbCentiemeSeconde);
/************************************************************************
;   Explication de la fonction:     
;       Génère une temporisation bloquante (boucle for) en centièmes 
;       de seconde. Cette fonction est une alternative logicielle au Timer.
;       
;   Appel:      NbCentiemeSeconde (durée souhaitée)
;   Retour:     Rien
*************************************************************************/
void TempoCentiemeDeSeconde(unsigned int NbCentiemeSeconde)	// Génère une temporisation en centièmes de seconde
{
    unsigned int j;
    unsigned int k;
    // Boucle externe pour le nombre de centièmes
    for (k=0;k<NbCentiemeSeconde;k++)
    {
        // Boucle interne pour calibrer la durée
        for (j=0;j<TEMPORISATION_LED;j++);          
    }
}

/******* PROGRAMME PRINCIPAL *******/
void main(void){  
    unsigned char etat_LED = 1;    // État actuel des LEDs (Bitmask)
    unsigned char num_animation = 0;              // Numéro de l'animation courante
    
    // Variable int pour stocker la durée du délai (nombre de cycles de 10ms)
    unsigned int vitesse; 
    
    unsigned int compteur = 0;     // Compteur d'étapes d'animation (0-999)
    static unsigned char num_animation_precedent=0;       // Mémoire pour détecter le changement

    /* Initialisation des périphériques */
    init_ADC();   
    init_animations();
    init_timer();
    init_clavier(); 
    init_7Segments();

    
    while (1){
        /* 1. Acquisition de la vitesse via le potentiomètre */
        // Lecture de la valeur ADC (résultat sur 8 bits : 0 à 255)
        unsigned int adc_val = acquisition_ADC(); 
        
        /* 2. Calcul du délai entre chaque mouvement de LED */
        // La base de temps est de 10ms (Timer0).
        // - Si adc_val = 0   -> vitesse = 1   -> Délai = 1 * 10ms = 10ms (Très Rapide)
        // - Si adc_val = 255 -> vitesse = 256 -> Délai = 256 * 10ms = 2.56s (Lent)
        vitesse = 1 + adc_val; 
        
        
        /* 3. Boucle d'attente (Delay) basée sur le Timer0 */
        // On répète l'attente de 10ms 'vitesse' fois.
        for(unsigned int i = 0; i < vitesse; i++){
            // Attente de la fin du comptage du Timer0 (Durée précise de 10ms)
            // (La fonction attend que TMR0L atteigne 156)
            WaitForTimer0_10ms();
            
            // Rafraîchissement de l'affichage 7 segments (Multiplexage)
            // Doit être fait régulièrement pour la persistance rétinienne
            affichage_7Segments(compteur); 
            
            // Vérification des entrées (Boutons/Clavier) à chaque cycle de 10ms
            // Cela rend le système réactif même si la vitesse est lente.
            num_animation_precedent = num_animation;
            num_animation = changement_num_animation(num_animation);
            
            // Si l'utilisateur change d'animation, on sort immédiatement de la boucle d'attente
            if(num_animation_precedent != num_animation){
                compteur = 0;  // Réinitialisation du compteur pour la nouvelle animation
                break;                  // Sortie de la boucle 'for'
            
            }

        }
        
        /* 4. Gestion du compteur */
        // On incrémente seulement si l'animation n'a pas changé
        if (num_animation == num_animation_precedent) {
             compteur++;
             if(compteur > 999) compteur = 0;
        }

        /* 5. Mise à jour des LEDs */
        // Calcul du nouvel état des LEDs selon l'animation choisie
        etat_LED = Calcul_LED_animation(num_animation, etat_LED);
        // Envoi sur le Port B
        LATB = etat_LED;
    }
}




                                                                  