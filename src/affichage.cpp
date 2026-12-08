// affichage.cpp -- EXERCICE 5 : A COMPLETER (lire affichage.hpp, qui contient les specifications)
#include <stdexcept>
#include "affichage.hpp"

#include "devis.hpp" // validerLigne (exercice 4) sera utile a lireDevis

bool lireEntier(const std::string &texte, std::int64_t &v)
{
    if (texte.empty())
    {
        return false;
    }

    std::size_t debutChiffres = 0;

    if (texte[0] == '-')
    {
        debutChiffres = 1;
    }

    if (debutChiffres == texte.size())
    {
        return false; // Le texte contenait seulement "-"
    }

    for (std::size_t i = debutChiffres; i < texte.size(); ++i)
    {
        if (texte[i] < '0' || texte[i] > '9')
        {
            return false;
        }
    }

    try
    {
        std::size_t caracteresLus = 0;
        long long valeurTemporaire = std::stoll(texte, &caracteresLus);

        if (caracteresLus != texte.size())
        {
            return false;
        }

        v = static_cast<std::int64_t>(valeurTemporaire);
        return true;
    }
    catch (const std::out_of_range &)
    {
        return false;
    }
}

std::string formaterMontant(Montant m)
{
    std::string texte = std::to_string(m);
    std::size_t debutChiffres = 0;

    if (m < 0)
    {
        debutChiffres = 1; // Ne pas placer d'espace avant le signe "-"
    }

    for (std::size_t position = texte.size();
         position > debutChiffres + 3;
         position -= 3)
    {
        texte.insert(position - 3, " ");
    }

    return texte;
}

std::string aDroite(const std::string &s, std::size_t largeur)
{
    if (s.size() >= largeur)
    {
        return s;
    }

    return std::string(largeur - s.size(), ' ') + s;
}

std::string aGauche(const std::string &s, std::size_t largeur)
{
    if (s.size() >= largeur)
    {
        return s;
    }

    return s + std::string(largeur - s.size(), ' ');
}

std::string afficherTotaux(const Totaux &t, bool exonere)
{
    std::string resultat;
    std::string libelleTva =
        exonere ? "TVA (exonere)" : "TVA 19,25 %";

    resultat += aGauche("Total HT brut", 22) + aDroite(formaterMontant(t.htBrut), 12) + "\n";

    resultat += aGauche("Remise", 22) + aDroite(formaterMontant(-t.remise), 12) + "\n";

    resultat += aGauche("Net HT", 22) + aDroite(formaterMontant(t.htNet), 12) + "\n";

    resultat += aGauche(libelleTva, 22) + aDroite(formaterMontant(t.tva), 12) + "\n";

    resultat += aGauche("Total TTC", 22) + aDroite(formaterMontant(t.ttc), 12) + "\n";

    return resultat;
}

bool lireDevis(std::istream &in, Devis &d, std::vector<std::string> &erreurs)
{
    // TODO : voir l'annexe A du sujet (format du fichier et liste des messages).
    //        Utilisez std::getline, decouper() (fourni), lireEntier(), validerLigne().
    (void)in;
    d = Devis();
    erreurs.clear();
    erreurs.push_back("A FAIRE");
    return false;
}
