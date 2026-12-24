#include "Personne.hpp"

Personne::Personne() {
    id = 1;
    nom = "";
    prenom = "";
    mail = "a@b.com";
}

Personne::Personne(int id, const std::string& nom, const std::string& prenom, const std::string& mail) {
    setId(id);
    setNom(nom);
    setPrenom(prenom);
    setMail(mail);
}

int Personne::getId() const {
    return id;
}

std::string Personne::getNom() const {
    return nom;
}

std::string Personne::getPrenom() const {
    return prenom;
}

std::string Personne::getMail() const {
    return mail;
}

void Personne::setId(int id) {
    if (id <= 0) {
        throw std::invalid_argument("id doit etre > 0");
    }
    this->id = id;
}

void Personne::setNom(const std::string& nom) {
    if (nom.empty()) {
        throw std::invalid_argument("nom vide");
    }
    this->nom = nom;
}

void Personne::setPrenom(const std::string& prenom) {
    if (prenom.empty()) {
        throw std::invalid_argument("prenom vide");
    }
    this->prenom = prenom;
}

void Personne::setMail(const std::string& mail) {
    if (mail.find('@') == std::string::npos) {
        throw std::invalid_argument("mail invalide");
    }
    this->mail = mail;
}

std::ostream& operator<<(std::ostream& os, const Personne& p) {
    os << p.id << " | " << p.nom << " " << p.prenom << " | " << p.mail;
    return os;
}
