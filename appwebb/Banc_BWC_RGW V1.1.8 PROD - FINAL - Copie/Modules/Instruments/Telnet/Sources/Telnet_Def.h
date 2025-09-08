															
/* -------------------------------------------------------------------------*
 *	.FICHIERS INCLUS				                                        *
 * -------------------------------------------------------------------------*/

#include "windows.h"




#ifdef Telnet_C
#define GLOBAL 
#else
#define GLOBAL extern
#endif //RS232_C 



GLOBAL int __declspec(dllexport) __stdcall Telnet_CONF_EcrirePortByte(int hdlSession, int ecrire, short *errorOccurred, long *errorCode, char *errorMsg); 



GLOBAL int __declspec(dllexport) __stdcall Telnet_MEAS_EcritLitChaineHEXAparOctetTestStand(int hdlSession,char *sBufAEcrire, unsigned long ulNbOctetBufEcrire, char *sBufALire, unsigned long ulNbOctetBufALire, unsigned long *ulNbOctetBufLu, double dTimeout,short *errorOccurred, long *errorCode, char *errorMsg); 

GLOBAL int __declspec(dllexport) __stdcall Telnet_CONF_ASCIIenHEXA(char *pcChaineASCII,int iTailleChaineASCII, char *pcChaineHEXA, short *errorOccurred, long *errorCode, char *errorMsg); 
GLOBAL int __declspec(dllexport) __stdcall Telnet_CONF_HEXAenASCII(char *pcChaineHEXA,int iTailleChaineHEXA, char *pcChaineASCII, short *errorOccurred, long *errorCode, char *errorMsg); 



GLOBAL void __declspec(dllexport) __stdcall Telnet_MEAS_Tempo(double dSleep, short *errorOccurred, long *errorCode, char errorMsg[1024]);

GLOBAL void __declspec(dllexport) __stdcall Telnet_MEAS_Printf(char *sBuffer, short *errorOccurred, long *errorCode, char errorMsg[1024]); 

GLOBAL void __declspec(dllexport) __stdcall Telnet_MEAS_PrintfCom(char *sBuffer, short *errorOccurred, long *errorCode, char errorMsg[1024]);

GLOBAL int __declspec(dllexport) __stdcall  TelnetOpen (int *hdlSession,char *ipAdress,unsigned short RemotePort,unsigned short LocalPort, short *errorOccurred, long *errorCode, char *errorMsg) ;     
GLOBAL int __declspec(dllexport) __stdcall  TelnetClose (int hdlSession,short *errorOccurred, long *errorCode, char *errorMsg);
GLOBAL int __declspec(dllexport) __stdcall  Telnet_MEAS_LectureBufPattern(int hdlSession, char *sBuffer, unsigned long ulTailleBuffer, unsigned long *ulBufInfo, char sPatternCherche[1024], double dTimeout, short *errorOccurred, long *errorCode, char *errorMsg) ;
GLOBAL int __declspec(dllexport) __stdcall  Telnet_CONF_EcrirePort(int hdlSession,char *ecrire, unsigned long lngEcrire, short *errorOccurred, long *errorCode, char *errorMsg) ;

#undef Telnet_C
