#ifndef PERSONNE_HPP
#define PERSONNE_HPP

#include <iostream>
#include <stdexcept>
#include <string>

class Personne {
protected:
    int id;
    std::string nom;
    std::string prenom;
    std::string mail;

public:
    Personne();
    Personne(int id, const std::string& nom, const std::string& prenom, const std::string& mail);
    virtual ~Personne() {}

    int getId() const;
    std::string getNom() const;
    std::string getPrenom() const;
    std::string getMail() const;

    void setId(int id);
    void setNom(const std::string& nom);
    void setPrenom(const std::string& prenom);
    void setMail(const std::string& mail);

    friend std::ostream& operator<<(std::ostream& os, const Personne& p);
};

#endif