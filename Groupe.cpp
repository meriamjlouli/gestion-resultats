#include <cstddef>
#include <stdexcept>
#include "Groupe.hpp"

Groupe::Groupe() : idGroupe(""), niveau(""), diplome(""), specialite(""), numGroupe(1) {}

Groupe::Groupe(const std::string& id, const std::string& niv, const std::string& dip,
               const std::string& spec, int num) {
    setIdGroupe(id);
    setNiveau(niv);
    setDiplome(dip);
    setSpecialite(spec);
    setNumGroupe(num);
}

std::string Groupe::getIdGroupe() const { return idGroupe; }
std::string Groupe::getNiveau() const { return niveau; }
std::string Groupe::getDiplome() const { return diplome; }
std::string Groupe::getSpecialite() const { return specialite; }
int Groupe::getNumGroupe() const { return numGroupe; }
const std::vector<GroupeModule>& Groupe::getModules() const { return modules; }
const std::vector<Etudiant>& Groupe::getEtudiants() const { return etudiants; }

void Groupe::setIdGroupe(const std::string& id) {
    if (id.empty()) throw std::invalid_argument("Id groupe vide");
    idGroupe = id;
}
void Groupe::setNiveau(const std::string& niv) {
    if (niv.empty()) throw std::invalid_argument("Niveau vide");
    niveau = niv;
}
void Groupe::setDiplome(const std::string& dip) {
    if (dip.empty()) throw std::invalid_argument("Diplome vide");
    diplome = dip;
}
void Groupe::setSpecialite(const std::string& spec) {
    if (spec.empty()) throw std::invalid_argument("Specialite vide");
    specialite = spec;
}
void Groupe::setNumGroupe(int num) {
    if (num < 1) throw std::invalid_argument("Numero de groupe >= 1");
    numGroupe = num;
}
void Groupe::setModules(const std::vector<GroupeModule>& liste) { modules = liste; }
void Groupe::setEtudiants(const std::vector<Etudiant>& liste) { etudiants = liste; }

void Groupe::ajouterModule(const GroupeModule& g) {
    for (std::size_t i = 0; i < modules.size(); i++) {
        if (modules[i].getIdGM() == g.getIdGM())
            throw std::invalid_argument("Groupe de modules deja present");
    }
    modules.push_back(g);
}
void Groupe::ajouterEtudiant(const Etudiant& e) {
    for (std::size_t i = 0; i < etudiants.size(); i++) {
        if (etudiants[i].getNumInscription() == e.getNumInscription())
            throw std::invalid_argument("Etudiant deja present");
    }
    etudiants.push_back(e);
}

void Groupe::afficher(std::ostream& os) const {
    os << idGroupe << " : " << niveau << " " << diplome << " " << specialite
       << " " << numGroupe << " (" << etudiants.size() << " etudiants)";
}

std::ostream& operator<<(std::ostream& os, const Groupe& g) {
    g.afficher(os);
    return os;
}
