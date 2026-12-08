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
    d = Devis();
    erreurs.clear();

    std::string ligne;
    std::size_t numeroLigne = 0;
    bool clientValide = false;

    while (std::getline(in, ligne))
    {
        ++numeroLigne;

        // getline retire '\n', mais peut laisser le '\r' d'une fin de ligne Windows.
        if (!ligne.empty() && ligne.back() == '\r')
        {
            ligne.pop_back();
        }

        // Les lignes vides et les commentaires comptent dans la numérotation,
        // mais ne sont pas interprétés comme des instructions.
        if (ligne.empty() || ligne[0] == '#')
        {
            continue;
        }

        std::vector<std::string> champs = decouper(ligne, ';');
        const std::string &motCle = champs[0];

        auto signaler = [&](const std::string &motif)
        {
            erreurs.push_back(
                "ligne " + std::to_string(numeroLigne) + " : " + motif);
        };

        if (motCle == "CLIENT")
        {
            std::size_t separateur = ligne.find(';');
            std::string nom = separateur == std::string::npos
                                  ? ""
                                  : ligne.substr(separateur + 1);

            if (nom.empty())
            {
                signaler("nom de client vide");
            }
            else if (clientValide)
            {
                signaler("client deja defini");
            }
            else
            {
                d.client = nom;
                clientValide = true;
            }

            continue;
        }

        if (motCle == "SECTION")
        {
            std::size_t separateur = ligne.find(';');
            std::string titre = separateur == std::string::npos
                                    ? ""
                                    : ligne.substr(separateur + 1);

            if (titre.empty())
            {
                signaler("titre de section vide");
            }
            else
            {
                Section section;
                section.titre = titre;
                d.sections.push_back(section);
            }

            continue;
        }

        if (motCle == "FOURNITURE" || motCle == "MAINOEUVRE")
        {
            if (champs.size() != 5)
            {
                signaler("nombre de champs incorrect (attendu 5)");
                continue;
            }

            if (d.sections.empty())
            {
                signaler("ligne hors section");
                continue;
            }

            Ligne l;
            l.designation = champs[1];

            if (motCle == "FOURNITURE")
            {
                std::int64_t quantite = 0;
                std::int64_t prix = 0;

                if (!lireEntier(champs[3], quantite))
                {
                    signaler("entier invalide : '" + champs[3] + "'");
                    continue;
                }

                if (!lireEntier(champs[4], prix))
                {
                    signaler("entier invalide : '" + champs[4] + "'");
                    continue;
                }

                l.genre = Genre::Fourniture;
                l.unite = champs[2];
                l.quantite = quantite;
                l.personnes = 1;
                l.prixUnitaire = prix;
            }
            else
            {
                std::int64_t jours = 0;
                std::int64_t personnes = 0;
                std::int64_t prixJournalier = 0;

                if (!lireEntier(champs[2], jours))
                {
                    signaler("entier invalide : '" + champs[2] + "'");
                    continue;
                }

                if (!lireEntier(champs[3], personnes))
                {
                    signaler("entier invalide : '" + champs[3] + "'");
                    continue;
                }

                if (!lireEntier(champs[4], prixJournalier))
                {
                    signaler("entier invalide : '" + champs[4] + "'");
                    continue;
                }

                l.genre = Genre::MainOeuvre;
                l.unite = "j";
                l.quantite = jours;
                l.personnes = personnes;
                l.prixUnitaire = prixJournalier;
            }

            std::string motif;

            if (!validerLigne(l, motif))
            {
                signaler(motif);
                continue;
            }

            d.sections.back().lignes.push_back(l);
            continue;
        }

        if (motCle == "REMISE")
        {
            if (champs.size() != 2)
            {
                signaler("nombre de champs incorrect (attendu 2)");
                continue;
            }

            std::int64_t remise = 0;

            if (!lireEntier(champs[1], remise))
            {
                signaler("entier invalide : '" + champs[1] + "'");
                continue;
            }

            if (remise < 0 || remise > 10000)
            {
                signaler("remise invalide");
                continue;
            }

            d.remiseCentiemes = remise;
            continue;
        }

        if (motCle == "TVA")
        {
            if (champs.size() != 2)
            {
                signaler("nombre de champs incorrect (attendu 2)");
            }
            else if (champs[1] == "OUI")
            {
                d.exonere = false;
            }
            else if (champs[1] == "NON")
            {
                d.exonere = true;
            }
            else
            {
                signaler("valeur TVA invalide (OUI ou NON)");
            }

            continue;
        }

        signaler("mot-cle inconnu : " + motCle);
    }

    if (!clientValide)
    {
        erreurs.push_back("client manquant");
    }

    return erreurs.empty();
}
