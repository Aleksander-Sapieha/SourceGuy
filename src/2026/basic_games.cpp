// basic_games.cpp
// Basic games implementation including Tic Tac Toe, Hangman, and Guess Words.
// Author: Aleksander Sapieha
// Contact: sourceguy68@gmail.com
// Compiler: g++
//
// Edits:
//  10th december 2026 (Aleksander Sapieha)
//      Initial creation of the basic games implementation.
//      Included games: Tic Tac Toe, Hangman, and Guess A Number.
//

namespace syscalls{

    long syscall1(
        long number,
        long arg1
    ) {
        long ret;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1)
            : "rcx", "r11", "memory"
        );
        return ret;
    } // syscall1

    long syscall3(
        long number,
        long arg1,
        long arg2,
        long arg3
    ) {
        long ret;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3)
            : "rcx", "r11", "memory"
        );
        return ret;
    } // syscall3

    long syscall4(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4
    ) {
        long ret;
        register long arg4_reg asm("r10") = arg4;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3), "r"(arg4_reg)
            : "rcx", "r11", "memory"
        );
        return ret;
    } // syscall4

    long syscall5(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4,
        long arg5
    ) {
        long ret;
        register long arg4_reg asm("r10") = arg4;
        register long arg5_reg asm("r8") = arg5;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3),
            "r"(arg4_reg), "r"(arg5_reg)
            : "rcx", "r11", "memory"
        );
        return ret;
    } // syscall5

    long syscall6(
        long number,
        long arg1,
        long arg2,
        long arg3,
        long arg4,
        long arg5,
        long arg6
    ) {
        long ret;
        register long arg4_reg asm("r10") = arg4;
        register long arg5_reg asm("r8") = arg5;
        register long arg6_reg asm("r9") = arg6;
        asm volatile (
            "syscall"
            : "=a"(ret)
            : "0"(number), "D"(arg1), "S"(arg2), "d"(arg3),
              "r"(arg4_reg), "r"(arg5_reg), "r"(arg6_reg)
            : "rcx", "r11", "memory"
        );
        return ret;
    }
} // namespace syscalls

namespace basic_io {
    void print_char(char c) {
        syscalls::syscall3(1, 1, (long)&c, 1);
    } // void print_char

    void print(const char* str) {
        long len = 0;
        while (str[len] != '\0') {
            len++;
        }
        syscalls::syscall3(1, 1, (long)str, len);
    } // void print

    void in(char* buffer, long len) {
        syscalls::syscall3(0, 0, (long)buffer, len);
    } // void in

} // namespace basic_io


namespace basic_games {
    namespace menu{
        void show() {
            basic_io::print("1. Tic Tac Toe\n");
            basic_io::print("2. Hangman\n");
            basic_io::print("3. Guess A Number\n");
            basic_io::print("4. Exit\n");
        } // void show
    }

    namespace tictactoe {

        typedef char Board[3][3];

        int check_winner(Board board, char player) {
            if (board[0][0] == player && board[0][1] == player && board[0][2] == player) return 1;
            if (board[1][0] == player && board[1][1] == player && board[1][2] == player) return 1;
            if (board[2][0] == player && board[2][1] == player && board[2][2] == player) return 1;
            if (board[0][0] == player && board[1][0] == player && board[2][0] == player) return 1;
            if (board[0][1] == player && board[1][1] == player && board[2][1] == player) return 1;
            if (board[0][2] == player && board[1][2] == player && board[2][2] == player) return 1;
            if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 1;
            if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return 1;
            return 0;
        }

        int is_board_full(Board board) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (board[i][j] != 'X' && board[i][j] != 'O') return 0;
                }
            }
            return 1;
        }

        void print_board(Board board) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    basic_io::print(&board[i][j]);
                    if (j < 2) basic_io::print(" | ");
                }
                basic_io::print("\n");
                if (i < 2) basic_io::print("---------\n");
            }
        }

        void game() {
            Board board = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};
            basic_io::print("=== Tic Tac Toe Game ===\n");
            basic_io::print("Player 1: X\n");
            basic_io::print("Player 2: O\n");
            basic_io::print("Board positions are numbered as follows:\n");
            basic_io::print("1 | 2 | 3\n");
            basic_io::print("---------\n");
            basic_io::print("4 | 5 | 6\n");
            basic_io::print("---------\n");
            basic_io::print("7 | 8 | 9\n");
            basic_io::print("\n");

            while (1) {
                // Player 1 move
                basic_io::print("Player 1 (X) - Enter your move (1-9): ");
                char move;
                char buffer[2];
                basic_io::in(buffer, 2);
                move = buffer[0];
                
                if (move < '1' || move > '9') {
                    basic_io::print("Invalid move! Choose a number between 1-9.\n");
                    continue;
                }
                
                int row = (move - '1') / 3;
                int col = (move - '1') % 3;
                
                if (board[row][col] != 'X' && board[row][col] != 'O') {
                    board[row][col] = 'X';
                } else {
                    basic_io::print("That position is already taken!\n");
                    continue;
                }

                basic_io::print("Board:\n");
                print_board(board);
                basic_io::print("\n");

                if (check_winner(board, 'X')) {
                    basic_io::print("Player 1 wins!\n");
                    break;
                }

                if (is_board_full(board)) {
                    basic_io::print("It's a draw!\n");
                    break;
                }

                // Player 2 move
                basic_io::print("Player 2 (O) - Enter your move (1-9): ");
                basic_io::in(buffer, 2);
                move = buffer[0];
                
                if (move < '1' || move > '9') {
                    basic_io::print("Invalid move! Choose a number between 1-9.\n");
                    continue;
                }
                
                row = (move - '1') / 3;
                col = (move - '1') % 3;
                
                if (board[row][col] != 'X' && board[row][col] != 'O') {
                    board[row][col] = 'O';
                } else {
                    basic_io::print("That position is already taken!\n");
                    continue;
                }

                basic_io::print("Board:\n");
                print_board(board);
                basic_io::print("\n");

                if (check_winner(board, 'O')) {
                    basic_io::print("Player 2 wins!\n");
                    break;
                }

                if (is_board_full(board)) {
                    basic_io::print("It's a draw!\n");
                    break;
                }
            }
        } // void game
    } // namespace tictactoe

    namespace hangman{
        const char* words[] = {
            "javascript",
            "programming",
            "computer",
            "algorithm",
            "function",
            "variable",
            "terminal",
            "database",
            "network",
            "security"
        };
        
        const int word_count = 10;
        
        void display_word(const char* word, char* guessed, int len) {
            for (int i = 0; i < len; i++) {
                if (guessed[i]) {
                    basic_io::print_char(word[i]);
                } else {
                    basic_io::print_char('_');
                }
                basic_io::print_char(' ');
            }
            basic_io::print("\n");
        }
        
        int is_letter_guessed(char* guessed, int len, char letter) {
            for (int i = 0; i < len; i++) {
                if (guessed[i] == letter) return 1;
            }
            return 0;
        }
        
        int letter_in_word(const char* word, int len, char letter) {
            for (int i = 0; i < len; i++) {
                if (word[i] == letter) return 1;
            }
            return 0;
        }
        
        int has_won(const char* word, char* guessed, int len) {
            for (int i = 0; i < len; i++) {
                if (!guessed[i]) return 0;
            }
            return 1;
        }
        
        void game() {
            basic_io::print("=== Hangman Game ===\n\n");
            
            const char* word = words[0];
            int word_len = 0;
            while (word[word_len] != '\0') word_len++;
            
            char guessed[26];
            for (int i = 0; i < 26; i++) guessed[i] = 0;
            
            char revealed[256];
            for (int i = 0; i < word_len; i++) revealed[i] = 0;
            
            int wrong_guesses = 0;
            int max_wrong = 6;
            
            basic_io::print("Guess the word! You have 6 wrong guesses.\n\n");
            
            while (1) {
                basic_io::print("Word: ");
                display_word(word, revealed, word_len);
                
                basic_io::print("Wrong guesses: ");
                basic_io::print_char('0' + wrong_guesses);
                basic_io::print("/");
                basic_io::print_char('0' + max_wrong);
                basic_io::print("\n");
                
                basic_io::print("Guessed letters: ");
                for (int i = 0; i < 26; i++) {
                    if (guessed[i]) {
                        basic_io::print_char('a' + i);
                        basic_io::print(" ");
                    }
                }
                basic_io::print("\n");
                
                basic_io::print("Guess a letter: ");
                char buffer[2];
                basic_io::in(buffer, 2);
                char letter = buffer[0];
                
                if (letter < 'a' || letter > 'z') {
                    basic_io::print("Please enter a lowercase letter.\n\n");
                    continue;
                }
                
                if (is_letter_guessed(guessed, 26, letter)) {
                    basic_io::print("You already guessed that letter!\n\n");
                    continue;
                }
                
                guessed[letter - 'a'] = letter;
                
                if (letter_in_word(word, word_len, letter)) {
                    for (int i = 0; i < word_len; i++) {
                        if (word[i] == letter) {
                            revealed[i] = 1;
                        }
                    }
                    basic_io::print("Good guess!\n\n");
                } else {
                    wrong_guesses++;
                    basic_io::print("Wrong guess!\n\n");
                }
                
                if (has_won(word, revealed, word_len)) {
                    basic_io::print("Word: ");
                    display_word(word, revealed, word_len);
                    basic_io::print("You won! Congratulations!\n\n");
                    break;
                }
                
                if (wrong_guesses >= max_wrong) {
                    basic_io::print("Game Over! The word was: ");
                    basic_io::print(word);
                    basic_io::print("\n\n");
                    break;
                }
            }
        }
    } // namespace hangman

    namespace guess_the_number{
        void game(){
            const int max_number = 100;
            int number_to_guess = 42; // Replace with a random number generator if desired
            int guess = -1;
            while (guess != number_to_guess) {
                basic_io::print("Guess a number between 1 and ");
                basic_io::print_char('0' + max_number);
                basic_io::print(": ");
                char buffer[4];
                basic_io::in(buffer, 4);
                guess = 0;
                for (int i = 0; buffer[i] >= '0' && buffer[i] <= '9'; i++) {
                    guess = guess * 10 + (buffer[i] - '0');
                }
                if (guess < number_to_guess) {
                    basic_io::print("Too low!\n");
                } else if (guess > number_to_guess) {
                    basic_io::print("Too high!\n");
                } else {
                    basic_io::print("Correct! You guessed the number!\n\n");
                }
            }
        }
    }

} // namespace basic_games

extern "C" int main(){
    char choice;
    while (1){
        basic_games::menu::show();
        
        basic_io::print("Which game do you want to play?\n");
        basic_io::print("> ");
        basic_io::in(&choice, 1);
        if (choice == '1'){
            basic_games::tictactoe::game();
        }
        else if (choice == '2'){
            basic_games::hangman::game();
        }
        else if (choice == '3'){
            basic_games::guess_the_number::game();
        }
        else if (choice == '4'){
            break;
        }
    }
    return 0;

} // extern "C" int main

asm (
    ".text\n"
    ".global _start\n"
    ".type _start, @function\n"
    "_start:\n"
    "xor %ebp, %ebp\n"
    "mov (%rsp), %rdi\n"
    "lea 8(%rsp), %rsi\n"
    "lea 8(%rsi,%rdi,8), %rdx\n"
    "and $-16, %rsp\n"
    "call main\n"
    "mov %eax, %edi\n"
    "mov $60, %eax\n"
    "syscall\n"
    "ud2\n"
    ".size _start, .-_start\n"
);