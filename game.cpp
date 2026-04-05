/* =========================================================================
   FAC1003 Game Development Project
   Name: Point of Order

   Description:
   A text-based detective mystery game where the player investigates a
   student's mysterious death. The player must navigate campus locations,
   solve puzzles, and collect clues to confront suspects.

   How to Play:
   Follow the on-screen prompts by entering the number corresponding to
   your choice or typing the answers to specific text-based puzzles.

   Have fun!
   ========================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

// Declaring global variables
int location_choice;
int choice;
int i, j;
int numClues = 0;
int solutionFin;

// Declaring boolean variables to track clue collection and confrontation status
bool clueFiles_found = false;
bool clueFiles_solved = false;
bool clueLedger_found = false;
bool clueLedger_solved = false;
bool clueRecorder_found = false;
bool clueRecorder_solved = false;
bool confrontation_done = false;
bool digitCode = false;

// Declaring pointers (Input variables)
int* ploc = &location_choice;
int* pchoice = &choice;

// Declaring functions
void startGame();
void locationDescription(int* ploc);
void confrontSuspect(int suspectID);
void puzzleAttempt();
void puzzleScramble();
void puzzleMath();
void puzzleRiddle();
void clueInventory();
void accuseKiller();
void adminAccess();

// Declaring arrays & STL vectors
string CLUE_RECORD[] = { "Past Records" , "Club Ledger" , "Audio Recorder" };
string LOCATION_NAME[] = { "Law Faculty Archive" , "Main Library" , "Dewan Tunku Canselor" , "Varsity Lake" };
vector<string> SUSPECT_NAME = { "Ravi" , "Yasmeen" , "Jacey" };

// Helper function to convert strings to lowercase
string makeLowercase(string input) {
	for (int i = 0; i < input.length(); i++) {
		input[i] = tolower(input[i]);
	}
	return input;
}

// Starting function
void startGame()
{
	cout << "\nWelcome, Jamie. You are investigating the mysterious death of your friend, Ayden." << endl;
	cout << "\n--------------------------------------------------" << endl;
	cout << "\nSCENARIO: Investigate locations to find clues and confront suspects.\n";
}

// This function describes the location that the player has chosen and triggers the dialogue options if there is a suspect present.
void locationDescription(int* ploc)
{
	if (*ploc == 1) // RAVI / LAW FACULTY ARCHIVE
	{
		cout << "You enter the Law Faculty Archive. " << endl;
		cout << "1. Talk to Ravi" << endl;
		cout << "2. Archives Room" << endl;
		cout << "\nEnter your choice : ";
		cin >> *pchoice;

		// Input validation to handle failed input and prevent infinite loops. This is used for all input prompts in the game.
		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			*pchoice = 0;
		}
		else {
			cin.ignore(10000, '\n');
		}
		cout << endl;

		switch (*pchoice)
		{
		case 1:
			cout << "--- DIALOGUE: What do you say to Ravi? ---\n";
			cout << "You see Ravi actively wandering about the Law Faculty Hall. What should I ask him?\n";
			cout << "1. Ask directly about the argument: \"Tell me about your fight with Ayden.\"\n";
			cout << "2. Use a subtle approach: \"You seem distressed, Ravi. Anything else bothering you?\"\n";
			cout << "3. Challenge his alibi: \"Where exactly were you the night of the incident?\"\n";

			if (clueFiles_found == true)
			{
				if (clueFiles_solved == false)
				{
					cout << "4. Present him the Past Records: \"This looks like a record of your father's disbarment. Were you trying to get rid of it?\"\n";
					cout << "\nEnter your choice (1-4): ";
				}
				else
				{
					cout << "\nEnter your choice (1-3): ";
				}
			}
			else
			{
				cout << "\nEnter your choice (1-3): ";
			}

			cin >> *pchoice;

			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				*pchoice = 0;
			}
			else {
				cin.ignore(10000, '\n');
			}

			if (*pchoice > 0 && *pchoice <= 4)
			{
				if (*pchoice == 4 && (clueFiles_found == false || clueFiles_solved == true))
				{
					cout << "\nNot a valid option!" << endl;
				}
				else if (*pchoice >= 1 && *pchoice <= 3)
				{
					cout << "\n[Ravi responds:]" << endl;
				}

				if (*pchoice == 1) {
					cout << "Ravi: \"It was a heated debate that spilled over, nothing more. Ayden liked to push buttons, and I let him get to me. But I'm a debater, Jamie - we use words to win, not violence.\"" << endl;
				}
				else if (*pchoice == 2) {
					cout << "Ravi: \"There's a lot of pressure on me to succeed, Jamie. More than you know. Ayden's death... it just makes everything more complicated. I can't afford any mistakes.\"" << endl;
				}
				else if (*pchoice == 3) {
					cout << "Ravi: \"I was studying alone. I don't have a witness to vouch for me, but that doesn't make me a killer. I had no reason to end his life - he was just a rival.\"" << endl;
				}
				else if (*pchoice == 4 && clueFiles_found == true) {
					if (clueFiles_solved == false)
					{
						cout << "Ravi: (Ravi tenses up) \"So... you found out. Yes, I was the one who tore that paper. He threaten me, Jamie! If I didn't get to that document first, he WILL. Ayden knew, and he was going to use it to humiliate me publicly.\"" << endl;
						cout << "Ravi: \"I hated him for that, but I didn't kill him. After knowing about what I did, he went to find the original version.\"" << endl;
						cout << "Ravi: \"I went to find him to beg for mercy, but by the time I got there... someone else had already reached him, it seems.\"" << endl;
						clueFiles_solved = true;
					}
				}
			}
			else
			{
				cout << "\nNot a valid option!" << endl;
			}
			break;
		case 2:
			if (clueFiles_found == false) {
				puzzleScramble();
			}
			else {
				cout << "Jamie: \"I have no business being here.\"" << endl;
			}
			break;
		default:
			cout << "Jamie: \"That doesn't make sense right now.\"" << endl;
			break;
		}
	}
	else if (*ploc == 2) // YASMEEN / MAIN LIBRARY
	{
		cout << "You enter the Main Library. " << endl;
		cout << "1. Talk to Yasmeen" << endl;
		if (clueLedger_found == false) {
			cout << "2. Check the wooden box on the table." << endl;
		}
		cout << "\nEnter your choice : ";
		cin >> *pchoice;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			*pchoice = 0;
		}
		else {
			cin.ignore(10000, '\n');
		}
		cout << endl;

		switch (*pchoice)
		{
		case 1:
			cout << "You find Yasmeen in a secluded corner of the Main Library. She is surrounded by tall stacks of Law journals.\n";
			cout << "1. Ask about the partnership: \"You and Ayden ran the club together. Was he as difficult to work with as people say?\"\n";
			cout << "2. Inquire about the night of the incident: \"Did you see Ayden at all on the night he... died?\"\n";
			cout << "3. Observe the pile of books: (thinking) \"How can she still remain so calm despite all this?\"\n";

			if (clueLedger_found == true)
			{
				cout << "4. Present the Club Ledger: \"I found a receipt for your tuition payment. The amount matches the missing club funds exactly. Care to explain?\"\n";
				cout << "\nEnter your choice (1-4): ";
			}
			else
			{
				cout << "\nEnter your choice (1-3): ";
			}

			cin >> *pchoice;

			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				*pchoice = 0;
			}
			else {
				cin.ignore(10000, '\n');
			}

			if (*pchoice > 0 && *pchoice <= 4)
			{
				if (*pchoice == 4 && clueLedger_found == false)
				{
					cout << "\nThat's not a valid option!" << endl;
				}
				else
				{
					cout << "\n[Yasmeen responds:]" << endl;
				}

				if (*pchoice == 1) {
					cout << "Yasmeen: (She doesn't look up from her screen.) \"Ayden was... efficient. He provided the charisma, and I provided the structure. We were a professional unit, Jamie.\"" << endl;
				}
				else if (*pchoice == 2) {
					cout << "Yasmeen: \"I was in this library until the 6:00 PM closing bell. After that, I went straight back to my dorm. I have no idea where Ayden went.\"" << endl;
				}
				else if (*pchoice == 3) {
					cout << "You quickly peer through the cover pages of her 'books' that she is reading. They seem to be regular Law books." << endl;
				}
				else if (*pchoice == 4 && clueLedger_found == true) {
					cout << "\n[Yasmeen responds:]" << endl;
					cout << "Yasmeen: (She sighs deeply, rubbing her temples.) \"Fine. My family lost everything last semester. I was going to be dropped from UM. Ayden offered me a 'loan' from the club funds... in exchange for turning a blind eye to his blackmailing ring.\"" << endl;
					cout << "Jamie: \"So you protected him to protect yourself.\"" << endl;
					cout << "Yasmeen: \"I didn't kill him, Jamie! I needed him alive so the audit wouldn't happen yet!\"" << endl;
					clueLedger_solved = true;
				}
			}
			else
			{
				cout << "\nThat's not a valid option!" << endl;
			}
			break;
		case 2:
			if (clueLedger_found == false) {
				char optionOpen;
				bool loopError = true;

				cout << "You try to sneak a few peeks at the box lying on Yasmeen's desk when she is not paying attention. The wooden box has a dull colour that is mismatched with her usual aesthetics. You notice a combination lock on the face of the box." << endl;

				do {
					cout << "\nShould you open it? (y/n): ";
					cin >> optionOpen;
					cin.ignore(10000, '\n');
					cout << endl;

					if (optionOpen == 'y' || optionOpen == 'Y') {
						cout << "You feel guilty about what was about to unfold. But, you KNOW that you need to know what it was." << endl;
						puzzleAttempt();
						loopError = false;
					}
					else if (optionOpen == 'n' || optionOpen == 'N') {
						cout << "Jamie: \"I should think about it first before making a decision.\"" << endl;
						loopError = false;
					}
					else {
						cout << "\nInvalid input. Please enter 'y' or 'n'." << endl;
					}
				} while (loopError == true);
			}
			else {
				cout << "Jamie: \"I have already gotten what I need.\"" << endl;
			}
			break;
		default:
			cout << "Jamie: \"That doesn't make sense right now.\"" << endl;
			break;
		}
	}
	else if (*ploc == 3) // JACEY / DEWAN TUNKU CANSELOR
	{
		cout << "You approach Jacey." << endl;
		cout << "1. Talk to Jacey" << endl;
		if (clueRecorder_found == false) {
			cout << "2. Check her unguarded bag." << endl;
		}
		cout << "\nEnter your choice : ";
		cin >> *pchoice;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			*pchoice = 0;
		}
		else {
			cin.ignore(10000, '\n');
		}
		cout << endl;

		switch (*pchoice)
		{
		case 1:
			cout << "1. Ask directly about the partnership: \"You weren't just 'documenting' Ayden, Jacey. You were his scout. You found the secrets, and he used them. Why the sudden fallout?\"\n";
			cout << "2. Use a subtle approach: \"Being a student journalist means having access to everywhere on campus. It must be easy to stumble upon things people want to stay hidden.\"\n";
			cout << "3. Challenge her alibi: \"You were seen near the Law Faculty lounge around 11:00 PM. That's a long way from the Masscom building, isn't it?\"\n";

			if (clueRecorder_found == true)
			{
				cout << "4. Present the digital recorder: \"I found your recorder near the scene. It caught the tail end of your argument.\"\n";
				cout << "\nEnter your choice (1-4): ";
			}
			else
			{
				cout << "\nEnter your choice (1-3): ";
			}

			cin >> *pchoice;

			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				*pchoice = 0;
			}
			else {
				cin.ignore(10000, '\n');
			}

			if (*pchoice > 0 && *pchoice <= 4)
			{
				if (*pchoice == 4 && clueRecorder_found == false)
				{
					cout << "\nThat's not a valid option!" << endl;
				}
				else
				{
					cout << "\n[Jacey responds:]" << endl;
				}

				if (*pchoice == 1) {
					cout << "Jacey: (She scoffs, crossing her arms.) \"In this industry, you need a strong 'face' to get the story out. Ayden had the charisma; I had the leads. It was a professional arrangement.\"" << endl;
				}
				else if (*pchoice == 2) {
					cout << "Jacey: \"A good journalist is invisible, Jamie. I'm everywhere and nowhere. If I see something interesting, I take a note.\"" << endl;
				}
				else if (*pchoice == 3) {
					cout << "Jacey: \"I was tracking a lead on a different story-some nonsense about the Varsity Lake lighting. I didn't even know Ayden was in the building until I heard the shouting.\"" << endl;
				}
				else if (*pchoice == 4 && clueRecorder_found == true) {
					cout << "Jacey: (Her eyes widen, her 'journalist' mask slipping.) \"Give that back! You don't know what it's like... he was going to cut me out! He was going to take all the credit for the 'exposure' pieces and leave me with nothing after I did all the dirty work.\"" << endl;
					clueRecorder_solved = true;
				}
			}
			break;
		case 2:
			if (clueRecorder_found == false) {
				puzzleRiddle();
			}
			else {
				cout << "Jamie: \"I have already gotten what I need.\"" << endl;
			}
			break;
		default:
			cout << "Jamie: \"That doesn't make sense right now.\"" << endl;
			break;
		}
	}
	else if (*ploc == 4) // VARSITY LAKE
	{
		cout << "You arrive at Varsity Lake. The calm water reflects the campus lights." << endl;

		if (digitCode == false) {
			cout << "You find a strange notebook left on a bench. It has three math problems scribbled inside." << endl;
			puzzleMath();
		}
		else {
			cout << "\nJamie: \"Just a peaceful lake now. I already solved the equations I found here.\"" << endl;
		}
	}
	else
	{
		cout << "That's not a known location. Try again." << endl;
	}
}

// The following four functions are the puzzle minigames that the player must solve to obtain clues.
void puzzleScramble()
{
	string scramble1;
	string scramble2;
	string scramble3;

	string* Pscramble1 = &scramble1;
	string* Pscramble2 = &scramble2;
	string* Pscramble3 = &scramble3;

	cout << "You enter the Archive Room and find some ripped paper in a nearby bin. Perhaps, you can restore it?" << endl;
	cout << "You put together what seems like the first set of paper shreds." << endl;
	cout << "\nMinigame: Puzzle Unscrambling. Rules: Solve the scrambled letters that belongs to a sentence. There are a total of three difficulties." << endl;

	cout << "\nLevel 1 - \"...before he went GSNSIIM...\"" << endl;
	cout << "The answer is: ";
	cin >> *Pscramble1;
	cin.ignore(10000, '\n');

	if (makeLowercase(*Pscramble1) == "missing")
	{
		cout << "\nYou piece together what seems to word out \"MISSING\". There are two other pieces scattered on the floor. You pick up the next piece.\n" << endl;

		cout << "Level 2 - \"...unfit to PCECIATR law...\"" << endl;
		cout << "The answer is: ";
		cin >> *Pscramble2;
		cin.ignore(10000, '\n');

		if (makeLowercase(*Pscramble2) == "practice")
		{
			cout << "\nPRACTICE. It is incredible that you got to this far. Just one more to go!\n" << endl;

			cout << "FINAL Level - \"...use it to LAHIIMEUT me publicly.\"" << endl;
			cout << "The answer is: ";
			cin >> *Pscramble3;
			cin.ignore(10000, '\n');

			if (makeLowercase(*Pscramble3) == "humiliate")
			{
				cout << "\nYou did it! Assembling the torn pieces together, you managed to vaguely identify the paper as an old document." << endl;
				cout << "\n\n           You found a clue: Past Records\n\n" <<
					"\n[HINT!] You can review your clues at the \"Clues\" tab." << endl;

				clueFiles_found = true;
				numClues += 1;
			}
			else
			{
				cout << "\nJamie: \"'" << scramble3 << "' was so close! I'm not giving up.\"" << endl;
			}
		}
		else
		{
			cout << "\nJamie: \"This is getting tougher...'" << scramble2 << "' is definitely not the correct answer.\"" << endl;
		}
	}
	else
	{
		cout << "\nJamie: \"'" << scramble1 << "' didn't work. Let's try something else.\"" << endl;
	}
}

void puzzleMath()
{
	int solution1;
	int solution2;
	int solution3;

	int* Psolution1 = &solution1;
	int* Psolution2 = &solution2;
	int* Psolution3 = &solution3;

	cout << "\nQuestion 1: Given the walking distance from the 11th Residential College to the PASUM Block is 1 km. On a normal day, ALI is late for his 8:00 AM class. He starts from a stationary position. How fast does ALI have to travel by foot in order to reach in 10 minutes? (Give your answer in km/h to the nearest whole number)" << endl;
	cout << "Answer (in km/h): ";
	cin >> *Psolution1;

	if (cin.fail()) {
		cin.clear();
		cin.ignore(10000, '\n');
		*Psolution1 = 0;
	}
	else {
		cin.ignore(10000, '\n');
	}
	cout << endl;

	if (*Psolution1 == 6)
	{
		cout << "Was that too easy?" << endl;
		cout << "\nQuestion 2: A UM shuttle bus departs from Lingkungan Budi. The number of stops it makes is equal to the binary (base 2) logarithm of 128. How many stops is that?" << endl;
		cout << "Answer: ";
		cin >> *Psolution2;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			*Psolution2 = 0;
		}
		else {
			cin.ignore(10000, '\n');
		}
		cout << endl;

		if (*Psolution2 == 7)
		{
			cout << "A piece of cake? Let's step it up for the last question." << endl;
			cout << "\nQuestion 3: UM Campus Security is patrolling Varsity Lake. Their velocity function is v(t) = t. Find the total distance covered by solving the integral of v(t) with respect to t over the interval [0,4]." << endl;
			cout << "Answer: ";
			cin >> *Psolution3;

			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				*Psolution3 = 0;
			}
			else {
				cin.ignore(10000, '\n');
			}

			if (*Psolution3 == 8)
			{
				cout << "Jamie: \"The order does not seem to be a coincidence. It resembles a 3-digit code. I wonder where I can use this at? I should start at the Main Library.\"" << endl;
				cout << "\n[HINT!] Head over to the Main Library and check out the mysterious box." << endl;
				digitCode = true;
			}
			else
			{
				cout << "That isn't quite right." << endl;
			}
		}
		else
		{
			cout << "That isn't quite right." << endl;
		}
	}
	else
	{
		cout << "That isn't quite right." << endl;
	}
}

void puzzleRiddle()
{
	string password;
	cout << "\nYou notice Jacey's bag left unguarded. Inside is a digital recorder, but it requires a 4-letter voice-activation password to access the playback." << endl;
	cout << "A sticky note attached to it reads: 'Our university's motto states that I am the source of progress (Punca Kemajuan). I am what every student seeks in these halls. What 4-letter Malay word am I?'" << endl;
	cout << "Password: ";
	cin >> password;
	cin.ignore(10000, '\n');

	if (makeLowercase(password) == "ilmu")
	{
		cout << "\nAccess Granted. The recorder unlocks." << endl;
		cout << "\n\n           You found a clue: Audio Recorder\n\n" <<
			"\n[HINT!] You can review your clues at the \"Clues\" tab." << endl;
		clueRecorder_found = true;
		numClues += 1;
	}
	else
	{
		cout << "\nJamie: \"Incorrect password. The screen flashes red. I should try again later.\"" << endl;
	}
}

void puzzleAttempt()
{
	static int numMistakes = 0;

	if (digitCode == true)
	{
		cout << "\nThe lock can be unlocked using a 3-digit combination. It just so happens that you found one earlier!" << endl;
		cout << "\nWhat is the code: ";
		cin >> solutionFin;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			solutionFin = 0;
		}

		if (solutionFin == 678)
		{
			cout << "\nThe box unlocks." << endl;
			cout << "\n\n           You found a clue: Club Ledger\n\n" <<
				"\n[HINT!] You can review your clues at the \"Clues\" tab." << endl;
			clueLedger_found = true;
			numClues += 1;
		}
		else
		{
			if (numMistakes == 0)
			{
				cout << "The box remains locked." << endl;
				numMistakes++;
			}
			else if (numMistakes == 1)
			{
				cout << "That's not quite right. Do you want the answer?" << endl;
				cout << "\n... Remember this: SIX-SEVEN-EIGHT." << endl;
				numMistakes--;
			}
		}
	}
	else
	{
		cout << "\nYou turn it to the back. Nothing." << endl;
		cout << "Jamie: \"I'm just going to guess a number.\"" << endl;
		cout << "\nYour guess: ";
		cin >> solutionFin;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			solutionFin = 0;
		}
		cout << endl;

		if (solutionFin == 678)
		{
			cout << "\nHuh... You actually did it? I am genuinely impressed." << endl;
			cout << "The box opens to you and you see the glory of your hard work." << endl;
			cout << "\n\n           You found a clue: Club Ledger\n\n" <<
				"\n[HINT!] You can review your clues at the \"Clues\" tab." << endl;
			clueLedger_found = true;
			numClues += 1;
		}
		else
		{
			cout << "You don't always get lucky!" << endl;
		}
	}
}

// This function is triggered when the player chooses to confront the suspect. 
void confrontSuspect(int suspectID)
{
	cout << "--------------------------------------------------" << endl;
	cout << "[ FINAL CONFRONTATION: " << SUSPECT_NAME[suspectID] << " ]" << endl;

	if (clueFiles_solved && clueLedger_solved && clueRecorder_solved)
	{
		if (suspectID == 0) // RAVI
		{
			cout << "\n--- Presenting Evidence: Past Records & Audio Recorder ---" << endl;
			cout << "Jamie: \"I found the sealed records, Ravi. Ayden was blackmailing you, and Jacey's tape proves he was meeting you to 'finish this'.\"" << endl;
			cout << "Ravi: (His composure shatters) \"He deserved what he got! He was making my family a public joke! Yes, I went to meet him... but when I got to the Archive, he was already on the ground. Someone else got to him first, Jamie!\"" << endl;
		}
		else if (suspectID == 1) // YASMEEN
		{
			cout << "\n--- Presenting Evidence: Club Ledger & Audio Recorder ---" << endl;
			cout << "Jamie: \"Ayden was out of time. Jacey's tape proves he was severing ties, and the ledger proves you stole RM 3,700 for your tuition. If he went down, he was taking you with him.\"" << endl;
			cout << "Yasmeen: (Her eyes dart around, her voice trembling) \"You don't understand! My family lost everything! He promised to protect me, but then he threatened to report me to the Disciplinary Board!\"" << endl;
			cout << "Jamie: \"So you went to the Archive to silence him.\"" << endl;
			cout << "Yasmeen: (Tears well up, she clutches her arms) \"I just wanted the ledger back! We fought... I grabbed for it... and he fell! He hit his head so hard... I didn't mean to! I didn't mean for him to die!\"" << endl;
		}
		else if (suspectID == 2) // JACEY
		{
			cout << "\n--- Presenting Evidence: Past Records & Audio Recorder ---" << endl;
			cout << "Jamie: \"You found the records, and you recorded your fight. Ayden was going to cut you out and ruin your career. You had every reason to want him gone.\"" << endl;
			cout << "Jacey: (She steps back, defensive) \"I destroy reputations, Jamie, not people! I needed his downfall to be public so I could take the credit. A dead body just gets me a police interrogation. I didn't touch him!\"" << endl;
		}

		cout << "\n[ INVESTIGATION UPDATED: You have pressed the suspect for the truth. ]\n" << endl;
		confrontation_done = true;
	}
	else
	{
		cout << "\nJamie: (You stammer, realizing your logic is full of holes. You don't have enough evidence yet.)" << endl;
		cout << SUSPECT_NAME[suspectID] << ": \"Stop wasting my time, Jamie. If you have no proof of anything, leave me alone.\"" << endl;
	}
	cout << "--------------------------------------------------" << endl;
}

// This function displays the clues that the player has collected so far.
void clueInventory()
{
	cout << "Clues collected: ( " << numClues << " / 3 )" << endl;
	cout << "[HINT!] Return to the suspects once you got the clue linked to them. However, you are not required to go through the clues to proceed.\n" << endl;

	cout << "1. ";
	if (clueFiles_found) {
		cout << CLUE_RECORD[0] << endl;
	}
	else {
		cout << "?" << endl;
	}

	cout << "2. ";
	if (clueLedger_found) {
		cout << CLUE_RECORD[1] << endl;
	}
	else {
		cout << "?" << endl;
	}

	cout << "3. ";
	if (clueRecorder_found) {
		cout << CLUE_RECORD[2] << endl;
	}
	else {
		cout << "?" << endl;
	}

	if (numClues > 0)
	{
		cout << "\nSelect a clue to view: ";
		cin >> *pchoice;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			*pchoice = 0;
		}
		else {
			cin.ignore(10000, '\n');
		}

		switch (*pchoice)
		{
		case 1:
			if (clueFiles_found == true)
			{
				cout << "\nThe folder has been unlocked. The folder yielded a single sheet of heavy-bond parchment, its edges singed to a dark amber by decades of oxidation." << endl;
				cout << "\n     [OFFICIAL DOCUMENT: CONFIDENTIAL]\n     LEGAL PROFESSION DISCIPLINARY BOARD\n     Kuala Lumpur, Malaysia\n\n     Ref : DB / ORD - 7721 / ****\n\n     Date : 14 September ****\n\n     Subject : NOTICE OF STRIKING OFF THE ROLL - MR.**** VARMA";
				cout << "\n\n     TO WHOM IT MAY CONCERN,\n\n         Upon completion of the ************ conducted by the Disciplinary Committee under Section 103D of the Legal Profession Act 1976, the Board hereby finds Mr.**** Varma guilty of gross professional misconduct. Specifically, the evidence confirms that during the high - profile ************* trial, Mr.Varma intentionally suppressed exculpatory forensic evidence and engaged in the unauthorized tampering of witness testimonies to secure a favorable verdict for his firm. ***************************************************************************************. *****, the Board orders that the name of Arthur Varma be struck off the Roll of ****************** of the High Court of Malaya, effective immediately.";
				cout << "\n\n         The Committee notes with extreme prejudice that the motive for this subversion of justice appeared to be financial gain, specifically directed toward the private educational trusts of his immediate family. ****************** acknowledges Mr.Varma s prior decades of service, ***************************** unfit to practice law in any capacity within this jurisdiction. *****************************************************.......";
				cout << "\n\nThe remaining text has been severely torn off. There is nothing to read here." << endl;
				cout << "\nJamie: \"If I remember it correctly, Mr. Varma was Ravi's father before he went missing. Could this be related to his retaliation?\"" << endl;
			}
			else
			{
				cout << "\nYou haven't unlocked that yet. Check back once you got it!" << endl;
			}
			break;

		case 2:
			if (clueLedger_found == true)
			{
				cout << "\nA standard A4-sized, black faux-leather binder. On the front cover, it engraves \"University Debate Club - Accounts\". It seems to be handled with a lot of care." << endl;
				cout << "\nYou open the binder and slowly flip through every ledger record. Thankfully, it is well-organised. You immediately find a sheet of paper with the recent expenses report." << endl;
				cout << "\nTwo of which capture your eye.\n" << endl;
				cout << "              --- DEBATE CLUB LEDGER: SEMESTER 2 ---" << endl;
				cout << "                Treasurer: Yasmeen Binti Zulkifli" << endl;
				cout << "          Audit Status: PENDING (Flagged by Chairperson)" << endl;
				cout << "  DATE |         DESCRIPTION       | CATEGORY |IN(RM)| OUT(RM) | BALANCE(RM)|" << endl;
				cout << " 15 Oct| Misc. Hardware Maintenance| Expense  |  -   | 2500.00 |  **00.00   |" << endl;
				cout << " 30 Oct|  Admin Sundries (Urgent)  | Expense  |  -   | 1200.00 |  **00.00   |" << endl;
				cout << "              --------------------------------------" << endl;
				cout << "                  Total Discrepancy: RM 3,700.00\n" << endl;
				cout << "Jamie: \"These amounts are huge for 'sundries'. And look, there are no backing receipts.\"\n";
				cout << "Jamie: \"RM 3,700... that's exactly what it costs to stay enrolled in the Law program. Yasmeen didn't just move money; she paid her tuition with it.\"\n";
			}
			else
			{
				cout << "\nYou haven't unlocked that yet. Check back once you got it!" << endl;
			}
			break;

		case 3:
			if (clueRecorder_found == true)
			{
				cout << "A compact, silver recorder. The screen is slightly worn. You play the only audio file on screen, labeled 'FILE_001.mp3'." << endl;
				cout << "\n     [TRANSCRIPT: FILE_001.MP3]\n     Date: October 31st\n     Location: Law Faculty Hallway\n     Duration: 02:14\n     The audio plays-" << endl;
				cout << "\n          [00:05] Jacey: \"...just stop for a second, Ayden! I've been digging through the University's disciplinary archives for three weeks. I m the one who found 'that' file. I'm the one who ...-\"" << endl;
				cout << "\n          [00:22] Ayden: (Laughing coldly) \"Jacey, look at yourself. You're a student journalist for a campus bulletin that nobody reads. Without me, these files are just dusty paper.\"" << endl;
				cout << "\n          [00:43] Jacey: \"You're not 'using' them for a story, Ayden. You're using them for ....\"" << endl;
				cout << "\n          [01:03] Ayden: \"You go to the Dean, and I'll tell them you broke into the restricted archives to get that info. You'll be ..... We had a deal : ... Don't get greedy.\"" << endl;
				cout << "\n          [01:35] Jacey: (Voice rising, shaking) \"You think I'm scared of you? I have the originals, Ayden! I'll sink your reputation right along with theirs. If I don't ... get the credit ... I'm done being your ...\"" << endl;
				cout << "\n          [01:57] Ayden: \"Then you're ... Stay out of the Archive tonight, Jacey. I'm meeting Ravi to finish this. If I see your face there, I'll make sure your 'journalism career' ends in ....\"" << endl;
				cout << "\nThe audio recording ends with a loud slam followed by a high frequency noise." << endl;
				cout << "\nJamie: \"This should be it. Now, time to confront Jacey about this.\"" << endl;
			}
			else
			{
				cout << "\nYou haven't unlocked that yet. Check back once you got it!" << endl;
			}
			break;

		default:
			cout << "\nClue does not exist!" << endl;
			break;
		}
	}
	else
	{
		cout << "\n--You have not collected any clues--" << endl;
	}
}

// This function is triggered when the player has collected all the clues and chooses to determine the killer.
void accuseKiller()
{
	int suspectChoice;
	bool validChoice = false;

	cout << "\n--------------------------------------------------" << endl;
	cout << "[ THE FINAL VERDICT ]" << endl;
	cout << "Jamie: \"I have all the pieces. I know who got to Ayden first.\"" << endl;

	do {
		cout << "\nWho is the killer?" << endl;
		for (int i = 0; i < SUSPECT_NAME.size(); i++)
		{
			cout << i + 1 << ". " << SUSPECT_NAME[i] << endl;
		}

		cout << "\nEnter your choice (1-3): ";
		cin >> suspectChoice;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			suspectChoice = 0;
		}
		else {
			cin.ignore(10000, '\n');
		}

		if (suspectChoice == 2)
		{
			cout << "\n--- ACCUSING YASMEEN ---" << endl;
			cout << "Jamie: \"It was you, Yasmeen. You didn't kill him to stop the blackmail... you killed him because he was going to expose the embezzled funds to save himself!\"" << endl;
			cout << "Yasmeen: (Her calm, calculated demeanor shatters) \"He gave me no choice, Jamie! I did all the heavy lifting for the club, and he was going to throw me to the Disciplinary Board just to save his own skin!\"" << endl;
			cout << "\n[ TRUE ENDING: You have successfully identified the killer and solved the mystery of Universiti Malaya! ]" << endl;
			validChoice = true; // Breaks the loop
		}
		else if (suspectChoice == 1 || suspectChoice == 3)
		{
			cout << "\n--- ACCUSING " << SUSPECT_NAME[suspectChoice - 1] << " ---" << endl;
			cout << "Jamie: \"It was you!\"" << endl;
			cout << SUSPECT_NAME[suspectChoice - 1] << ": \"Are you crazy, Jamie? I was furious with him, but I'm not a murderer!\"" << endl;
			cout << "\n[ BAD ENDING: Your logic was flawed. The real killer got away... ]" << endl;
			validChoice = true; // Breaks the loop
		}
		else
		{
			cout << "\nInvalid choice. Please select 1, 2, or 3." << endl;
		}
	} while (!validChoice); // Loop continues until a valid ending is triggered

	cout << "--------------------------------------------------" << endl;
}

// This function unlocks all clues. Useful for debugging or testing purposes.
void adminAccess()
{
	cout << "Welcome [ADMIN]. All access has been given." << endl;
	cout << "\n'clueFiles_found': UNLOCKED\n'clueFiles_solved': UNLOCKED\n'clueLedger_found': UNLOCKED\n'clueLedger_solved': UNLOCKED\n'clueRecorder_found': UNLOCKED\n'clueRecorder_found': UNLOCKED" << endl;
	clueFiles_found = true;
	clueFiles_solved = true;
	clueLedger_found = true;
	clueLedger_solved = true;
	clueRecorder_found = true;
	clueRecorder_solved = true;
	numClues = 3;
}

// Main function
int main()
{
	startGame();
	*pchoice = 0;

	do {
		if (!clueFiles_solved || !clueLedger_solved || !clueRecorder_solved)
		{
			cout << endl;
			for (i = 0; i < SUSPECT_NAME.size(); i++)
			{
				cout << "OBJECTIVE: Confront " << SUSPECT_NAME[i] << " at " << LOCATION_NAME[i] << ". ";

				if (i == 0 && clueFiles_solved == true) {
					cout << "  --COMPLETED--";
				}
				else if (i == 1 && clueLedger_solved == true) {
					cout << "      --COMPLETED--";
				}
				else if (i == 2 && clueRecorder_solved == true) {
					cout << "--COMPLETED--";
				}

				cout << endl;
			}
			cout << "\n--------------------------------------------------";
		}

		if (clueFiles_solved && clueLedger_solved && clueRecorder_solved && !confrontation_done)
		{
			int confChoice;
			cout << "\nYou have all the evidence. It's time to press a suspect for the truth." << endl;
			cout << "Who do you want to confront?" << endl;

			for (int k = 0; k < SUSPECT_NAME.size(); k++)
			{
				cout << k + 1 << ". " << SUSPECT_NAME[k] << endl;
			}

			cout << "\nEnter your choice (1-3): ";
			cin >> confChoice;

			if (cin.fail()) {
				cin.clear();
				cin.ignore(10000, '\n');
				confChoice = 0;
			}
			else {
				cin.ignore(10000, '\n');
			}

			if (confChoice >= 1 && confChoice <= 3) {
				confrontSuspect(confChoice - 1);
			}
			else {
				cout << "\nInvalid choice. Please select either '1', '2', or '3'." << endl;
				cout << "\n--------------------------------------------------" << endl;
				cout << "\n[OBJECTIVE] Make your final decision of the culprit!" << endl;
				cout << "\n--------------------------------------------------";
			}
		}
		else if (!confrontation_done)
		{
			cout << "\nJamie: \"I need more evidence to proceed.\"\n";
		}

		cout << "\n1. Search for more clues\n";
		cout << "2. View your clues\n";
		cout << "3. Determine the killer\n";
		cout << "4. End investigation\n";
		cout << "\nEnter your choice: ";

		cin >> *pchoice;

		if (cin.fail())
		{
			cin.clear();
			cin.ignore(10000, '\n');
			*pchoice = 0;
		}
		else
		{
			cin.ignore(10000, '\n');
		}

		cout << "\n";

		switch (*pchoice)
		{
		case 1:
			if (!clueFiles_solved || !clueLedger_solved || !clueRecorder_solved)
			{
				for (i = 0; i < 4; i++)
				{
					cout << i + 1 << ". " << LOCATION_NAME[i] << endl;
				}
				cout << "\nEnter your choice: ";

				cin >> *ploc;

				if (cin.fail()) {
					cin.clear();
					cin.ignore(10000, '\n');
					*ploc = 0;
				}
				else {
					cin.ignore(10000, '\n');
				}
				cout << "\n";

				locationDescription(&location_choice);
				break;
			}
			else
			{
				cout << "Jamie: \"There is no reason to do that now.\"" << endl;
				break;
			}

		case 2:
			clueInventory();
			break;

		case 3:
			if (confrontation_done == true)
			{
				accuseKiller();
				return 0;
			}
			else
			{
				if (!clueFiles_solved && !clueLedger_solved && !clueRecorder_solved)
				{
					cout << "Jamie: \"I can't make an accusation yet. I need to gather all the clues and confront my prime suspect first.\"" << endl;
				}
				else
				{
					cout << "You have collected enough clues. Look back at your clues and come to a conclusion." << endl;
				}
			}
			break;

		case 4:
			cout << "Your investigation is over. Exiting game..." << endl;
			return 0;

		case 123456789:
			adminAccess();
			break;

		default:
			cout << "Invalid choice. Please try again." << endl;
			break;
		}
	} while (true);

	return 0;
}