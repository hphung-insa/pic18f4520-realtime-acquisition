/*
 *	fichier en-tête pour communication par liaison SPI
 *	Voir ficier spi.c 
 */

// déclaration des fonctions

/* initialise la liaison SPI */
extern void spi_init(void);
/* échange d'un octet par la liaison SPI en mode maître */
extern unsigned char echangeSPI(unsigned char data);



