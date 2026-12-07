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
    // Découper le texte aux tirets, en conservant aussi les morceaux vides.
    std::vector<std::string> morceaux;
    std::size_t debut = 0;

    while (true)
    {
        std::size_t position = texte.find('-', debut);

        if (position == std::string::npos)
        {
            morceaux.push_back(texte.substr(debut));
            break;
        }

        morceaux.push_back(texte.substr(debut, position - debut));
        debut = position + 1;
    }

    if (morceaux.size() != 3)
    {
        erreur = "format invalide";
        return false;
    }

    // Le premier morceau doit être l’un des trois types autorisés.
    if (morceaux[0] != "DEV" && morceaux[0] != "FAC" && morceaux[0] != "AV")
    {
        erreur = "type inconnu";
        return false;
    }

    // L’année doit contenir exactement quatre chiffres.
    const std::string &anneeTexte = morceaux[1];

    if (anneeTexte.size() != 4)
    {
        erreur = "annee invalide";
        return false;
    }

    int anneeTemp = 0;

    for (char chiffre : anneeTexte)
    {
        if (chiffre < '0' || chiffre > '9')
        {
            erreur = "annee invalide";
            return false;
        }

        anneeTemp = anneeTemp * 10 + (chiffre - '0');
    }

    if (anneeTemp < 2000 || anneeTemp > 2999)
    {
        erreur = "annee invalide";
        return false;
    }

    // La séquence doit contenir de 4 à 9 chiffres et ne pas être zéro.
    const std::string &sequenceTexte = morceaux[2];

    if (sequenceTexte.size() < 4 || sequenceTexte.size() > 9)
    {
        erreur = "sequence invalide";
        return false;
    }

    int sequenceTemp = 0;

    for (char chiffre : sequenceTexte)
    {
        if (chiffre < '0' || chiffre > '9')
        {
            erreur = "sequence invalide";
            return false;
        }

        sequenceTemp = sequenceTemp * 10 + (chiffre - '0');
    }

    if (sequenceTemp == 0)
    {
        erreur = "sequence invalide";
        return false;
    }

    // On ne modifie les résultats qu'une fois toutes les vérifications passées.
    type = morceaux[0];
    annee = anneeTemp;
    sequence = sequenceTemp;
    erreur.clear();

    return true;
}

bool sansTrou(const std::vector<std::string> &numeros, std::string &erreur)
{
    std::string typeReference;
    int anneeReference = 0;
    int sequenceAttendue = 1;
    bool premierNumero = true;

    for (const std::string &numero : numeros)
    {
        std::string type;
        int annee = 0;
        int sequence = 0;
        std::string motif;

        if (!analyserNumero(numero, type, annee, sequence, motif))
        {
            erreur = "numero invalide : " + numero + " (" + motif + ")";
            return false;
        }

        if (premierNumero)
        {
            typeReference = type;
            anneeReference = annee;
            premierNumero = false;
        }
        else if (type != typeReference || annee != anneeReference)
        {
            erreur = "type ou annee different : " + numero;
            return false;
        }

        if (sequence > sequenceAttendue)
        {
            erreur = "trou avant : " + numero;
            return false;
        }

        if (sequence < sequenceAttendue)
        {
            erreur = "doublon ou desordre : " + numero;
            return false;
        }

        ++sequenceAttendue;
    }

    erreur.clear();
    return true;
}
