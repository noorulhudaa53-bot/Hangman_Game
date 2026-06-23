//Hangman Game

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <sstream>
using namespace std;

//Function declarations

void greet();
void display_misses(int misses);
void display_status(vector<char> incorrect, string answer);
void end_game(string answer, string codeword);
string get_hint(string codeword, string answer);

int main()
{
	greet();

	//List of words to choose from
	
	vector<string> wordList;
	wordList.push_back("programming");
	wordList.push_back("cybersecurity");
	wordList.push_back("organization");
	wordList.push_back("communication");
	wordList.push_back("intelligence");
	
	//Selection of a random word
	srand(static_cast<unsigned>(time(0)));
	int randomIndex= rand() % wordList.size();
	string codeword=wordList[randomIndex];
	string answer(codeword.length(), '_');
	
	int misses=0;
	vector<char> incorrect;
	bool guess= false;
	char letter;
	
	//Main game loop
	while(answer!=codeword && misses<7)
	{
		display_misses(misses);
		display_status(incorrect, answer);
		
		cout<<"\n\nPlease enter your guess: ";
		cin>>letter;
		
		//Check for hint request
		if(letter=='*')
		{
			string hint=get_hint(codeword, answer);
			cout<<"Hint: "<<hint<<endl;
			continue;    //Continue to the next itteration of the loop
		}
		
		//Check if the guessed letter is in the codeword
		for(int i=0; i<codeword.length(); i++)
		{
			if(letter==codeword[i])
			{
				answer[i]=letter;
				guess=true;
			}
		}
		//Provide feedback to the user
		if(guess)
		{
			cout<<"\nCorrect!\n";
		}
		else
		{
			cout<<"\nIncorrect! Another portion of the person has been drawn.\n";
			incorrect.push_back(letter);
			misses++;
		}
		guess=false;
	}
	//End of game
	 end_game(answer, codeword);
	
	return 0;
}


//Function to display the initial greetings and provide instructions
void greet()
{
	cout<<"===================\n";
	cout<<"Hangman: The Game\n";
	cout<<"===================\n";
	cout<<"Instructions: You have to save the person from being hanged by guessing the letters in the codeword.\n";
	cout<<"If you to want to get hint please enter *\n";
}

//Function to display the initial hangman state and subsequent misses
void display_misses(int misses)
{
	//Display the hangman figure based on the number of misses
	if(misses==0)
	{
	cout<<"  +---+ \n";
	cout<<"  |   | \n";
	cout<<"      | \n";
	cout<<"      | \n";
	cout<<"      | \n";
	cout<<"      | \n";
	cout<<" =========\n";	
	}
	else if(misses==1)
	{
	cout<<"  +---+ \n";
	cout<<"  |   | \n";
	cout<<"  O   | \n";
	cout<<"      | \n";
	cout<<"      | \n";
	cout<<"      | \n";
	cout<<" =========\n";	
	}
	else if(misses==2)
	{
	cout<<"  +---+ \n";
	cout<<"  |   | \n";
	cout<<"  O   | \n";
	cout<<" /    | \n";
	cout<<"      | \n";
	cout<<"      | \n";
	cout<<" =========\n";	
	}
	else if(misses==3)
	{
	cout<<"  +---+ \n";
	cout<<"  |   | \n";
	cout<<"  O   | \n";
	cout<<" /|   | \n";
	cout<<"      | \n";
	cout<<"      | \n";
	cout<<" =========\n";	
	}
	else if(misses==4)
	{
	cout<<"  +---+ \n";
	cout<<"  |   | \n";
	cout<<"  O   | \n";
	cout<<" /|\\  | \n";
	cout<<"      | \n";
	cout<<"      | \n";
	cout<<" =========\n";	
	}
	else if(misses==5)
	{
	cout<<"  +---+ \n";
	cout<<"  |   | \n";
	cout<<"  O   | \n";
	cout<<" /|\\  | \n";
	cout<<" /    | \n";
	cout<<"      | \n";
	cout<<" =========\n";	
	}
	else if(misses==6)
	{
	cout<<"  +---+ \n";
	cout<<"  |   | \n";
	cout<<"  O   | \n";
	cout<<" /|\\  | \n";
	cout<<" / \\  | \n";
	cout<<"      | \n";
	cout<<" =========\n";	
	}	
	
}

//Function to display the current status of incorrect guesses and the codeword
void display_status(vector<char> incorrect, string answer)
{
	cout<<"Incorrect Guesses: \n";
	
	//Display incorrect guesses
	for(int i=0; i<incorrect.size(); i++)
	{
		cout<<incorrect[i]<<" ";
	}
	
	cout<<"\nCodeword:\n";
	
	//Display the current state of codeword
	for(int i=0; i<answer.length(); i++)
	{
	cout<<answer[i]<<" ";
	}
}
    
    //Function to provide a hint to the user
string get_hint(string codeword, string answer)
{
	for(int i=0; i<codeword.length(); i++)
	{
		if(answer[i]=='_')
		{
			answer[i]==codeword[i];
			//Generate and return a hint letter
			stringstream hintStream;
			hintStream<<"Hint: The letter at position "<<(i+1)<<" is '"<<codeword[i]<<"'.";
			return hintStream.str();
		}
	}
	return "Hint: All letters are already revealed!";	
}
  //Function to end the game and display the result
void end_game(string answer, string codeword)
{
	//Display victory or defeat message
	if(answer==codeword)
	{
		cout<<"Hurray! You saved the person from being hanged!\n";
		cout<<"Congratulations!";
	}
	else
	{
		cout<<"Oh no! The man is hanged\n";
	}
}

