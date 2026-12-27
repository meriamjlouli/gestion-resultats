#include <iomanip>
#include <iostream>
#include "gestionresultats.hpp"
using namespace std;

// affichage du PV 
void GestionResultats::afficherPV(const Groupe& groupe) const {
    cout << fixed << setprecision(2);
    cout << "Num_insc;Nom;Prenom";
    for (const auto& gm : groupe.getModules()) {
        cout << defaultfloat;   
        for (const auto& m : gm.getMatieres())
            cout << ";" << m.getNomMatiere() << " (" << m.getCoef() << ")";
        cout << ";MoyGM " << gm.getNomGM() << " (" << gm.getCoefGM() << ")" << fixed;
    }
    cout << ";Moyenne;Resultat;Mention" << endl;

    for (const auto& e : groupe.getEtudiants()) {
        int num = e.getNumInscription();
        cout << num << ";" << e.getNom() << ";" << e.getPrenom();
        for (const auto& gm : groupe.getModules()) {
            for (const auto& m : gm.getMatieres()) {
                if (aNote(num, m.getIdMatiere())) cout << ";" << moyenneMatiere(num, m.getIdMatiere());
                else cout << ";ABS";
            }
            cout << ";" << moyenneGroupeModule(num, gm);
        }
        double moyenne = moyenneGenerale(num, groupe);
        cout << ";" << moyenne << ";" << resultat(moyenne + 1e-9) << ";" << mention(moyenne + 1e-9) << endl;
    }
    cout << defaultfloat << setprecision(6);
}
