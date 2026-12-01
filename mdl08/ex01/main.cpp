#include <iostream>
#include <string>
#include "iter.hpp"

/* ---------- fonctions à passer à iter ---------- */

// Fonction template qui LIT seulement -> référence const
template <typename T>
void	print(T const & x)
{
	std::cout << x << " ";
}

// Fonction normale qui MODIFIE -> référence non-const
void	increment(int & x)
{
	x++;
}

// Fonction normale qui MODIFIE des strings
void	shout(std::string & s)
{
	s += "!";
}

/* ---------- tests ---------- */

int	main(void)
{
	// 1. Tableau d'int + fonction qui modifie
	std::cout << "=== 1. int[] + increment ===" << std::endl;
	int	tab[5] = {1, 2, 3, 4, 5};

	std::cout << "avant : ";
	for (size_t i = 0; i < 5; i++)
		std::cout << tab[i] << " ";
	std::cout << std::endl;

	::iter(tab, 5, increment);

	std::cout << "apres : ";
	for (size_t i = 0; i < 5; i++)
		std::cout << tab[i] << " ";
	std::cout << "  (attendu : 2 3 4 5 6)" << std::endl;

	// 2. Tableau d'int NON const + fonction template const
	std::cout << std::endl << "=== 2. int[] + print<int> ===" << std::endl;
	::iter(tab, 5, print<int>);
	std::cout << "  (attendu : 2 3 4 5 6)" << std::endl;

	// 3. Tableau de strings : modif puis lecture
	std::cout << std::endl << "=== 3. std::string[] + shout puis print ===" << std::endl;
	std::string	strs[3] = {"salut", "les", "templates"};

	::iter(strs, 3, shout);
	::iter(strs, 3, print<std::string>);
	std::cout << "  (attendu : salut! les! templates!)" << std::endl;

	// 4. Tableau CONST + fonction qui lit
	std::cout << std::endl << "=== 4. const int[] + print<int> ===" << std::endl;
	int const	ctab[3] = {42, 21, 7};

	::iter(ctab, 3, print<int>);
	std::cout << "  (attendu : 42 21 7)" << std::endl;

	// 5. Tableau de taille 0 : ne doit rien faire, ni crasher
	std::cout << std::endl << "=== 5. taille 0 ===" << std::endl;
	::iter(tab, 0, print<int>);
	std::cout << "(rien ne doit s'afficher avant cette ligne)" << std::endl;

	// 6. DOIT NE PAS COMPILER : modifier un tableau const.
	//    Décommente pour vérifier que le compilateur refuse.
	// ::iter(ctab, 3, increment);

	return (0);
}
