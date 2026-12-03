/*
 * SDA (data) and SCL (clock) bits
 * Special note!!!
 * Définir ici les broches du PIC correspondant à SCL et SDA
 */

/* module I2C utilise le PORT C */
#define SCL       LATCbits.LATC3   /* horloge sur RC3 (broche 18) */
#define SCL_DIR   TRISCbits.TRISC3
#define SDA       PORTCbits.RC4    /* donnée sur RC4 (broche 23) */
#define SDA_DIR   TRISCbits.TRISC4

#define I2C_INPUT  1    /* data direction input */
#define I2C_OUTPUT 0    /* data direction output */

#define I2C_READ   0x01 /* read bit used with address */
#define I2C_WRITE  0x00 /* write bit used with address */

#define ACK        0    /* 0 pour Acknowledge */
#define NACK       1    /* 1 pour Not Acknowledge */

extern void I2C_init(void);
extern void I2C_WaitMSSP(void);
extern void I2C_Start(void);
extern void I2C_Stop(void);
extern void I2C_ReStart(void);
extern void I2C_SendAckToSlave(void);
extern void I2C_SendNAckToSlave(void);
extern void I2C_TestAckFromSlave(void);
extern void I2C_SendByteToSlave(unsigned char byte);
extern unsigned char I2C_ReadByteFromSlave(void);