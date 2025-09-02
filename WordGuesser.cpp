// Word Guesser Game -- By Tanner Halpin
// This project was made in Visual Studio. Use C++17 or higher. The goal of this game is to guess the randomly generated word, in which all the letters have been replaced by blank spaces
// Version 1.0.0. Last update: August 20, 2025

#include <iostream>
#include "Random.h"
#include <vector>

namespace WordList
{
	std::vector<std::string> wordList{ "mystery", "brocolli", "account", "almost", "spaghetti", "opinion", "beautiful", "distance", "luggage" };
}

static void ignoreLine()
{
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static std::string getRandWord()
{
	return WordList::wordList[Random::get(0, static_cast<std::vector<std::string, std::allocator<std::string>>::size_type>(WordList::wordList.size()) - 1)];
}

class Session
{
private:
	const std::string& m_word = getRandWord();
	std::vector<std::string> m_display;

public:

	const std::string_view getWord() const { return m_word; }

	void guessWord(std::string word) 
	{
		if (word == m_word)
		{
			std::cout << "You guessed correctly. The word is: " << m_word << "\n";
			std::exit(0);
		}
		else
		{
			std::cout << "Incorrect word guess. Try again:\n";
		}
	}

	std::vector<std::string> hiddenAnswer()
	{
		std::vector<std::string> theAnswer;
		for (size_t i = 0; i < m_word.length(); i++)
		{
			theAnswer.push_back(m_word.substr(i, 1));
		}
		return theAnswer;
	}

	bool foundLetter(char letter)
	{
		std::vector answer = hiddenAnswer();
		for (size_t j = 0; j < std::size(answer); j++)
		{
			std::string str(1, letter);
			if (str == answer[j])
			{
				return true;
			}
		}
		return false;
	}

	Session()
	{
		for (size_t i = 0; i < m_word.length(); i++)
		{
			m_display.push_back("_");
		}
	}
	~Session() { std::cout << "\nGame over. The word was: " << m_word; }

	void guessLetters(int guesses)
	{
		std::vector answer = hiddenAnswer();

		while (guesses != 0)
		{
			char letter;

			std::cout << "\nEnter your next letter (You have " << guesses << " guesses left). Enter '!' to guess the whole word: ";
			std::cin >> letter;

			if (letter != 33 && (letter < 'a' || letter > 'z'))
			{
				std::cout << "That wasn't a valid input. Try again.\n ";
				++guesses;
				std::cin.clear();
				ignoreLine();
			}
			else if (letter >= 'a' || letter <= 'z')
			{
				std::cout << "You guessed: " << letter << "\n";
			}

			if (letter == 33)
			{
				std::string word;
				std::cout << "Guess the whole word: ";
				std::cin >> word;
				guessWord(word);
			}

			for (size_t j = 0; j < std::size(answer); j++)
			{
				std::string str(1, letter);
				if (str == answer[j])
				{
					std::cout << "The letter " << letter << " has been found at index " << j << "\n";
					m_display[j] = answer[j];
				}

				else if (!foundLetter(letter))
				{
					std::cout << "\nThat letter was not found\n";
					guesses--;
					break;
				}
			}

			std::cout << "Word: ";
			for (auto& i : m_display)
			{
				std::cout << i;
			}
			std::cout << "\n";
		}
	}
};

int main()
{
	std::cout << "Welcome to Word Guesser\n";
	std::cout << "To win: guess the word.  To lose: run out of guesses.\n";
	Session session;

	/* Answer to the round
	std::vector<std::string> letters = session.hiddenAnswer();
	for (auto& i : letters)
	{
		std::cout << i << ", ";
	}
	*/

	int guesses;
	std::cout << "Enter how many guesses to try: ";
	std::cin >> guesses;
	session.guessLetters(guesses);

	return 0;

}
