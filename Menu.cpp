#include <iostream>
#include <stdexcept>
#include "Menu.h"
using namespace std;

void chargerDemo(GestionResultats& d) {
    d = GestionResultats();
    d.getEnseignants().push_back(Enseignant(1, "Demo", "Prof", "prof@demo.tn", "12345678"));

    GroupeModule info("GM1", "Info", 3, {Matiere("POO", "POO", 2, 1), Matiere("BD", "BD", 1, 1)});
    GroupeModule maths("GM2", "Maths", 2, {Matiere("ANA", "Analyse", 1, 1), Matiere("ALG", "Algebre", 1, 1)});

    Groupe g("G1", "Deuxieme", "ING", "INF", 1);
    g.ajouterModule(info);
    g.ajouterModule(maths);
    g.ajouterEtudiant(Etudiant(2, "Ben Salah", "Ali", "ali@demo.tn", 101));
    g.ajouterEtudiant(Etudiant(3, "Trabelsi", "Sara", "sara@demo.tn", 102));
    g.ajouterEtudiant(Etudiant(4, "Gharbi", "Mehdi", "mehdi@demo.tn", 103));
    d.getGroupes().push_back(g);

    const string ids[] = {"POO", "BD", "ANA", "ALG"};
    const double notes[3][4] = {{14, 11, 12, 9}, {8, 10, 9, 7}, {17, 16, 15, 18}};
    for (int e = 0; e < 3; e++)
        for (int m = 0; m < 4; m++)
            d.getNotes().push_back(Note(ids[m], 101 + e, notes[e][m], TypeNote::Examen));
}

void menuPrincipal(GestionResultats& d) {
    while (true) {
        cout << "\n1.Enseignants 2.Etudiants 3.Matieres 4.Groupes de modules\n"
                "5.Groupes 6.Notes 7.Afficher le PV 8.Charger la demo 0.Quitter" << endl;
        int choix = lireEntier("Choix", 0, 8);
        if (choix == 0) return;
        if (choix == 8) { chargerDemo(d); cout << "Demo chargee" << endl; continue; }
        if (choix == 7) {
            string id = lireTexte("idGroupe");
            bool trouve = false;
            for (const auto& g : d.getGroupes())
                if (g.getIdGroupe() == id) { d.afficherPV(g); trouve = true; }
            if (!trouve) cout << "Introuvable" << endl;
            continue;
        }
        cout << "1.Ajouter 2.Supprimer 3.Modifier 4.Rechercher 5.Afficher la liste 0.Retour" << endl;
        int action = lireEntier("Action", 0, 5);
        if (action == 0) continue;
        try {   // les set des classes lancent une exception si la valeur est invalide
            switch (choix) {
                case 1: gererEnseignants(d, action); break;
                case 2: gererEtudiants(d, action); break;
                case 3: gererMatieres(d, action); break;
                case 4: gererModules(d, action); break;
                case 5: gererGroupes(d, action); break;
                case 6: gererNotes(d, action); break;
            }
        } catch (const invalid_argument& erreur) {
            cout << "Erreur : " << erreur.what() << endl;
        }
    }
}
