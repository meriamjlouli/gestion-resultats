#ifndef ETUDIANT_HPP
#define ETUDIANT_HPP

#include "Personne.hpp"

class Etudiant : public Personne {
private:
    int numInscription;

public:
    Etudiant();
    Etudiant(int id, const std::string& nom, const std::string& prenom, const std::string& mail, int numInscription);

    int getNumInscription() const;
    void setNumInscription(int numInscription);

    friend std::ostream& operator<<(std::ostream& os, const Etudiant& e);
};

#endif