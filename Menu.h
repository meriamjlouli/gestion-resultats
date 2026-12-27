#pragma once
#include "gestionresultats.hpp"

void menuPrincipal(GestionResultats& d);
void chargerDemo(GestionResultats& d);

// saisie
std::string lireTexte(const std::string& message);
int lireEntier(const std::string& message, int min, int max);
double lireReel(const std::string& message, double min, double max);
bool confirmer(const std::string& message);

void gererEnseignants(GestionResultats& d, int action);
void gererEtudiants(GestionResultats& d, int action);
void gererMatieres(GestionResultats& d, int action);
void gererModules(GestionResultats& d, int action);
void gererGroupes(GestionResultats& d, int action);
void gererNotes(GestionResultats& d, int action);
