#include <stdexcept>
#include "Matiere.hpp"

Matiere::Matiere() : idMatiere(""), nomMatiere(""), coef(1), idEnseignant(0) {}

Matiere::Matiere(const std::string& id, const std::string& nom, double c, int idEns) {
    setIdMatiere(id);
    setNomMatiere(nom);
    setCoef(c);
    setIdEnseignant(idEns);
}

std::string Matiere::getIdMatiere() const { return idMatiere; }

std::string Matiere::getNomMatiere() const { return nomMatiere; }

double Matiere::getCoef() const { return coef; }

int Matiere::getIdEnseignant() const { return idEnseignant; }

void Matiere::setIdMatiere(const std::string& id) {
    if (id.empty()) throw std::invalid_argument("Id matiere vide");
    idMatiere = id;
}

void Matiere::setNomMatiere(const std::string& nom) {
    if (nom.empty()) throw std::invalid_argument("Nom matiere vide");
    nomMatiere = nom;
}

void Matiere::setCoef(double c) {
    if (c <= 0) throw std::invalid_argument("Le coefficient doit etre > 0");
    coef = c;
}

void Matiere::setIdEnseignant(int id) {
    if (id <= 0) throw std::invalid_argument("Id enseignant invalide");
    idEnseignant = id;
}

void Matiere::afficher(std::ostream& os) const {
    os << idMatiere << " - " << nomMatiere << " (coef " << coef << ")";
}

std::ostream& operator<<(std::ostream& os, const Matiere& m) {
    m.afficher(os);
    return os;
}
