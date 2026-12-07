// montants.cpp -- EXERCICE 1 : A COMPLETER (lire montants.hpp, qui contient les specifications)
#include "montants.hpp"

#include <limits> // std::numeric_limits<std::int64_t>::max() donne le plus grand int64_t

bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant &resultat, std::string &erreur)
{
    if (quantite <= 0)
    {
        erreur = "quantite invalide";
        return false;
    }

    if (personnes <= 0)
    {
        erreur = "nombre de personnes invalide";
        return false;
    }

    if (prixUnitaire <= 0)
    {
        erreur = "prix unitaire invalide";
        return false;
    }

    const auto maximum = std::numeric_limits<std::int64_t>::max();

    if (quantite > maximum / personnes)
    {
        erreur = "depassement de capacite";
        return false;
    }

    const auto quantiteTotale = quantite * personnes;

    if (quantiteTotale > maximum / prixUnitaire)
    {
        erreur = "depassement de capacite";
        return false;
    }

    resultat = quantiteTotale * prixUnitaire;
    erreur.clear();
    return true;
}

Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    return (base * tauxCentiemes + 5000) / 10000;
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    // TODO : reutiliser appliquerTaux.
    (void)htBrut;
    (void)remiseCentiemes;
    return 0;
}

Montant montantTVA(Montant htNet, bool exonere)
{
    // TODO : 0 si exonere, sinon appliquerTaux avec TAUX_TVA_CENTIEMES.
    (void)htNet;
    (void)exonere;
    return 0;
}
