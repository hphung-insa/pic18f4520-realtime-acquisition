#ifndef H_ANIMATIONS

#define H_ANIMATIONS

#include "clavier.h"
#include <pic18f4520.h>

// Définir les broches 
#define SW1     PORTEbits.RE0   // Bouton "Suivant"
#define SW2     PORTEbits.RE1   // Bouton "Précédent"

// Logique des boutons (Pull-up : 0 = Appuyé, 1 = Relâché)
#define APPUYE  0
#define RELACHE 1


// Remplace les chiffres (1, 2, 3...) par des noms explicites.
typedef enum {
    CHENILLARD_D = 1,       // 1: Défilement vers la droite
    CHENILLARD_G,           // 2: Défilement vers la gauche
    VAGUE_G,                // 3: Remplissage vers la gauche
    VAGUE_D,                // 4: Remplissage vers la droite
    CLIGNOTEMENT,           // 5: Tout clignote
    ALTERNANCE              // 6: Pair / Impair
} TypeAnimation;

void init_animations(void);
TypeAnimation gestion_bouton(TypeAnimation num_animation);
TypeAnimation gestion_clavier(TypeAnimation num_animation);
TypeAnimation changement_num_animation(TypeAnimation num_animation);
unsigned char Calcul_LED_animation(unsigned char,unsigned char);
unsigned char chenillardG(unsigned char);
unsigned char chenillardD(unsigned char);
unsigned char vagueG(unsigned char);
unsigned char vagueD(unsigned char);
unsigned char alternance(unsigned char);
unsigned char clignotement(unsigned char);


#endif //H_ANIMATIONS