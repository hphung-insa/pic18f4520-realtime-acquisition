/**********************************************************************
*   Bibliothèques des fonctions gérant les animations 
***********************************************************************
*    Fichiers requis:   animations.h
***********************************************************************
*    Cablages et notes:		
* - LEDs d'animation : PORTB (RB0 à RB5) (RB6 et RB7 ne doivent pas être modifiées)
* - Bouton SW1 (Suivant)   : RE0 (Incrémente l'animation)
* - Bouton SW2 (Précédent) : RE1 (Décrémente l'animation)
* - Clavier Matriciel      : PORTC
***********************************************************************/
#include "animations.h"


#define NUM_ANIM_MAX 

/**********************************************************************************************************
* Explication de la fonction : prépositionnement et initialisation des E/S liées aux LEDs et BPs
;		Initialise les ports d'Entrées/Sorties (E/S) du microcontrôleur:
;		- Configure RE0 et RE1 en ENTRÉE (pour les boutons poussoirs).
;       - Initialise les LEDs à l'état éteint (0) sans modifier RB6/RB7.
;		- Configure RB0 à RB5 en SORTIE (pour les LEDs d'animation).								
* Argument : 	Aucun
* Retour : 		Aucun
************************************************************************************************************/
void init_animations(void)
{
    TRISE |= 0b00000011; // Configure les broches RE0 et RE1 en entrée (pour les boutons poussoirs)
	LATB &= 0b11000000;  // Initialise les sorties à 0 (éteint les LEDs) sans modifier RB6 et RB7
	TRISB &= 0b11000000; // Configure les broches RB0 à RB5 en sortie (pour commander les LEDs)
}



/************************************************************************
;	explication de la fonction:		
;		Gère les boutons poussoirs SW1 et SW2.
;		- Si SW1 est appuyé : Incrémente l'animation (1 -> 6, boucle vers 1).
;		- Si SW2 est appuyé : Décrémente l'animation (6 -> 1, boucle vers 6).
;		
;	Appel:		num_animation (Le numéro de l'animation actuelle)
;	Retour:		num_animation (Le numéro mis à jour après appui)
*************************************************************************/
TypeAnimation gestion_bouton(TypeAnimation num_animation)
{
    // Variables statiques pour mémoriser l'état précédent des boutons (Détection de front)
    static unsigned char EtatSW1Precedent = RELACHE;
    static unsigned char EtatSW2Precedent = RELACHE;

    // --- GESTION DU BOUTON SW1 (SUIVANT) ---
    // On teste si le bouton est APPUYÉ maintenant ET s'il était RELÂCHÉ avant
    if((SW1 == APPUYE) && (EtatSW1Precedent == RELACHE))
    {
        if(num_animation < ALTERNANCE)
        {
            num_animation++;    // Incrémente si on n'est pas à la dernière animation
        }
        else
        {
            num_animation = CHENILLARD_D;  // Boucle : retourne à la première animation
        }
    }
    EtatSW1Precedent = SW1; // Mise à jour de l'état précédent pour le prochain appel
    
    // --- GESTION DU BOUTON SW2 (PRÉCÉDENT) ---
    if((SW2 == APPUYE) && (EtatSW2Precedent == RELACHE))
    {
        if(num_animation > CHENILLARD_D)
        {
            num_animation--;    // Décrémente si on n'est pas à la première animation
        }
        else
        {
            num_animation = ALTERNANCE;  // Boucle : va à la dernière animation
        }
    }
    EtatSW2Precedent = SW2; // Mise à jour de l'état précédent
    
    return num_animation;
}

/************************************************************************
;	explication de la fonction:			
;		Gère la sélection directe de l'animation via le clavier matriciel.
;		Scanne les colonnes et lit la touche appuyée.
;		Si une touche de '1' à '6' est pressée, l'animation change immédiatement.
;		
;	Appel:		num_animation (Le numéro de l'animation actuelle)
;	Retour:		num_animation (Le nouveau numéro si une touche est pressée)
*************************************************************************/
TypeAnimation gestion_clavier(TypeAnimation num_animation)
{
    static char num_col = 0;
    unsigned char key;

    // Scanne la colonne suivante du clavier matriciel
    num_col = ChangeColonneClavier(num_col);
    
    // Récupère la valeur de la touche appuyée (si il y en a une)
    key = GetClavier(num_col);

    // Vérifie si la touche est comprise entre 1 et 6
    if(key >= CHENILLARD_D && key <= ALTERNANCE)
    {
        num_animation = (TypeAnimation)key; // Mise à jour directe de l'animation
                                            // Convertit l'entier (key) en type énuméré (TypeAnimation)
    }
    
    return num_animation;
}

/************************************************************************
;	explication de la fonction:		
;		Fonction centrale de gestion des entrées utilisateur.
;		Appelle successivement la gestion des boutons et du clavier
;		pour déterminer si le numéro d'animation doit changer.
;		
;	Appel:		num_animation (Le numéro de l'animation actuelle)
;	Retour:		num_animation (Le numéro final après vérification des entrées)
*************************************************************************/
TypeAnimation changement_num_animation(TypeAnimation num_animation)
{
    // Vérification des boutons poussoirs (RE0/RE1)
    num_animation = gestion_bouton(num_animation);
    
    // Vérification du clavier matriciel
    num_animation = gestion_clavier(num_animation);
    
    return num_animation;
}

/************************************************************************
;	explication de la fonction:			
;		Sélectionne et exécute la fonction d'animation spécifique 
;		(Chenillard, Vague, Alternance,...) selon la valeur de num_animation.
;		Met à jour l'état des LEDs pour l'étape suivante.
;		
;	Appel:		num_animation (Choix de l'effet), etat_LED (Motif actuel)
;	Retour:		etat_LED (Nouveau motif calculé)
*************************************************************************/
unsigned char Calcul_LED_animation(unsigned char num_animation, unsigned char etat_LED)
{
    if(num_animation == CHENILLARD_D)
    {
        etat_LED = chenillardD(etat_LED); // Animation 1 : Chenillard Droite
    }
    else if(num_animation == CHENILLARD_G)
    {
        etat_LED = chenillardG(etat_LED); // Animation 2 : Chenillard Gauche
    }
    else if(num_animation == VAGUE_G)
    {
        etat_LED = vagueG(etat_LED);      // Animation 3 : Vague Gauche
    }
    else if(num_animation == VAGUE_D)
    {
        etat_LED = vagueD(etat_LED);      // Animation 4 : Vague Droite
    }
    else if(num_animation == CLIGNOTEMENT)
    {
        etat_LED = clignotement(etat_LED); // Animation 5 : Clignotement total
    }
    else
    {
        etat_LED = alternance(etat_LED);   // Animation 6 (Défaut) : Alternance paire/impaire
    }

    return etat_LED;
}

/************************************************************************
;	explication de la fonction:		
;		Gère l'animation "Chenillard Gauche".
;		Déplace la LED allumée vers le bit de poids faible (Division par 2).
;		Si la valeur atteint 1 (Bit 0), elle boucle à 32 (Bit 5).
;	Appel:		etat_LED (L'état actuel des LEDs)
;	Retour:		etat_LED (Le nouvel état calculé)
*************************************************************************/
unsigned char chenillardG(unsigned char etat_LED)
{
    // Si on est arrivé au bout (Bit 0 = 00000001), on boucle au début (Bit 5 = 00100000)
    // Note : 32 décimal = 0x20 hexadécimal
    if(etat_LED <= 1)
    {
        etat_LED = 32; 
    }
    else 
    {
        // Décalage vers la droite (équivalent à >> 1)
        etat_LED = etat_LED / 2; 
    }
    
    return etat_LED;
}

/************************************************************************
;	Explication de la fonction:		
;		Gère l'animation "Chenillard Droite" (Défilement de RB0 vers RB5).
;		Cette fonction déplace la LED allumée vers le bit de poids fort 
;		(vers la gauche) en multipliant la valeur par 2.
;		Séquence : 1 -> 2 -> 4 -> 8 -> 16 -> 32 -> 1 ...
;		
;	Appel:		etat_LED (L'état actuel des LEDs sur le port B)
;	Retour:		etat_LED (Le nouvel état calculé pour le prochain cycle)
*************************************************************************/
unsigned char chenillardD(unsigned char etat_LED)
{
    // Si on dépasse le Bit 5 (31 décimal), on revient au Bit 0 (1)
    if(etat_LED > 31)
    {
        etat_LED = 1;
    }
    // Si aucune LED n'est allumée (valeur 0), on force l'allumage de la 1ère LED
    // pour éviter que l'animation ne disparaisse.
    else if(etat_LED <1)
    {
        etat_LED = 1; // Initialisation de sécurité à RB0
    }
    else 
    {
        // Décalage vers la gauche (équivalent à << 1)
        etat_LED = etat_LED * 2;
    }

    return etat_LED;
}

/************************************************************************
;	explication de la fonction:		
;		Gère l'animation "Vague Gauche" (Remplissage progressif).
;		Remplit la barre de LEDs en décalant vers la gauche et en ajoutant 1.
;		Si la barre est pleine (>62), tout s'éteint (0).
;		
;	Appel:		etat_LED (L'état actuel des LEDs)
;	Retour:		etat_LED (Le nouvel état calculé)
*************************************************************************/
unsigned char vagueG(unsigned char etat_LED)
{
    // Si toutes les 6 LEDs sont allumées (> 62 soit 111110), on éteint tout
    // 63 = 0b00111111
    if(etat_LED >= 63)
    {
        etat_LED = 0;
    }
    else 
    {
        // Décalage à gauche (*2) et allumage du bit 0 (+1)
        // Ex: 001 -> 011 -> 111
        etat_LED = (etat_LED * 2) + 1;
    }

    return etat_LED;
}

/************************************************************************
;	explication de la fonction:		
;		Gère l'animation "Vague Droite" (Remplissage inverse).
;		Remplit la barre de LEDs en décalant vers la droite et en ajoutant 32 (Bit 5).
;		Si la barre est pleine (63), tout s'éteint (0).
;		
;	Appel:		etat_LED (L'état actuel des LEDs)
;	Retour:		etat_LED (Le nouvel état calculé)
*************************************************************************/
unsigned char vagueD(unsigned char etat_LED)
{
    // Si toutes les 6 LEDs sont allumées (63), on éteint tout
    if(etat_LED == 63)
    {
        etat_LED = 0;
    }
    else 
    {
        // Décalage à droite (/2) et allumage du bit 5 (+32)
        // Ex: 100 -> 110 -> 111
        etat_LED = 32 + (etat_LED / 2);
    }

    return etat_LED;
}


/************************************************************************
;	explication de la fonction:		
;		Gère l'animation "Alternance".
;		Alterne l'allumage entre les LEDs paires (bits 0,2,4) et impaires (bits 1,3,5).
;		Bascule entre 0x15 (00010101) et 0x2A (00101010).
;		
;	Appel:		etat_LED (L'état actuel des LEDs)
;	Retour:		etat_LED (Le nouvel état inversé)
*************************************************************************/
unsigned char alternance(unsigned char etat_LED)
{
    if(etat_LED == 0b00010101)
    {
        etat_LED = 0b00101010; // Passe aux LEDs paires
    }
    else 
    {
        etat_LED = 0b00010101; // Passe aux LEDs impaires
    }
    return etat_LED;
}
/************************************************************************
;	explication de la fonction:		
;		Gère l'animation "Clignotement".
;		Fait clignoter l'ensemble des 6 LEDs.
;		Bascule entre tout allumé (0x3F) et tout éteint (0x00).
;		
;	Appel:		etat_LED (L'état actuel des LEDs)
;	Retour:		etat_LED (Le nouvel état ON ou OFF)
*************************************************************************/
unsigned char clignotement(unsigned char etat_LED)
{
    // Si les LEDs sont allumées (0x3F = 00111111)
    if(etat_LED == 0b00111111)
    {
        etat_LED = 0b00000000; // On éteint tout
    }
    else 
    {
        etat_LED = 0b00111111; // On allume tout
    }

    return etat_LED;
}