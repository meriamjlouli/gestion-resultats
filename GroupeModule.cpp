#include <cstddef>
#include <stdexcept>
#include "GroupeModule.hpp"

GroupeModule::GroupeModule() : idGM(""), nomGM(""), coefGM(1) {}

GroupeModule::GroupeModule(const std::string& id, const std::string& nom, double c,
                           const std::vector<Matiere>& liste) {
    setIdGM(id);
    setNomGM(nom);
    setCoefGM(c);
    setMatieres(liste);
}

std::string GroupeModule::getIdGM() const { return idGM; }
std::string GroupeModule::getNomGM() const { return nomGM; }
double GroupeModule::getCoefGM() const { return coefGM; }
const std::vector<Matiere>& GroupeModule::getMatieres() const { return matieres; }

void GroupeModule::setIdGM(const std::string& id) {
    if (id.empty()) throw std::invalid_argument("Id groupe de modules vide");
    idGM = id;
}
void GroupeModule::setNomGM(const std::string& nom) {
    if (nom.empty()) throw std::invalid_argument("Nom groupe de modules vide");
    nomGM = nom;
}
void GroupeModule::setCoefGM(double c) {
    if (c <= 0) throw std::invalid_argument("Le coefficient doit etre > 0");
    coefGM = c;
}
void GroupeModule::setMatieres(const std::vector<Matiere>& liste) {
    if (liste.empty()) throw std::invalid_argument("Il faut au moins une matiere");
    matieres = liste;
}

void GroupeModule::ajouterMatiere(const Matiere& m) {
    for (std::size_t i = 0; i < matieres.size(); i++) {
        if (matieres[i].getIdMatiere() == m.getIdMatiere())
            throw std::invalid_argument("Matiere deja presente");
    }
    matieres.push_back(m);
}

void GroupeModule::afficher(std::ostream& os) const {
    os << nomGM << " (coef " << coefGM << ")";
    for (std::size_t i = 0; i < matieres.size(); i++)
        os << "\n  " << matieres[i];
}

std::ostream& operator<<(std::ostream& os, const GroupeModule& g) {
    g.afficher(os);
    return os;
}
