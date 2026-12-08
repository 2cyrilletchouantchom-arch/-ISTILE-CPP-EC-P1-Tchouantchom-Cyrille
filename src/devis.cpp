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

bool calculerDevis(const Devis &d, Totaux &totaux,
                   std::vector<Montant> &sousTotaux,
                   std::string &erreur)
{
    if (d.sections.empty())
    {
        erreur = "devis vide";
        return false;
    }

    if (d.remiseCentiemes < 0 || d.remiseCentiemes > 10000)
    {
        erreur = "remise invalide";
        return false;
    }

    const Montant maximum = std::numeric_limits<Montant>::max();
    Montant htBrut = 0;
    std::vector<Montant> sousTotauxTemporaires;

    for (std::size_t i = 0; i < d.sections.size(); ++i)
    {
        Montant montantSection = 0;
        std::string motif;

        if (!sousTotal(d.sections[i], montantSection, motif))
        {
            erreur = "section " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        if (montantSection > maximum - htBrut)
        {
            erreur = "depassement de capacite";
            return false;
        }

        htBrut += montantSection;
        sousTotauxTemporaires.push_back(montantSection);
    }

    if (htBrut == 0)
    {
        erreur = "devis vide";
        return false;
    }

    Totaux totauxTemporaires;
    totauxTemporaires.htBrut = htBrut;
    totauxTemporaires.remise = montantRemise(htBrut, d.remiseCentiemes);
    totauxTemporaires.htNet = htBrut - totauxTemporaires.remise;
    totauxTemporaires.tva = montantTVA(totauxTemporaires.htNet, d.exonere);

    if (totauxTemporaires.tva > maximum - totauxTemporaires.htNet)
    {
        erreur = "depassement de capacite";
        return false;
    }

    totauxTemporaires.ttc = totauxTemporaires.htNet + totauxTemporaires.tva;

    // On copie les résultats seulement après avoir terminé tous les calculs.
    totaux = totauxTemporaires;
    sousTotaux = sousTotauxTemporaires;
    erreur.clear();
    return true;
}

const Ligne *ligneLaPlusChere(const Section &s)
{
    if (s.lignes.empty())
    {
        return nullptr;
    }

    const Ligne *plusChere = &s.lignes[0];
    Montant montantMax = montantBrut(*plusChere);

    for (std::size_t i = 1; i < s.lignes.size(); ++i)
    {
        Montant montantActuel = montantBrut(s.lignes[i]);

        if (montantActuel > montantMax)
        {
            plusChere = &s.lignes[i];
            montantMax = montantActuel;
        }
    }

    return plusChere;
}

void trierParMontantDecroissant(Section &s)
{
    for (std::size_t fin = s.lignes.size(); fin > 1; --fin)
    {
        for (std::size_t i = 0; i + 1 < fin; ++i)
        {
            Montant montantGauche = montantBrut(s.lignes[i]);
            Montant montantDroite = montantBrut(s.lignes[i + 1]);

            if (montantGauche < montantDroite)
            {
                std::swap(s.lignes[i], s.lignes[i + 1]);
            }
        }
    }
}
