// Appgen.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include<fstream>
#include <string>
#include <sstream>
#include<vector>
#include <list>
#include<algorithm>
#include<functional>
#include <iterator>




#define PRINT_TAILLE_MAX 1024

using namespace std;

typedef struct Node Node;
typedef struct Config Config;

struct Config {
    string video_source;
    string mounts_points;
    string destination_port;
    string text_overlay;


};

void Remplace_tag(char* src, int nTaille, char* tagOld, char* newTag)
{

    char* ptrTag; 
    char* ptrValue = src;
    char chValueTemp[PRINT_TAILLE_MAX] = { '\0' };

    int lenTagold = strlen(tagOld);


    if (strlen(src) > PRINT_TAILLE_MAX)
        return;

    do {
        ptrTag = strstr(ptrValue, tagOld);
        strncat(chValueTemp, ptrValue, (ptrTag - ptrValue));
        strcat(chValueTemp, newTag);
        ptrValue = ptrTag + lenTagold;
    } while (ptrTag != NULL );
     
    if (src != ptrValue)
    {
        strcat(chValueTemp, ptrValue);
        if (strlen(chValueTemp) < nTaille)
            strcpy(src, chValueTemp);
        else
        {
            strncpy(src, chValueTemp, nTaille - 1);
            src[nTaille - 1] = '\0';
        }

    }
}


int main()
{
    std::cout << "Hello World!\n";
}

// Exécuter le programme : Ctrl+F5 ou menu Déboguer > Exécuter sans débogage
// Déboguer le programme : F5 ou menu Déboguer > Démarrer le débogage

// Astuces pour bien démarrer : 
//   1. Utilisez la fenêtre Explorateur de solutions pour ajouter des fichiers et les gérer.
//   2. Utilisez la fenêtre Team Explorer pour vous connecter au contrôle de code source.
//   3. Utilisez la fenêtre Sortie pour voir la sortie de la génération et d'autres messages.
//   4. Utilisez la fenêtre Liste d'erreurs pour voir les erreurs.
//   5. Accédez à Projet > Ajouter un nouvel élément pour créer des fichiers de code, ou à Projet > Ajouter un élément existant pour ajouter des fichiers de code existants au projet.
//   6. Pour rouvrir ce projet plus tard, accédez à Fichier > Ouvrir > Projet et sélectionnez le fichier .sln.
