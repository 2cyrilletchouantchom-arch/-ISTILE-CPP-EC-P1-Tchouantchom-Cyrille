// devis.cpp -- EXERCICE 4 : A COMPLETER (lire devis.hpp, qui contient les specifications)
#include <limits>
#include "devis.hpp"

#include "montants.hpp" // montantLigne, montantRemise, montantTVA (exercice 1)

bool validerLigne(const Ligne &l, std::string &erreur)
{
    if (l.designation.empty())
    {
        erreur = "designation vide";
        return false;
    }

    bool uniteAutorisee = false;

    for (const std::string &unite : UNITES_AUTORISEES)
    {
        if (l.unite == unite)
        {
            uniteAutorisee = true;
            break;
        }
    }

    if (!uniteAutorisee)
    {
        erreur = "unite inconnue : " + l.unite;
        return false;
    }

    if (l.quantite <= 0)
    {
        erreur = "quantite invalide";
        return false;
    }

    if (l.personnes <= 0)
    {
        erreur = "nombre de personnes invalide";
        return false;
    }

    if (l.prixUnitaire <= 0)
    {
        erreur = "prix unitaire invalide";
        return false;
    }

    if (l.genre == Genre::Fourniture && l.personnes != 1)
    {
        erreur = "personnes doit valoir 1 pour une fourniture";
        return false;
    }

    if (l.genre == Genre::MainOeuvre && l.unite != "j" && l.unite != "h")
    {
        erreur = "unite de main-d'oeuvre : j ou h";
        return false;
    }

    erreur.clear();
    return true;
}

bool sousTotal(const Section &s, Montant &resultat, std::string &erreur)
{
    Montant total = 0;
    const Montant maximum = std::numeric_limits<Montant>::max();

    for (std::size_t i = 0; i < s.lignes.size(); ++i)
    {
        const Ligne &ligne = s.lignes[i];
        std::string motif;

        if (!validerLigne(ligne, motif))
        {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        Montant montant = 0;

        if (!montantLigne(ligne.quantite, ligne.personnes,
                          ligne.prixUnitaire, montant, motif))
        {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        if (montant > maximum - total)
        {
            erreur = "depassement de capacite";
            return false;
        }

        total += montant;
    }

    resultat = total;
    erreur.clear();
    return true;
}

bool calculerDevis(const Devis &d, Totaux &totaux, std::vector<Montant> &sousTotaux,
                   std::string &erreur)
{
    // TODO : ne modifier totaux et sousTotaux qu'en cas de SUCCES.
    (void)d;
    (void)totaux;
    (void)sousTotaux;
    erreur = "A FAIRE";
    return false;
}

const Ligne *ligneLaPlusChere(const Section &s)
{
    // TODO : retourner l'ADRESSE d'un element de s.lignes (jamais d'une copie locale !).
    (void)s;
    return nullptr;
}

void trierParMontantDecroissant(Section &s)
{
    // TODO : tri stable (le tri a bulles, ou un tri par insertion, l'est si on echange sur « strictement < »).
    (void)s;
}
