#ifndef ENSEIGNANT_HPP
#define ENSEIGNANT_HPP

#include "Personne.hpp"

class Enseignant : public Personne {
private:
    std::string cnss;

public:
    Enseignant();
    Enseignant(int id, const std::string& nom, const std::string& prenom, const std::string& mail, const std::string& cnss);

    std::string getCnss() const;
    void setCnss(const std::string& cnss);

    friend std::ostream& operator<<(std::ostream& os, const Enseignant& ens);
};

#endif