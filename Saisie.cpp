#include <cstdlib>
#include <iostream>
#include <sstream>
#include "Menu.h"
using namespace std;

string lireTexte(const string& message) {
    string s;
    do {
        cout << message << " : ";
        if (!getline(cin, s)) exit(0);   
    } while (s.empty());                 
    return s;
}

int lireEntier(const string& message, int min, int max) {
    while (true) {
        istringstream flux(lireTexte(message));
        int v;
        char reste;
        if (flux >> v && !(flux >> reste) && v >= min && v <= max) return v;
        cout << "Valeur invalide" << endl;
    }
}

double lireReel(const string& message, double min, double max) {
    while (true) {
        istringstream flux(lireTexte(message));
        double v;
        char reste;
        if (flux >> v && !(flux >> reste) && v >= min && v <= max) return v;
        cout << "Valeur invalide" << endl;
    }
}

bool confirmer(const string& message) {
    return lireTexte(message + " (o/n)") == "o";
}
