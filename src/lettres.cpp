// lettres.cpp -- EXERCICE 3 : A COMPLETER (lire lettres.hpp, qui contient les specifications)
#include "lettres.hpp"

namespace
{

    // Tables fournies (inutile de les retaper).
    const char *const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                    "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                    "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
    const char *const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

    // Suggestion de decoupage (a vous de decider) :
    //   std::string sousCent(int n, bool final);    // 1..99
    //   std::string sousMille(int n, bool final);   // 1..999
    // 'final' vaut true si le groupe est le DERNIER mot du nombre : « quatre-vingts » et « deux cents »
    // prennent un 's' seulement a la fin, et jamais devant « mille ».
    std::string sousCent(int n, bool final)
    {
        if (n < 20)
        {
            return UNITES[n];
        }

        if (n < 70)
        {
            int dizaine = n / 10;
            int unite = n % 10;

            if (unite == 0)
            {
                return DIZAINES[dizaine];
            }

            if (unite == 1)
            {
                return std::string(DIZAINES[dizaine]) + " et un";
            }

            return std::string(DIZAINES[dizaine]) + "-" + UNITES[unite];
        }

        if (n < 80)
        {
            if (n == 71)
            {
                return "soixante et onze";
            }

            return std::string("soixante-") + UNITES[n - 60];
        }

        int reste = n - 80;

        if (reste == 0)
        {
            return std::string("quatre-vingt") + (final ? "s" : "");
        }

        return std::string("quatre-vingt-") + UNITES[reste];
    }
    std::string sousMille(int n, bool final)
    {
        if (n < 100)
        {
            return sousCent(n, final);
        }

        int centaines = n / 100;
        int reste = n % 100;

        std::string resultat;

        if (centaines == 1)
        {
            resultat = "cent";
        }
        else
        {
            resultat = std::string(UNITES[centaines]) + " cent";
        }

        if (reste == 0)
        {
            if (centaines > 1 && final)
            {
                resultat += "s";
            }
            return resultat;
        }

        return resultat + " " + sousCent(reste, final);
    }
} // namespace

std::string enLettres(std::int64_t n)
{
    if (n < 0 || n > 999999)
    {
        return "";
    }

    if (n == 0)
    {
        return "zero";
    }

    if (n < 1000)
    {
        return sousMille(static_cast<int>(n), true);
    }

    int milliers = static_cast<int>(n / 1000);
    int reste = static_cast<int>(n % 1000);

    std::string resultat;

    if (milliers == 1)
    {
        resultat = "mille";
    }
    else
    {
        resultat = sousMille(milliers, false) + " mille";
    }

    if (reste != 0)
    {
        resultat += " " + sousMille(reste, true);
    }

    return resultat;
}

std::string montantEnLettres(Montant n)
{
    if (n < 0)
    {
        return "";
    }

    std::string nombre = enLettres(n);

    if (nombre.empty())
    {
        return "";
    }

    if (n == 0 || n == 1)
    {
        return nombre + " franc CFA";
    }

    return nombre + " francs CFA";
}
