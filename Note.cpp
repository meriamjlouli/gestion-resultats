#include <stdexcept>
#include "Note.hpp"

Note::Note() : idMatiere(""), numInscription(0), valeur(0), type(TypeNote::DS) {}

Note::Note(const std::string& idMat, int num, double v, TypeNote t) {
    setIdMatiere(idMat);
    setNumInscription(num);
    setValeur(v);
    setType(t);
}

std::string Note::getIdMatiere() const { return idMatiere; }

int Note::getNumInscription() const { return numInscription; }

double Note::getValeur() const { return valeur; }

TypeNote Note::getType() const { return type; }

void Note::setIdMatiere(const std::string& id) {
    if (id.empty()) throw std::invalid_argument("Id matiere vide");
    idMatiere = id;
}

void Note::setNumInscription(int num) {
    if (num <= 0) throw std::invalid_argument("Numero d'inscription invalide");
    numInscription = num;
}

void Note::setValeur(double v) {
    if (v < 0 || v > 20) throw std::invalid_argument("La note doit etre entre 0 et 20");
    valeur = v;
}

void Note::setType(TypeNote t) { type = t; }

void Note::afficher(std::ostream& os) const {
    os << "Etudiant " << numInscription << ", " << idMatiere << ", ";
    if (type == TypeNote::DS) os << "DS";
    else if (type == TypeNote::TP) os << "TP";
    else os << "Examen";
    os << " : " << valeur;
}

std::ostream& operator<<(std::ostream& os, const Note& n) {
    n.afficher(os);
    return os;
}
