#ifndef INTERFACE_HPP
#define INTERFACE_HPP

// Classe abstraite commune aux différentes interfaces du programme.
class Interface {
public:
    virtual ~Interface() = default;
    virtual void lancer() = 0;
};

#endif