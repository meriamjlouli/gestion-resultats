#include "Enseignant.hpp"
#include <cctype>

Enseignant::Enseignant() : Personne() {
    cnss = "0";
}

Enseignant::Enseignant(int id, const std::string& nom, const std::string& prenom, const std::string& mail, const std::string& cnss)
    : Personne(id, nom, prenom, mail) {
    setCnss(cnss);
}

std::string Enseignant::getCnss() const {
    return cnss;
}

void Enseignant::setCnss(const std::string& cnss) {
    if (cnss.empty()) {
        throw std::invalid_argument("cnss vide");
    }
    for (size_t i = 0; i < cnss.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(cnss[i]))) {
            throw std::invalid_argument("cnss doit contenir uniquement des chiffres");
        }
    }
    this->cnss = cnss;
}

std::ostream& operator<<(std::ostream& os, const Enseignant& ens) {
    os << static_cast<const Personne&>(ens) << " | cnss=" << ens.cnss;
    return os;
}