#include "Etudiant.hpp"

Etudiant::Etudiant() : Personne() {
    numInscription = 1;
}

Etudiant::Etudiant(int id, const std::string& nom, const std::string& prenom, const std::string& mail, int numInscription)
    : Personne(id, nom, prenom, mail) {
    setNumInscription(numInscription);
}

int Etudiant::getNumInscription() const {
    return numInscription;
}

void Etudiant::setNumInscription(int numInscription) {
    if (numInscription <= 0) {
        throw std::invalid_argument("numInscription doit etre > 0");
    }
    this->numInscription = numInscription;
}

std::ostream& operator<<(std::ostream& os, const Etudiant& e) {
    os << static_cast<const Personne&>(e) << " | numInscription=" << e.numInscription;
    return os;
}