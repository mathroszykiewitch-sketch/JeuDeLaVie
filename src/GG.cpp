

class Etat {
public :
    virtual ~Etat() = default;
    virtual bool estVivant() const = 0;


}

class Vivant : public Etat {


}

class Mort : public Etat {

}



class Etat {
public:
    virtual ~Etat() = default;
    virtual void verifier(Cellule& cellule, const Grille& grille, int i, int j, Regle& regle) = 0;
    virtual bool estVivant() const = 0;
};



