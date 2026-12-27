#ifndef GROUPE_HPP
#define GROUPE_HPP
#include <iostream>
#include <string>
#include <vector>
#include "Etudiant.hpp"      // classe du membre 1
#include "GroupeModule.hpp"

class Groupe {
private:
    std::string idGroupe;
    std::string niveau;
    std::string diplome;
    std::string specialite;
    int numGroupe;
    std::vector<GroupeModule> modules;
    std::vector<Etudiant> etudiants;

public:
    Groupe();
    Groupe(const std::string& id, const std::string& niv, const std::string& dip,
           const std::string& spec, int num);

    std::string getIdGroupe() const;
    std::string getNiveau() const;
    std::string getDiplome() const;
    std::string getSpecialite() const;
    int getNumGroupe() const;
    const std::vector<GroupeModule>& getModules() const;
    const std::vector<Etudiant>& getEtudiants() const;

    void setIdGroupe(const std::string& id);
    void setNiveau(const std::string& niv);
    void setDiplome(const std::string& dip);
    void setSpecialite(const std::string& spec);
    void setNumGroupe(int num);
    void setModules(const std::vector<GroupeModule>& liste);
    void setEtudiants(const std::vector<Etudiant>& liste);

    void ajouterModule(const GroupeModule& g);
    void ajouterEtudiant(const Etudiant& e);
    void afficher(std::ostream& os) const;
};

std::ostream& operator<<(std::ostream& os, const Groupe& g);

#endif
