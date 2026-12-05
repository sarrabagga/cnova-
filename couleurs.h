#ifndef COULEURS_H
#define COULEURS_H
#define COULEURS 1
#if COULEURS == 1
    #define RESET   "\033[0m"  
    #define ROUGE   "\033[91m"
    #define VERT    "\033[92m"
    #define JAUNE   "\033[93m"
    #define BLEU    "\033[94m"
    #define CYAN    "\033[96m"
    #define GRIS    "\033[90m"
#else
    #define RESET   ""
    #define ROUGE   ""
    #define VERT    ""
    #define JAUNE   ""
    #define BLEU    ""
    #define CYAN    ""
    #define GRIS    ""
#endif
#endif
