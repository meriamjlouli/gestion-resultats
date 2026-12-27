using namespace std;
#include "gestionresultats.hpp"


// constructeur avec parametres
GestionResultats::GestionResultats(const std::vector<Enseignant>& ens,
                                   const std::vector<Groupe>& grps,
                                   const std::vector<Note>& nts)
    : enseignants(ens), groupes(grps), notes(nts) {}


double GestionResultats::coefNote(TypeNote type){
    if (type == TypeNote::DS) return COEF_DS;
    if (type == TypeNote::TP) return COEF_TP;
    return COEF_EXAMEN;
}


bool GestionResultats::aNote ( int numInscription , const std::string& idMatiere)const{
    for (const Note& n : notes){
        if (n.getNumInscription() == numInscription && n.getIdMatiere() == idMatiere ){
            return true ;
        }
    }
    return false ;
}


double GestionResultats::moyenneMatiere (int numInscription , const std::string& idMatiere)const{
    double somme =0;
    double somcoef = 0;
    for (const Note& n : notes ){
        if (n.getNumInscription() == numInscription && n.getIdMatiere() == idMatiere){
            somme += n.getValeur()* coefNote(n.getType());
            somcoef += coefNote (n.getType());
        }
    }
    if (somcoef == 0) return 0;
    return somme / somcoef ;
}

double GestionResultats::moyenneGroupeModule(int numInscription ,const GroupeModule& gm)const{
    double somme = 0;
    double somcoef = 0 ;
    for (const Matiere& m : gm.getMatieres()){
        somme += moyenneMatiere (numInscription, m.getIdMatiere())*m.getCoef();
        somcoef +=m.getCoef();
    }
    if (somcoef == 0) return 0;
    return somme /somcoef;
}

double GestionResultats::moyenneGenerale (int numInscription ,const Groupe& grp)const{
    double somme = 0;
    double somcoef = 0;
    for (const GroupeModule& gm : grp.getModules()){
        somme += moyenneGroupeModule(numInscription, gm)*gm.getCoefGM();
        somcoef +=gm.getCoefGM();
    }
    if (somcoef == 0) return 0;
    return somme /somcoef;
}

string GestionResultats::resultat(double moyenne) {
    if (moyenne >= 10)
        return "Admis";

    return "Ajourné";
}

string GestionResultats::mention(double moyenne) {
    if (moyenne < 10) return "";
    if (moyenne < 12) return "Passable";
    if (moyenne < 14) return "Assez Bien";
    if (moyenne < 16) return "Bien";
    if (moyenne < 18) return "Très Bien";
    return "Excellent";
}


// affiche le nombre d'elements de chaque liste
ostream& operator<<(ostream& os, const GestionResultats& g){
    os << "Enseignants : " << g.enseignants.size()
       << " | Groupes : " << g.groupes.size()
       << " | Notes : " << g.notes.size();
    return os;
}

