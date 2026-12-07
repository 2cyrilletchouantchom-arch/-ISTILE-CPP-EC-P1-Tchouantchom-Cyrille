// numeros.cpp -- EXERCICE 2 : A COMPLETER (lire numeros.hpp, qui contient les specifications)
#include "numeros.hpp"
#include <iomanip>
#include <sstream>

// Vous pouvez ajouter ici des fonctions auxiliaires (de preference dans un namespace anonyme).

std::string genererNumero(const std::string &type, int annee, int sequence)
{
    if (type != "DEV" && type != "FAC" && type != "AV")
    {
        return "";
    }

    if (annee < 2000 || annee > 2999)
    {
        return "";
    }

    if (sequence < 1 || sequence > 999999)
    {
        return "";
    }

    std::ostringstream sortie;
    sortie << type << "-" << annee << "-"
           << std::setfill('0') << std::setw(4) << sequence;

    return sortie.str();
}
bool analyserNumero(const std::string &texte, std::string &type, int &annee,
                    int &sequence, std::string &erreur)
{
    // TODO : decouper sur '-' (en gardant les morceaux vides), puis controler dans l'ordre indique.
    (void)texte; (void)type; (void)annee; (void)sequence;
    erreur = "A FAIRE";
    return false;
}

bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
    // TODO : parcourir la liste ; reutiliser analyserNumero ; attendu = 1, 2, 3, ...
    (void)numeros;
    erreur = "A FAIRE";
    return false;
}
