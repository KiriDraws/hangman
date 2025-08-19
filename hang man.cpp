#include <iostream>
#include <string>
#include <vector>
#include <ctime>

// Vectorii "wordsEasy", "wordsMid" si "wordsHard" sunt folositi pentru furnizarea listelor de cuvinte pentru fiecare dificultate
std::vector<std::string> wordsEasy = { "apple", "pear", "dog", "cat" };
std::vector<std::string> wordsMid = { "computer", "monitor", "console", "tablet" };
std::vector<std::string> wordsHard = { "discombobulate", "pontificate", "onomatopoeia", "worcestershire" };

// Folosim clasa "Hangman" pentru organizarea datelor si functiilor
class Hangman
{
public:
	// Variabila "score" este folosita pentru a determina dificultatea curenta
	int score = 0;

	// Functia "startGame" este cea care se ocupa cu implementarea jocului in sine
	void startGame(std::vector<std::string>& difficulty);

private:
	// Functia "randomWord" returneaza un cuvant ales la intamplare din lista de cuvinte furnizata
	std::string& randomWord(std::vector<std::string>& words)
	{
		// Folosind functia "rand()" si operatia modulo, cuvantul returnat din vector va fi ales la intamplare
		return words[rand() % words.size()];
	}

}hangman;

void Hangman::startGame(std::vector<std::string>& difficulty)
{
	std::string target_word = randomWord(difficulty); // Variabila "target_word" reprezinta cuvantul ce trebuie ghicit, acesta fiind initializat folosindu-se functia "randomWord"
	std::string guess_word = target_word; // Variabila "guess_word" este folosita pentru gestionarea incercarilor jucatorului, si este initializata cu "target_word" pentru a avea aceeasi lungime ca acesta

	// Aceasta instructiune "for" inlocuieste toate literele cuvantului cu caracterul '_'
	for (int i = 0; i < target_word.length(); ++i)
	{
		guess_word[i] = '_';
	}

	// Variabila "tries" gestioneaza numarul de incercari ramase si este initializata cu 6
	int tries = 6;
	// Variabila "guess" stocheaza incercarea citita de la tastatura
	char guess;

	// Verificarea incercarii se face folosind urmatoarea instructiune "while"
	while (true)
	{
		// Afisam mai intai numarul de incercari ramase si formatul cuvantului de ghicit, dupa care utilizatorul isi introduce incercarea
		std::cout << "\nNumber of tries: " << tries << '\n';
		std::cout << guess_word << '\n';
		std::cout << "Enter your guess:\n";
		std::cin >> guess;

		// Folosind functia "find()", verificam daca litera ghicita se afla in cuvant 
		if (target_word.find(guess) != std::string::npos)
		{
			// Daca da, parcurgem intreg cuvantul de ghicit si inlocuim caracterul '_' cu litera corespunzatoare in "guess_word"
			// Cele doua variabile avand acelasi numar de caractere, putem sa folosim aceeasi pozitie 'j'
			for (int j = 0; j < guess_word.length(); ++j)
			{
				if (target_word[j] == guess)
				{
					guess_word[j] = guess;
				}
			}

			// In cazul in care cele doua cuvinte sunt identice, inseamna ca runda a fost castigata
			// Afisam un mesaj corespunzator si trecem la urmatoarea dificultate, iterand variabila "score"
			if (target_word == guess_word)
			{
				std::cout << "\nNumber of tries: " << tries << '\n';
				std::cout << guess_word << '\n';
				std::cout << "Round won! The word was " << target_word << '\n';
				std::cout << "Onto the next round!\n\n";
				score++;
				break;
			}
		}
		else {
			// In cazul in care litera nu a fost gasita in cuvant, decrementam numarul de incercari
			--tries;
		}
		// Daca utilizatorul ramane fara incercari, runda este pierduta si aplicatia se opreste
		if (tries <= 0)
		{
			std::cout << "Number of tries: 0\n";
			std::cout << guess_word << '\n';
			std::cout << "Round lost! The word was " << target_word << "\n\n";
			break;
		}

	}
}

int main()
{
	// Functia "srand()" initializeaza seed-ul folosit pentru functia "rand()", folosindu-se de timpul curent in secunde pentru valoarea sa
	srand(time(0));
	// Afisam titlul jocului si incepem programul cu dificultatea usoara
	std::cout << "H A N G M A N\n";
	hangman.startGame(wordsEasy);

	// Daca "score" a devenit 1, inseamna ca runda precedenta a fost castigata si putem trece la dificultatea medie
	if (hangman.score == 1)
		hangman.startGame(wordsMid);

	// Daca "score" a devenit 2, inseamna ca runda precedenta a fost castigata si putem trece la dificultatea grea
	if (hangman.score == 2)
		hangman.startGame(wordsHard);

	return 0;
}