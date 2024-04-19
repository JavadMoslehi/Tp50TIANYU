#ifndef __LIBCOMPRS_H__
#define __LIBCOMPRS_H__

extern int Lib_Compres(char*         dest, 
      unsigned int* destLen,
      char*         source, 
      unsigned int  sourceLen,
      int           blockSize100k, 
      int           verbosity, 
      int           workFactor );

extern int Lib_UnCompres( char*         dest, 
   unsigned int* destLen,
   char*         source, 
   unsigned int  sourceLen,
   int           small,
   int           verbosity );






#endif
