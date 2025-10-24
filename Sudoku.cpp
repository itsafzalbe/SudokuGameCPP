/*
* Name: Avzalbek Tohirjonov
* Student ID: [4279697]
* Final Project: Console-Based Sudoku Game in C++
*/



#include <iostream>
#include <fstream>
#include <vector>
#include <filesystem>
#include <string>
#include <ctime>

using namespace std;
namespace fs = std::filesystem;


const int SIZE = 9;             // Size of the sudoku Board (9x9)
int original[SIZE][SIZE];       // Keeps track of which cells are predefined 

// =======================================
//       VALIDITY CHECK FUNCTION
// =======================================
// Checks if placing 'num' at (row, col) is valid according to Sudoku Rules 
bool isValidMove(int board[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; ++i) {
        if (board[row][i] == num || board[i][col] == num) return false;
    }
    int startRow = row / 3 * 3, startCol = col / 3 * 3;
    for (int i = startRow; i < startRow + 3; ++i)
        for (int j = startCol; j < startCol + 3; ++j)
            if (board[i][j] == num) return false;
    return true;
}

// ======================================
//        DISPLAY INSTRUCTIONS
// ======================================
// Prints game rules and instructions
void showInstructions() {
    cout << "\t\t\t<================================================================================>" << endl;
    cout << "\t\t\t|                           SUDOKU INSTRUCTIONS                                  |" << endl;
    cout << "\t\t\t<================================================================================>" << endl;
    cout << "1. Sudoku is played on a 9x9 grid, divided into 9 smaller 3x3 boxes.\n";
    cout << "2. Fill empty cells (marked with 0) with numbers 1-9.\n";
    cout << "3. Each row, column, and 3x3 box must contain unique numbers (1-9).\n";
    cout << "4. Predefined numbers cannot be changed.\n";
    cout << "5. Enter moves as: row (1-9) column (1-9) number (1-9) (e.g., '2 5 7').\n";
    cout << "6. Enter -1 -1 -1 to save the game and return to the menu.\n";
    cout << "7. Use the menu to start a new game, load a saved game, or exit.\n";
    cout << "\nPress Enter to return to menu...";
    cin.ignore();
    cin.get();
}


// =====================================
//          DISPLAY BOARD     
// =====================================
//Shows the current state of the board in a formatted way
void displayBoard(int grid[SIZE][SIZE]) {
    cout << "\t\t\t<================================================================================>" << endl;
    cout << "\t\t\t|                        WELCOME TO SUDOKU Game!                                 |" << endl;
    cout << "\t\t\t|       Fill in the missing numbers(represented by 0) to solve the puzzle.       |" << endl;
    cout << "\t\t\t<================================================================================>" << endl;

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (col == 3 || col == 6)
                cout << " | ";
            cout << grid[row][col] << " ";
        }
        if (row == 2 || row == 5) {
            cout << endl;
            for (int i = 0; i < SIZE; i++)
                cout << "---";
        }
        cout << endl;
    }   
}

// ===================================
//  SUDOKU SOLVER (Backtracking)
// ===================================
// Automaticall solves the Sudoku puzzle using recursion
bool solveSudoku(int board[SIZE][SIZE], int row, int col) {
    if (row == SIZE - 1 && col == SIZE)
        return true;
    if (col == SIZE) {
        row++;
        col = 0;
    }
    if (board[row][col] != 0)
        return solveSudoku(board, row, col + 1);
    for (int num = 1; num <= 9; num++) {
        if (isValidMove(board, row, col, num)) {
            board[row][col] = num;
            if (solveSudoku(board, row, col + 1))
                return true;
            board[row][col] = 0;
        }
    }
    return false;
}

// ================================
//     CHECK IF PUZZLE COMPLETE
// ================================
// Returns true if all cells are filled (i.e., puzzle solved)
bool solvedCompletely(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                return false;
            }
        }
    }
    return true;

}

// ============================
//     GAMEPLAY FUNCTION
// ============================
// Main loop for playing the game; handles user input and board updates
void playGame(int board[SIZE][SIZE]) {
    int row, col, num;
    while (true) {
        displayBoard(board);
        cout << endl << endl;
        cout << "Enter -1 -1 -1 to save the game and exit." << endl;
        cout << "Enter row (1-9), column (1-9), number (1-9): ";
        cin >> row >> col >> num;

        if (row == -1 && col == -1 && num == -1) {
            string filename;
            cout << "Enter the filename to save (e.g., my_game.txt): ";
            cin >> filename;
            ofstream file("saved_games/" + filename);
            if (file.is_open()) {
                for (int i = 0; i < SIZE; i++) {
                    for (int j = 0; j < SIZE; j++) {
                        file << board[i][j] << " ";
                    }
                    file << endl;
                }
                file << endl;
                for (int i = 0; i < SIZE; i++) {
                    for (int j = 0; j < SIZE; j++) {
                        file << original[i][j] << " ";
                    }
                    file << endl;
                }
                file.close();
                cout << "Game successfully saved in the saved_games/" << filename << endl;
            }
            else {
                cout << "Error saving the game!" << endl;
            }
            cout << "Press enter to continue...";
            cin.ignore();
            cin.get();
            return;
        }
        if (solvedCompletely(board))
            break;
        row--;
        col--;
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || num < 1 || num >9) {
            cout << "Invalid input. Try again." << endl;
            continue;
        }
        if (original[row][col] == 1) {
            cout << "Cannot overwrite a predifined number. Try again." << endl;
            continue;
        }
        if (!isValidMove(board, row, col, num)) {
            cout << "Invalid move. Try again." << endl;
            continue;
        }
        board[row][col] = num;
        original[row][col] = 0;
    }


    if (solvedCompletely(board)) {
        cout << "Congratulations! You have solved the puzzle." << endl;
        displayBoard(board);
    }
    else {
        cout << "Puzzle not Solved. Better Luck next time." << endl;
    }
}


// ===================================
//    LOAD BOARD FROM FILE (LEVELS)
// ===================================
// Loads a 9x9 puzzle from a specified file path
bool loadBoardFromFile(int board[SIZE][SIZE], const string& filename) {
    // Open file relative to the executable's directory
    ifstream file(filename); // Use the actual filename passed

    if (!file.is_open()) {
        cout << "Error: Could not open file '" << filename << "'. Check if the file exists in the current directory." << endl;
        cout << "Current working directory: " << filesystem::current_path() << endl;
        return false;
    }

    // Check if file is empty
    file.seekg(0, ios::end);
    if (file.tellg() == 0) {
        cout << "Error: File '" << filename << "' is empty." << endl;
        file.close();
        return false;
    }
    file.seekg(0, ios::beg);

    // Read the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int num;
            if (!(file >> num)) {
                cout << "Error: Failed to read number at row " << i + 1 << ", column " << j + 1
                    << ". Check file format (expecting 9x9 numbers, 0-9, space-separated)." << endl;
                file.close();
                return false;
            }
            if (num < 0 || num > 9) {
                cout << "Error: Invalid number " << num << " at row " << i + 1 << ", column " << j + 1
                    << ". Numbers must be 0-9." << endl;
                file.close();
                return false;
            }
            board[i][j] = num;
        }
    }

    // Check for extra data
    string extra;
    if (file >> extra) {
        cout << "Warning: Extra data found in file '" << filename << "' after reading 9x9 grid." << endl;
    }

    file.close();
    return true;
}

// ============================
//  LOADS SAVED GAME STATE 
// ===========================
//Loads a previously saved board and original cell positions
bool loadSavedGame(int board[SIZE][SIZE], const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return false;
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int num;
            if (!(file >> num) || num < 0 || num > 9) {
                cout << "Error: Invalid file format in saved game" << endl;
                file.close();
                return false;
            }
            board[i][j] = num;
        }
    }
    string line;
    getline(file, line);
    getline(file, line);

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int val;
            if (!(file >> val) || (val != 0 && val != 1)) {
                cout << "Error: Invalid original number indicator" << endl;
                file.close();
                return false;
            }
            original[i][j] = val;
        }
    }
    file.close();
    return true;
}

// =======================
//       MAIN MENU 
// =======================
// Entry point of the program, provides a user interface to navigatte game features
int main() {
    srand(static_cast<unsigned int>(time(0)));   // Seed random Generator

    int board[SIZE][SIZE];       // Current Game Board

    filesystem::create_directory("saved_games");     // Ensure save directories exist
    filesystem::create_directory("levels");

    while (true) {
        //Display Menu
        cout << "\t\t\t<================================================================================>" << endl;
        cout << "\t\t\t|                        WELCOME TO SUDOKU Game!                                 |" << endl;
        cout << "\t\t\t|       Fill in the missing numbers(represented by 0) to solve the puzzle.       |" << endl;
        cout << "\t\t\t<================================================================================>" << endl;

        cout << endl << endl;
        cout << "\t\t [1] Start New Game" << endl;
        cout << "\t\t [2] Load the Saved Game" << endl;
        cout << "\t\t [3] Instructions" << endl;
        cout << "\t\t [4] Exit" << endl;
        cout << "\t\t Enter your choice: ";

        int choice;
        cin >> choice;

        switch (choice) {
        case 1: {
            // Start new game: Choose difficulty and load corresponding board
            cout << "\t\t\t<================================================================================>" << endl;
            cout << "\t\t\t|                        Choose difficulty level                                |" << endl;
            cout << "\t\t\t<================================================================================>" << endl;
            cout << "\t\t [1] Easy " << endl;
            cout << "\t\t [2] Medium " << endl;
            cout << "\t\t [3] Hard " << endl;
            cout << "\t\t Enter your choice: ";
            int difficulty;
            cin >> difficulty;

            string filename;
            int maxBoards;
            switch (difficulty) {
            case 1:
                maxBoards = 3;
                filename = "levels/easy" + to_string(rand() % maxBoards + 1) + ".txt";
                break;
            case 2:
                maxBoards = 3;
                filename = "levels/medium" + to_string(rand() % maxBoards + 1) + ".txt";
                break;
            case 3:
                maxBoards = 3;
                filename = "levels/hard" + to_string(rand() % maxBoards + 1) + ".txt";
                break;
            default:
                cout << "Invalid difficulty level!" << endl;
                cout << "Press Enter to continue...";
                cin.ignore();
                cin.get();
                continue;

            }
            if (loadBoardFromFile(board, filename)) {
                for (int i = 0; i < SIZE; i++)
                    for (int j = 0; j < SIZE; j++)
                        original[i][j] = (board[i][j] != 0) ? 1 : 0;
                cout << "\t\t Starting " << (difficulty == 1 ? "Easy" : difficulty == 2 ? "Medium" : "Hard") << " Board from " << filename << endl;
                cout << "Press Enter to start...";
                cin.ignore();
                cin.get();
                playGame(board);
            }
            else {
                cout << "Failed to load the board. ensure board files exists in levels/ directory." << endl;
                cout << "Press Enter to continue...";
                cin.ignore();
                cin.get();
            }
            break;
        }
        case 2: {
            //Load Previously Saved Game
            vector<string> savedFiles;
            for (const auto& entry : filesystem::directory_iterator("saved_games")) {
                savedFiles.push_back(entry.path().filename().string());
            }
            if (savedFiles.empty()) {
                cout << "No saved games found in saved_games folder." << endl;
                cout << "Press Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            }
            cout << "Select a saved game: " << endl;
            for (size_t i = 0; i < savedFiles.size(); i++) {
                cout << (i + 1) << ". " << savedFiles[i] << endl;
            }
            cout << "Enter your choice: ";
            int fileChoice;
            cin >> fileChoice;

            if (fileChoice < 1 || fileChoice > static_cast<int>(savedFiles.size())) {
                cout << "Invalid Choice! " << endl;
                cout << "Press Enter to continue...";
                cin.ignore();
                cin.get();
                break;
            }
            string filename = "saved_games/" + savedFiles[fileChoice - 1];
            if (loadSavedGame(board, filename)) {
                playGame(board);
            }
            else {
                cout << "Failed to load game. Press Enter to continue...";
                cin.ignore();
                cin.get();
            }
            break;
        }
        case 3:
            // Show the instructions
            showInstructions();
            break;
        case 4:
            cout << "Thank you for playing!" << endl;
            return 0; // EXIT

        default:
            cout << "Invalid Choice!" << endl;
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
        }
    }
    return 0;


}
