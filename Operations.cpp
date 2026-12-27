#include <algorithm>
#include <iostream>
#include "Menu.h"
using namespace std;

const int MAXI = 1000000000;

Enseignant* chercherEnseignant(GestionResultats& d, int id) {
    for (auto& e : d.getEnseignants()) if (e.getId() == id) return &e;
    return nullptr;
}
Groupe* chercherGroupe(GestionResultats& d, const string& id) {
    for (auto& g : d.getGroupes()) if (g.getIdGroupe() == id) return &g;
    return nullptr;
}
const Etudiant* chercherEtudiant(GestionResultats& d, int num) {
    for (const auto& g : d.getGroupes())
        for (const auto& e : g.getEtudiants()) if (e.getNumInscription() == num) return &e;
    return nullptr;
}
const GroupeModule* chercherModule(GestionResultats& d, const string& id) {
    for (const auto& g : d.getGroupes())
        for (const auto& m : g.getModules()) if (m.getIdGM() == id) return &m;
    return nullptr;
}
const Matiere* chercherMatiere(GestionResultats& d, const string& id) {
    for (const auto& g : d.getGroupes())
        for (const auto& gm : g.getModules())
            for (const auto& m : gm.getMatieres()) if (m.getIdMatiere() == id) return &m;
    return nullptr;
}
bool idPersonneExiste(GestionResultats& d, int id) {
    if (chercherEnseignant(d, id)) return true;
    for (const auto& g : d.getGroupes())
        for (const auto& e : g.getEtudiants()) if (e.getId() == id) return true;
    return false;
}

//outils
bool aDesNotes(GestionResultats& d, const string& idMatiere) {
    for (const auto& n : d.getNotes()) if (n.getIdMatiere() == idMatiere) return true;
    return false;
}
void supprimerNotesMatiere(GestionResultats& d, const string& id) {
    d.getNotes().erase(remove_if(d.getNotes().begin(), d.getNotes().end(),
        [&](const Note& n) { return n.getIdMatiere() == id; }), d.getNotes().end());
}
void supprimerNotesEtudiant(GestionResultats& d, int num) {
    d.getNotes().erase(remove_if(d.getNotes().begin(), d.getNotes().end(),
        [&](const Note& n) { return n.getNumInscription() == num; }), d.getNotes().end());
}
void introuvable() { cout << "Introuvable" << endl; }

//enseignants
void gererEnseignants(GestionResultats& d, int action) {
    if (action == 5) { for (const auto& e : d.getEnseignants()) cout << e << endl; return; }
    int id = lireEntier("id", 1, MAXI);
    Enseignant* p = chercherEnseignant(d, id);
    if (action == 1) {
        if (idPersonneExiste(d, id)) { cout << "Identifiant deja utilise" << endl; return; }
        string nom = lireTexte("nom"), prenom = lireTexte("prenom");
        string mail = lireTexte("mail"), cnss = lireTexte("cnss");
        d.getEnseignants().push_back(Enseignant(id, nom, prenom, mail, cnss));
    } else if (!p) introuvable();
    else if (action == 2) {
        for (const auto& g : d.getGroupes())
            for (const auto& gm : g.getModules())
                for (const auto& m : gm.getMatieres())
                    if (m.getIdEnseignant() == id) { cout << "Refuse : il enseigne " << m.getNomMatiere() << endl; return; }
        d.getEnseignants().erase(d.getEnseignants().begin() + (p - d.getEnseignants().data()));
    } else if (action == 3) {
        Enseignant e = *p;  
        e.setNom(lireTexte("nom"));
        e.setPrenom(lireTexte("prenom"));
        e.setMail(lireTexte("mail"));
        e.setCnss(lireTexte("cnss"));
        *p = e;
    } else cout << *p << endl;
}

// etudiants
void gererEtudiants(GestionResultats& d, int action) {
    if (action == 5) {
        for (const auto& g : d.getGroupes())
            for (const auto& e : g.getEtudiants()) cout << e << endl;
        return;
    }
    int num = lireEntier("numInscription", 1, MAXI);
    const Etudiant* p = chercherEtudiant(d, num);
    if (action == 1) {
        if (p) { cout << "Numero deja utilise" << endl; return; }
        Groupe* g = chercherGroupe(d, lireTexte("idGroupe"));
        if (!g) { introuvable(); return; }
        int id = lireEntier("id", 1, MAXI);
        if (idPersonneExiste(d, id)) { cout << "Identifiant deja utilise" << endl; return; }
        string nom = lireTexte("nom"), prenom = lireTexte("prenom"), mail = lireTexte("mail");
        g->ajouterEtudiant(Etudiant(id, nom, prenom, mail, num));
    } else if (!p) introuvable();
    else if (action == 4) cout << *p << endl;
    else {
        for (auto& g : d.getGroupes()) {
            vector<Etudiant> liste = g.getEtudiants(); 
            for (size_t i = 0; i < liste.size(); i++) {
                if (liste[i].getNumInscription() != num) continue;
                if (action == 2) {
                    liste.erase(liste.begin() + i);
                    supprimerNotesEtudiant(d, num);
                } else {
                    liste[i].setNom(lireTexte("nom"));
                    liste[i].setPrenom(lireTexte("prenom"));
                    liste[i].setMail(lireTexte("mail"));
                }
                g.setEtudiants(liste);  
                return;
            }
        }
    }
}

//matieres
Matiere saisirMatiere(GestionResultats& d, const string& id) {
    string nom = lireTexte("nomMatiere");
    double coef = lireReel("coef", 0.01, 100);
    int idEns = lireEntier("idEnseignant", 1, MAXI);
    if (!chercherEnseignant(d, idEns)) throw invalid_argument("enseignant inexistant");
    return Matiere(id, nom, coef, idEns);
}

void gererMatieres(GestionResultats& d, int action) {
    if (action == 5) {
        for (const auto& g : d.getGroupes())
            for (const auto& gm : g.getModules())
                for (const auto& m : gm.getMatieres()) cout << m << endl;
        return;
    }
    string id = lireTexte("idMatiere");
    const Matiere* p = chercherMatiere(d, id);
    if (action == 1) {
        if (p) { cout << "Identifiant deja utilise" << endl; return; }
        string idGM = lireTexte("idGM");
        for (auto& g : d.getGroupes()) {
            vector<GroupeModule> modules = g.getModules();
            for (auto& gm : modules)
                if (gm.getIdGM() == idGM) {
                    gm.ajouterMatiere(saisirMatiere(d, id));
                    g.setModules(modules);
                    return;
                }
        }
        introuvable();
    } else if (!p) introuvable();
    else if (action == 4) cout << *p << endl;
    else {
        for (auto& g : d.getGroupes()) {
            vector<GroupeModule> modules = g.getModules();
            for (auto& gm : modules) {
                vector<Matiere> matieres = gm.getMatieres();
                for (size_t i = 0; i < matieres.size(); i++) {
                    if (matieres[i].getIdMatiere() != id) continue;
                    if (action == 2) {
                        if (matieres.size() == 1) { cout << "Refuse : derniere matiere du module" << endl; return; }
                        if (aDesNotes(d, id) && !confirmer("Cette matiere a des notes. Supprimer")) return;
                        matieres.erase(matieres.begin() + i);
                        supprimerNotesMatiere(d, id);
                    } else matieres[i] = saisirMatiere(d, id);
                    gm.setMatieres(matieres);
                    g.setModules(modules);
                    return;
                }
            }
        }
    }
}

//groupes de modules
void gererModules(GestionResultats& d, int action) {
    if (action == 5) {
        for (const auto& g : d.getGroupes())
            for (const auto& m : g.getModules()) cout << m << endl;
        return;
    }
    string id = lireTexte("idGM");
    const GroupeModule* p = chercherModule(d, id);
    if (action == 1) {
        if (p) { cout << "Identifiant deja utilise" << endl; return; }
        Groupe* g = chercherGroupe(d, lireTexte("idGroupe"));
        if (!g) { introuvable(); return; }
        string nom = lireTexte("nomGM");
        double coef = lireReel("coefGM", 0.01, 100);
        cout << "Au moins une matiere est obligatoire" << endl;
        string idMat = lireTexte("idMatiere");
        if (chercherMatiere(d, idMat)) { cout << "Identifiant deja utilise" << endl; return; }
        vector<Matiere> matieres = { saisirMatiere(d, idMat) };
        g->ajouterModule(GroupeModule(id, nom, coef, matieres));
    } else if (!p) introuvable();
    else if (action == 4) cout << *p << endl;
    else {
        for (auto& g : d.getGroupes()) {
            vector<GroupeModule> modules = g.getModules();
            for (size_t i = 0; i < modules.size(); i++) {
                if (modules[i].getIdGM() != id) continue;
                if (action == 2) {
                    if (!confirmer("Supprimer le module, ses matieres et leurs notes")) return;
                    for (const auto& m : modules[i].getMatieres()) supprimerNotesMatiere(d, m.getIdMatiere());
                    modules.erase(modules.begin() + i);
                } else {
                    modules[i].setNomGM(lireTexte("nomGM"));
                    modules[i].setCoefGM(lireReel("coefGM", 0.01, 100));
                }
                g.setModules(modules);
                return;
            }
        }
    }
}

//groupes
void remplirGroupe(Groupe& g) {
    g.setNiveau(lireTexte("niveau"));
    g.setDiplome(lireTexte("diplome"));
    g.setSpecialite(lireTexte("specialite"));
    g.setNumGroupe(lireEntier("numGroupe", 1, MAXI));
}

void gererGroupes(GestionResultats& d, int action) {
    if (action == 5) { for (const auto& g : d.getGroupes()) cout << g << endl; return; }
    string id = lireTexte("idGroupe");
    Groupe* p = chercherGroupe(d, id);
    if (action == 1) {
        if (p) { cout << "Identifiant deja utilise" << endl; return; }
        Groupe g;
        g.setIdGroupe(id);
        remplirGroupe(g);
        d.getGroupes().push_back(g);
    } else if (!p) introuvable();
    else if (action == 2) {
        if (!confirmer("Supprimer le groupe et tout son contenu")) return;
        for (const auto& e : p->getEtudiants()) supprimerNotesEtudiant(d, e.getNumInscription());
        for (const auto& gm : p->getModules())
            for (const auto& m : gm.getMatieres()) supprimerNotesMatiere(d, m.getIdMatiere());
        d.getGroupes().erase(d.getGroupes().begin() + (p - d.getGroupes().data()));
    } else if (action == 3) {
        Groupe g = *p;
        remplirGroupe(g);
        *p = g;
    } else cout << *p << endl;
}

//notes
void gererNotes(GestionResultats& d, int action) {
    if (action == 5) { for (const auto& n : d.getNotes()) cout << n << endl; return; }
    int num = lireEntier("numInscription", 1, MAXI);
    string id = lireTexte("idMatiere");
    TypeNote type = TypeNote(lireEntier("type (1=DS 2=TP 3=Examen)", 1, 3) - 1);
    bool existe = false; 
    for (const auto& g : d.getGroupes())
        for (const auto& e : g.getEtudiants())
            if (e.getNumInscription() == num)
                for (const auto& gm : g.getModules())
                    for (const auto& m : gm.getMatieres())
                        if (m.getIdMatiere() == id) existe = true;
    if (!existe) { cout << "Etudiant ou matiere introuvable dans son groupe" << endl; return; }

    size_t i = 0;
    while (i < d.getNotes().size() && !(d.getNotes()[i].getNumInscription() == num && d.getNotes()[i].getIdMatiere() == id && d.getNotes()[i].getType() == type)) i++;
    bool trouve = i < d.getNotes().size();

    if (action == 1) {
        if (trouve) cout << "Note deja saisie" << endl;
        else d.getNotes().push_back(Note(id, num, lireReel("valeur", 0, 20), type));
    } else if (!trouve) introuvable();
    else if (action == 2) d.getNotes().erase(d.getNotes().begin() + i);
    else if (action == 3) d.getNotes()[i].setValeur(lireReel("valeur", 0, 20));
    else cout << d.getNotes()[i] << endl;
}
