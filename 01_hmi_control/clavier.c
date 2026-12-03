/**********************************************************************
*   Bibliothèques des fonctions gérant le clavier matriciel
***********************************************************************
*    Fichiers requis:   clavier.h
***********************************************************************
*             Cablages et notes:			
* Colonnes (Sorties) :
*    RC0 relié à Colonne 1
*    RC1 relié à Colonne 2
*    RC2 relié à Colonne 3
*    RC3 relié à Colonne 4
* Lignes (Entrées) :
*    RC4 relié à Ligne 1
*    RC5 relié à Ligne 2
*    RC6 relié à Ligne 3
*    RC7 relié à Ligne 4
***********************************************************************/

#include "clavier.h"

/**********************************************************************************************************
* Explication de la fonction : prépositionnement et initialisation des E/S liées au clavier
*									
* Argument : 	Aucun
* Retour : 		Aucun
************************************************************************************************************/
void init_clavier(void)
{	
    LATC = LATC & 0b11110000;   // Initialise les sorties (Colonnes) à 0 tout en préservant les Lignes
    TRISC = 0b11110000;         // RC0-RC3 = 0 (Sorties pour les colonnes)
                                // RC4-RC7 = 1 (Entrées pour les lignes)
}

/***************************************************************************************************
* Explication de la fonction : Cette fonction permet de sélectionner la colonne suivante du clavier
* Argument : 	num_col = numéro courant de la colonne à tester (0 à 3)
* Retour : 		numéro suivant de la colonne à tester (0 à 3)
*****************************************************************************************************/
unsigned char ChangeColonneClavier(unsigned char num_col)
{							/************ à commenter ************/
	// On éteint toutes les colonnes (RC0-RC3 = 0) avant d'activer la suivante
    LATC  &=  0b11110000;		
	num_col++;
	if(num_col>4) num_col=0;   // Boucle de 0 à 3
 	switch(num_col)			// selon le numéro de la colonne à tester
	{
		case 0 :
			LATCbits.LATC0 = 1;	        // sélection de la colonne 0
			break;
		case 1 :				
			LATCbits.LATC1 = 1;			// sélection de la colonne 1
			break;
		case 2 :				
			LATCbits.LATC2 = 1;			// sélection de la colonne 2
			break;
		case 3 :				
			LATCbits.LATC3 = 1;			// sélection de la colonne 3
			break;
	}
	return num_col;
}

/**********************************************************************************************
* Explication de la fonction : Cette fonction permet de détecter une touche appuyée du clavier
* Argument : 	num_col = numéro de la colonne à tester (0 à 3)
* Retour : 		valeur de la touche appuyée: 	0x00 à 0X09 (touches 0 à 9)
*				+ 0xA à 0xD = 10 à 13 (touches A à D)	
*				+ 0xE = 14 (touche *) et  0xF = 15 (touche #)
*				0xFF (aucune touche appuyée)
***********************************************************************************************/
unsigned char GetClavier(unsigned char num_col)
{
	unsigned char EtatClavier;
	static unsigned char EtatClavierPrecedentColonne0 =0, 
						EtatClavierPrecedentColonne1 =0,
						EtatClavierPrecedentColonne2 =0, 
						EtatClavierPrecedentColonne3 =0;
								// variables static (gardées en mémoire après appel)
								// retenant l'état du clavier précédent pour chaque colonne
									
										/************* à compléter et commenter ***********/

	EtatClavier = PORTC>>4;			// Lecture du PORTC. On décale de 4 bits à droite (>>) pour ramener 
                                    // les bits RC4-RC7 (Lignes) vers les positions 0-3 (poids faible).
                                    // Cela facilite la comparaison dans les switch/case ci-dessous.
 	switch(num_col)							// selon la colonne testée
	{
		case 0 :                    // Gestion de la Colonne 0 (Touches: 1, 4, 7, *)
			if( EtatClavier == EtatClavierPrecedentColonne0 ) return 0xFF;  // Anti-rebond
			EtatClavierPrecedentColonne0 = EtatClavier;
		 	switch(EtatClavier)		// en fonction de l'état du clavier		
			{
				case 0b00000001 :   // si 1ere ligne appuyée, retourne la touche '1' appuyée
					return 1;				
				case 0b00000010 :   // si 2e ligne appuyée, retourne la touche '4' appuyée
					return 4;				
				case 0b00000100 :   // si 3e ligne appuyée, retourne la touche '7' appuyée
					return 7;				
				case 0b00001000 :   // si 4e ligne appuyée, retourne la touche '*' appuyée
					return 14;				
				default :           // retourne aucune touche appuyée
					return 0xFF;			
			}
		case 1 :                    // Gestion de la Colonne 1 (Touches: 2, 5, 8, 0)
            if( EtatClavier == EtatClavierPrecedentColonne1 ) return 0xFF;
			EtatClavierPrecedentColonne1 = EtatClavier;
		 	switch(EtatClavier)
            {        
                case 0b00000001 :   // si 1ere ligne appuyée, retourne la touche '2' appuyée
					return 2;				
				case 0b00000010 :   // si 2e ligne appuyée, retourne la touche '5' appuyée
					return 5;				
				case 0b00000100 :   // si 3e ligne appuyée, retourne la touche '8' appuyée
					return 8;				
				case 0b00001000 :   // si 4e ligne appuyée, retourne la touche '0' appuyée
					return 0;				
				default :           // retourne aucune touche appuyée
					return 0xFF;  
            }
		case 2 :                    // Gestion de la Colonne 2 (Touches: 3, 6, 9, #)
            if( EtatClavier == EtatClavierPrecedentColonne2 ) return 0xFF;
			EtatClavierPrecedentColonne2 = EtatClavier;
		 	switch(EtatClavier)
            {
                case 0b00000001 :   // si 1ere ligne appuyée, retourne la touche '3' appuyée
					return 3;				
				case 0b00000010 :   // si 2e ligne appuyée, retourne la touche '6' appuyée
					return 6;				
				case 0b00000100 :   // si 3e ligne appuyée, retourne la touche '9' appuyée
					return 9;				
				case 0b00001000 :   // si 4e ligne appuyée, retourne la touche '#' appuyée
					return 15;				
				default :           // retourne aucune touche appuyée
					return 0xFF;
            }
		case 3 :                   // Gestion de la Colonne 3 (Touches: A, B, C, D)
            if( EtatClavier == EtatClavierPrecedentColonne3 ) return 0xFF;
			EtatClavierPrecedentColonne3 = EtatClavier;
		 	switch(EtatClavier)
            {
                case 0b00000001 :  // si 1ere ligne appuyée, retourne la touche 'A' appuyée
					return 0xA;				
				case 0b00000010 :  // si 2e ligne appuyée, retourne la touche 'B' appuyée
					return 0xB;				
				case 0b00000100 :  // si 3e ligne appuyée, retourne la touche 'C' appuyée
					return 0xC;				
				case 0b00001000 :  // si 4e ligne appuyée, retourne la touche 'D' appuyée
					return 0xD;				
				default :          // retourne aucune touche appuyée
					return 0xFF;
            }
		default :
					return 0xFF;				
	}
}
