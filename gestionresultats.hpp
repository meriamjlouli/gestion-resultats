#ifndef gestionresultats_hpp
#define gestionresultats_hpp

#include <iostream>
#include <string>
#include <vector>
#include "Enseignant.hpp"
#include "Groupe.hpp"
#include "Note.hpp"


class GestionResultats {
private:
    std::vector<Enseignant> enseignants;
    std::vector<Groupe> groupes;
    std::vector<Note> notes;
    
    
    static double coefNote(TypeNote type);


public:
    GestionResultats() = default;
    GestionResultats(const std::vector<Enseignant>& ens,
                     const std::vector<Groupe>& grps,
                     const std::vector<Note>& nts);
    
    std::vector<Enseignant>& getEnseignants() {
        return enseignants; }
    std::vector<Groupe>& getGroupes() {
        return groupes; }
    std::vector<Note>& getNotes() {
        return notes; }

    bool aNote ( int numInscription , const std::string& idMatiere)const;
    double moyenneMatiere (int numInscription , const std::string& idMatiere)const;
    double moyenneGroupeModule(int numInscription ,const GroupeModule& gm)const;
    double moyenneGenerale (int numInscription ,const Groupe& grp)const;
    
    static std::string resultat(double moyenne);
    static std::string mention(double moyenne);
    
    void afficherPV(const Groupe& groupe) const;

    friend std::ostream& operator<<(std::ostream& os, const GestionResultats& g);
};

#endif

