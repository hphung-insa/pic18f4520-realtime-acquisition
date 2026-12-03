/**********************************************************************
*   Bibliothèques des fonctions gérant l'affichage 
*			sur les 3 afficheurs 7 segments DIS1, DIS2 et DIS3
***********************************************************************
*    Fichiers requis:   7_segments.h
***********************************************************************
*    Cablages et notes:		
* PORT D (RD0 - RD7) relié à Segments (a, b, c, d, e, f, g, dp)
* PORT A (RA1)       relié à Transistor de sélection DIS1 (LSD1)
* PORT A (RA2)       relié à Transistor de sélection DIS2 (LSD2)
* PORT A (RA3)       relié à Transistor de sélection DIS3 (LSD3)
* * ATTENTION : DIS0 (RA0) n'est pas utilisé pour ce projet.
* Affichage multiplexé sur DIS1, DIS2 et DIS3.
***********************************************************************/

#include "7_segments.h"

#define NB_DIGITS 3

/**********************************************************************************************************
* Explication de la fonction : prépositionnement et initialisation des E/S liées aux afficheurs 7 segments
*									
* Argument : 	Aucun
* Retour : 		Aucun
************************************************************************************************************/
void init_7Segments(void)
{
    LATD = LATD & 0b00000000;       // Mise du port D dans un état connu (LEDs éteints)
    
    TRISD = 0b00000000;             // Mise du port D en sortie
    
    ADCON1 = ADCON1 | 0b00001111;   // Port A,B,E tout en numérique
    
    LATA = LATA & 0b11110000;       // Mise de RA0 à RA3 dans un état connu (afficheurs éteints)
    
    TRISA = TRISA & 0b11110000;     // RA0 à RA3 en sortie
}

/**********************************************************************************************************
* Explication de la fonction : Cette fonction permet de convertir un chiffre BCD en code 7 segments
*									
* Argument : 	valeur BCD à convertir 
*				pour tout autre valeur aucun segment ne sera allumé
* Retour : 		code 7 segments correspondant
************************************************************************************************************/
unsigned char ConversionBCD7Segments( unsigned char val_bcd)
{											/******* à modifier et commenter   ****/
 	switch(val_bcd)			
	{
		case 0 : 
            return 0b00111111; // retourne le code 7 segment de "0"
        case 1 : 
            return 0b00000110; // retourne le code 7 segment de "1"
        case 2 : 
            return 0b01011011; // retourne le code 7 segment de "2"
        case 3 : 
            return 0b01001111; // retourne le code 7 segment de "3"
        case 4 : 
            return 0b01100110; // retourne le code 7 segment de "4"
        case 5 : 
            return 0b01101101; // retourne le code 7 segment de "5"
        case 6 : 
            return 0b01111101; // retourne le code 7 segment de "6"
        case 7 : 
            return 0b00000111; // retourne le code 7 segment de "7"
        case 8 : 
            return 0b01111111; // retourne le code 7 segment de "8"
        case 9 : 
            return 0b01101111; // retourne le code 7 segment de "9"
        case 10: 
            return 0b01110111; // retourne le code 7 segment de "A"
        case 11: 
            return 0b01111100; // retourne le code 7 segment de "B"
        case 12: 
            return 0b00111001; // retourne le code 7 segment de "C"
        case 13: 
            return 0b01011110; // retourne le code 7 segment de "D"
        case 14: 
            return 0b01000000; // retourne le code 7 segment de "*"
        case 15: 
            return 0b01011100; // retourne le code 7 segment de "#"
        default: 
            return 0b00000000; // retourne le code 7 segment nul
                               // (tous les segments éteints)		
	}
}

/********************************************************************************************
* Explication de la fonction : Cette fonction permet de convertir les N digits au format BCD
*								en N digits au format code 7 segments
* Argument : *Digits = adresse du tableau des N digits au format  BCD, 
*		 	*Digits7Segments = adresse du tableau des N digits au format code 7 segments,
* Retour : aucun (le tableau pointé par *Digits7Segments est modifié)
**********************************************************************************************/
void ConversionDigits7Segments( unsigned char * digits, unsigned char * digits7segments)
{
			unsigned char i;     // Déclaration de la variable d'index pour la boucle
    for (i = 0; i < 4; i++)      // Boucle pour parcourir chaque élément du tableau 
    { 
        digits7segments[i] = ConversionBCD7Segments(digits[i]);    // Appelle la fonction de conversion pour l'élément 'i' et sauvegarde le résultat dans le tableau de sortie
    }
}

/********************************************************************************************
* Explication de la fonction : Cette fonction permet de convertir une valeur de type char
*								en N digits au format BCD (valeur de 0 à 9)
* Argument : valeur = la valeur à convertir
*			*Digits = adresse du tableau des N digits au format  BCD
* Retour : aucun (le tableau pointé par *Digits est modifié)
**********************************************************************************************/
void conversion_Char2BCD(unsigned int valeur,unsigned char * Digits)      
{
    
    
    Digits[0] = valeur % 10;   // Extraction des unités 

    
    Digits[1] = (valeur / 10) % 10;   // Extraction des dizaines 

    
    Digits[2] = (valeur / 100) % 10;  // Extraction des centaines 
}

/**************************************************************************************************
* Explication de la fonction : permet d'afficher le code 7 segments sur l'afficheur sélectionné
* Argument : *digits7segments = adresse du tableau des 4 digits en code 7 Segments , 
*				num_aff = numéro de l'afficheur sélectionné (0 à 2)
* Retour : aucun
**************************************************************************************************/
void GestionAfficheur7Segments( unsigned char * digits7segments, unsigned char num_aff)
{													
	LATA &= 0b11110000;					// deselection de tous les afficheurs		
	LATD = digits7segments[num_aff];    // envoi du code 7 segments sur le port D
 	switch(num_aff)		// selon le numéro d'afficheur	
	{
		case 0 :
			
			LATAbits.LATA1 = 1;   // Cas des unités (Digits[0]) -> On affiche sur DIS1 (RA1)
            break ;
		case 1 :
				
			LATAbits.LATA2 = 1;   // Cas des dizaines (Digits[1]) -> On affiche sur DIS2 (RA2)
            break ;
		case 2 :
				
			LATAbits.LATA3 = 1;   // Cas des centaines (Digits[2]) -> On affiche sur DIS3 (RA3)
            break ;
        // On ne traite PAS le case 3 car il n'y a que 3 chiffres (000-999)
        // Et surtout, on ne touche PAS à LATA0 (DIS0)
		
	}
    
    
}


/**************************************************************************************************
* Explication de la fonction : gère le multiplexage pour afficher une valeur sur les 3 afficheurs
* Argument : valeur à afficher (0 à 999)
* Retour : aucun
**************************************************************************************************/
void affichage_7Segments(unsigned int valeur)      

{
    // Variable statique pour mémoriser quel afficheur est actif entre deux appels de la fonction
	static unsigned char num_afficheur=0;
	// Tableaux tampons pour stocker les chiffres décomposés et leurs codes 7 segments
    unsigned char Digits[NB_DIGITS]; 
	unsigned char Digits7Segments[NB_DIGITS];
    // Étape 1 : Découpage de la valeur entière en Unités, Dizaines, Centaines (Format BCD)
	conversion_Char2BCD(valeur,Digits);
    // Étape 2 : Conversion des chiffres BCD en masques binaires (a,b,c,d,e,f,g)
	ConversionDigits7Segments(Digits, Digits7Segments );
	// Étape 3 : Affichage physique (Multiplexage)
    // On envoie le code sur le PORT D et on active le transistor de l'afficheur courant (PORT A)
    GestionAfficheur7Segments( Digits7Segments,  num_afficheur);
	// Étape 4 : Préparation pour le prochain appel
    // On incrémente pour passer à l'afficheur suivant (Rotation : Unités -> Dizaines -> Centaines)
    num_afficheur++;
    // Si on dépasse le nombre d'afficheurs (3), on revient au premier (0)
	if(num_afficheur>=NB_DIGITS)
		num_afficheur=0;
}



