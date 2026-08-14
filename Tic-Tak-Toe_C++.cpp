#include<iostream>
#include<windows.h>
#include<cstdlib>
#include<ctime>
using namespace std;

void drawWindow(char screen[]) {
	Sleep(500);
	system("cls");
	cout << endl;
	
	cout << " " << screen[0] << " | " << screen[1] << " | " << screen[2] << " \t\t" << " 1 | 2 | 3 " << "\n";
	cout << "---|---|---\t\t---|---|---\n";
	cout << " " << screen[3] << " | " << screen[4] << " | " << screen[5] << " \t\t" << " 4 | 5 | 6 " << " \n";
	cout << "---|---|---\t\t---|---|---\n";
	cout << " " << screen[6] << " | " << screen[7] << " | " << screen[8] << " \t\t" << " 7 | 8 | 9 " << " \n";
	
	cout << endl;
}
void playerTurn(char screen[], char player) {
	int choice;
	cout << "please enter number of block you want to choice (1-9) : ";
	cin >> choice;
	choice--;
	if (choice >= 0 && choice <= 8) {
		if (screen[choice] == ' ') {
			screen[choice] = player;
		}
		else {
			cout << "This block is already taken!\n";
			playerTurn(screen, player);
		}
	}
	else {
		cout << "Invalid input! Please enter 1-9.\n";
		playerTurn(screen, player);
	}
}
void computerTurn(char screen[], char computer) {
	int choice;
	srand(time(0));

	while (true) {
		choice = rand() % 9;
		if (screen[choice] == ' ') {
			screen[choice] = computer;
			break;
		}
	}
}
bool checkWinner(char screen[], char player, char computer) {
	if ((screen[0] != ' ') && (screen[0] == screen[1]) && (screen[1] == screen[2])) {
		screen[0] == player ? cout << "YOU WIN!" : cout << "YOU LOSE!";
	}
	else if ((screen[3] != ' ') && (screen[3] == screen[4]) && (screen[4] == screen[5])) {
		screen[3] == player ? cout << "YOU WIN!" : cout << "YOU LOSE!";
	}
	else if ((screen[6] != ' ') && (screen[6] == screen[7]) && (screen[7] == screen[8])) {
		screen[6] == player ? cout << "YOU WIN!" : cout << "YOU LOSE!";
	}
	else if ((screen[0] != ' ') && (screen[0] == screen[3]) && (screen[3] == screen[6])) {
		screen[0] == player ? cout << "YOU WIN!" : cout << "YOU LOSE!";
	}
	else if ((screen[1] != ' ') && (screen[1] == screen[4]) && (screen[4] == screen[7])) {
		screen[1] == player ? cout << "YOU WIN!" : cout << "YOU LOSE!";
	}
	else if ((screen[2] != ' ') && (screen[2] == screen[5]) && (screen[5] == screen[8])) {
		screen[2] == player ? cout << "YOU WIN!" : cout << "YOU LOSE!";
	}
	else if ((screen[0] != ' ') && (screen[0] == screen[4]) && (screen[4] == screen[8])) {
		screen[0] == player ? cout << "YOU WIN!" : cout << "YOU LOSE!";
	}
	else if ((screen[2] != ' ') && (screen[2] == screen[4]) && (screen[4] == screen[6])) {
		screen[2] == player ? cout << "YOU WIN!" : cout << "YOU LOSE!";
	}
	else
	{
		return false;
	}
	return true;
}
bool checkTie(char screen[], char player, char computer) {
	bool isTie = false;
	for (int i = 0; i < 9; i++) {
		if (screen[i] == ' ') {
			isTie = true;
		}
		else {
			isTie = false;
			break;
		}
	}
	return isTie;

}
void restartGame(char screen[]) {
	for (int i = 0; i < 9; i++) {
		screen[i] = ' ';
	}
	drawWindow(screen);
}
bool checkForRestart() {
	cout << "\ndo you want to restart the game? (y or n) ";
	char choice;
	cin >> choice;
	bool restart = false;
	if (choice == 'y') {
		restart = true;
	}
	return restart;
}

int main() {
	bool running = true;
	char screen[9] = { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
	char player = 'X';
	char computer = 'O';
	int turn = 1;
	drawWindow(screen);

	while (running) {
		playerTurn(screen, player);
		drawWindow(screen);
		if (checkWinner(screen, player, computer)|| checkTie(screen, player, computer)) {
			if (checkForRestart()) {
				restartGame(screen);
				if (turn == 2) {
					continue;
				}
			}
			else
			{
				running = false;
				break;
			}
		}

		computerTurn(screen, computer);
		drawWindow(screen);
		if (checkWinner(screen, player, computer) || checkTie(screen, player, computer)) {
			if (checkForRestart()) {
				restartGame(screen);
				if (turn == 2) {
					continue;
				}
			}
			else
			{
				running = false;
				break;
			}
		}

		turn = turn +1;
		if (turn > 2) { 
			turn = 1; 
		}
	}
	cout << endl;
	return 0;
}