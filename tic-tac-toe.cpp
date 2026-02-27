#include <iostream>
#include <iomanip>
#include <windows.h>
#include <string>
#include <cstdio>

using namespace std;

/* ==================== MATRIX POSITION CLASS ===================== */
class MatrixPosition {
    public:
        int y;
        int x;
    
    public:
        MatrixPosition() {
            this->x = this->y = 0;
        }
        MatrixPosition(int, int);
        static MatrixPosition convertLinearToPosition(int, int);
};

MatrixPosition::MatrixPosition(int x, int y) {
    this->x = x;
    this->y = y;
};

MatrixPosition MatrixPosition::convertLinearToPosition(int linear_pos, int order = 3) {
    MatrixPosition pos;
    pos.x = (linear_pos - 1) / order;
    pos.y = (linear_pos - 1) % order;
    return pos;
}

/* ==================== COMPUTER PLAYS CLASS ===================== */
class Computer {
    public:
        void playLoadingAnimation();
        int makeChoice();
};

void Computer::playLoadingAnimation () {
    system("cls");
    Sleep(50);
    for (int i = 0; i < 7; i++) {
        cout << "" << setfill('@') << setw(7) << endl;
        Sleep(10);
    }

    int n = 5;
    cout << "\n";
    system("cls");
    Sleep(50);
    for (int i = 1; i < n; i++) {
        cout << "" << setfill(' ') << setw(n-i-1);
        cout << "" << setfill('@') << setw(i*2) << "\n";
        Sleep(10);
    }
    for (int i = n-2; i > 0; i--) {
        cout << "" << setfill(' ') << setw(n-i-1);
        cout << "" << setfill('@') << setw(i*2) << "\n";
        Sleep(10);
    }
}

int Computer::makeChoice() {
    // Test for diagonal

}

/* ==================== GAME MAIN CLASS ===================== */
class Game {
    string player_name = "";
    char player_choice;
    char matrix[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };

    public:
        void printCurrentMatrix();
        void printMatrixGuide();
        void markMatrixByLinearPos(int, char);
        void startGame();
};

void Game::startGame() {
    int pos_to_mark;

    cout << "<<<<<<<<<<<<<<<<<<<<< TIC TAC TOE >>>>>>>>>>>>>>>>>>>>>>" << endl;
    cout << "Enter your name : ";
    cin >> this->player_name;

    while (1) {
        cout << "Enter your choice [O | X] : ";
        cin >> this->player_choice;
        if (this->player_choice == 'O' || this->player_choice == 'X') {
            break;
        }
        cout << "Invalid choice please choose one of 'O' or 'X'." << endl;
        continue;
    }
    
    cout << "\nHello " << this->player_name << ",\nNice to meet you let's start the game.\nMake your choice first.\n";
    this->printMatrixGuide();
    while (1) {
        cout << "[" << this->player_name << " : (" << this->player_choice << ")]" << " Enter a position to mark $/> ";
        cin >> pos_to_mark;
        if (pos_to_mark <= 0 || pos_to_mark > 9) {
            cout << "Invalid position provided please provide a position between 1 to 9" << endl;
            continue;
        }
        break;
    }
    this->markMatrixByLinearPos(pos_to_mark, this->player_choice);
    this->printCurrentMatrix();
}

void Game::printCurrentMatrix() {
    setfill("-");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << (j == 0 ? "  " : "") << matrix[i][j] << (j < 2 ? "  |  " : "");
        }

        if (i == 2) {
            cout << endl;
            continue;
        }
        cout << "\n" << setfill('-') << setw(18) << "\n";
    }
    setfill("");
}

void Game::printMatrixGuide() {
    setfill("-");
    int k = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << (j == 0 ? "  " : "") << (k+1) << (j < 2 ? "  |  " : "");
            k++;
        }

        if (i == 2) {
            cout << endl;
            continue;
        }
        cout << "\n" << setfill('-') << setw(18) << "\n";
    }
    setfill("");
}

void Game::markMatrixByLinearPos(int linear_pos, char marker) {
    MatrixPosition user_position = MatrixPosition::convertLinearToPosition(linear_pos);
    this->matrix[user_position.x][user_position.y] = marker;
}

/* ============================ GAME LOGIC ============================== */
int main() {
    Game game;
    Computer computer;

    game.startGame();
    
    return 0;
}