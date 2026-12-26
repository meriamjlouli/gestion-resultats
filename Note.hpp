#ifndef NOTE_HPP
#define NOTE_HPP
#include <iostream>
#include <string>

// Les 3 types de note possibles
enum class TypeNote { DS, TP, Examen };

// Coefficient de chaque type (utilises pour les moyennes)
const double COEF_DS = 0.3;
const double COEF_TP = 0.2;
const double COEF_EXAMEN = 0.5;

class Note {
private:
    std::string idMatiere;
    int numInscription;
    double valeur;
    TypeNote type;

public:
    Note();

    Note(const std::string& idMat, int num, double v, TypeNote t);

    std::string getIdMatiere() const;
    int getNumInscription() const;
    double getValeur() const;
    TypeNote getType() const;

    void setIdMatiere(const std::string& id);
    void setNumInscription(int num);
    void setValeur(double v);
    void setType(TypeNote t);

    void afficher(std::ostream& os) const;
};

std::ostream& operator<<(std::ostream& os, const Note& n);

#endif
