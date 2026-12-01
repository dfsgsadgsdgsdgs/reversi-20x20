#include "plansza.h"
#include "PC.h"
#include "gra.h"
#include <iostream>
#include <stdexcept>
#include <vector>
#include <utility>
#include <algorithm>

namespace {
const std::string white = "O";
const std::string red = "\033[31m0\033[0m";
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
void fill(plansza& board, const std::string& value) {
    for (int x = 0; x < roz; ++x)
        for (int y = 0; y < roz; ++y) board.set_plansza(x, y, value);
}
int count(const plansza& board, const std::string& value) {
    int total = 0;
    for (int x = 0; x < roz; ++x)
        for (int y = 0; y < roz; ++y) total += board.get_plansza(x, y) == value;
    return total;
}
std::vector<std::pair<char, int>> legal(plansza& board, const std::string& color) {
    std::vector<std::pair<char, int>> moves;
    for (char x = 'a'; x < 'a' + roz; ++x)
        for (int y = 1; y <= roz; ++y)
            if (board.wykonaj_ruch(0, x, y, board, color, nullptr)) moves.emplace_back(x, y);
    return moves;
}
}

int main() {
    try {
        static_assert(roz == 20, "Expected the original 20x20 board");
        plansza board;
        check(count(board, white) == 2 && count(board, red) == 2 && count(board, " ") == 396, "initial board");
        const auto initial = legal(board, "biale");
        const std::vector<std::pair<char, int>> expected{{'i', 10}, {'j', 9}, {'k', 12}, {'l', 11}};
        check(initial == expected, "opening legal moves");
        check(count(board, " ") == 396, "query must not mutate board");
        check(board.wykonaj_ruch(1, 'a', 1, board, "biale", nullptr) == 0, "illegal move");
        check(board.wykonaj_ruch(1, 'u', 1, board, "biale", nullptr) == 0, "out of bounds");
        check(board.wykonaj_ruch(1, 'i', 10, board, "biale", nullptr) == 2, "legal move capture count");
        check(count(board, white) == 4 && count(board, red) == 1, "single capture board counts");
        check(board.wykonaj_ruch(1, 'i', 10, board, "biale", nullptr) == 0, "occupied cell rejected");

        fill(board, " ");
        for (int dx = -1; dx <= 1; ++dx) for (int dy = -1; dy <= 1; ++dy) {
            if (!dx && !dy) continue;
            board.set_plansza(9 + dx, 9 + dy, red);
            board.set_plansza(9 + 2 * dx, 9 + 2 * dy, white);
        }
        check(board.wykonaj_ruch(0, 'j', 10, board, "biale", nullptr) == 8, "eight direction query");
        check(count(board, red) == 8, "query preserves all eight opponents");
        check(board.wykonaj_ruch(1, 'j', 10, board, "biale", nullptr) == 9, "eight direction capture");
        check(count(board, white) == 17 && count(board, red) == 0, "all eight directions flipped");

        fill(board, white);
        board.set_plansza(0, 0, " ");
        board.set_plansza(1, 0, red);
        std::string red_turn = "czerwone", white_turn = "biale", either = "gra";
        check(czy_koniec(board, red_turn, nullptr, 0), "red has to pass");
        check(!czy_koniec(board, white_turn, nullptr, 0), "white can move");
        check(!czy_koniec(board, either, nullptr, 0), "game continues after pass");
        const int passed = minimax(board, 2, false, "biale", "czerwone", -999999, 999999);
        plansza terminal = board;
        check(terminal.wykonaj_ruch(1, 'a', 1, terminal, "biale", nullptr) == 2, "corner capture");
        check(passed == ocenPozycje(terminal, "biale"), "minimax passes turn and evaluates terminal");
        either = "gra";
        check(czy_koniec(terminal, either, nullptr, 0), "terminal position");
        check(minimax(terminal, 3, true, "biale", "czerwone", -999999, 999999) == ocenPozycje(terminal, "biale"), "terminal minimax");

        plansza opening;
        int best = -999999;
        for (const auto& move : legal(opening, "biale")) {
            plansza child = opening;
            child.wykonaj_ruch(1, move.first, move.second, child, "biale", nullptr);
            best = std::max(best, ocenPozycje(child, "biale"));
        }
        check(minimax(opening, 1, true, "biale", "czerwone", -999999, 999999) == best, "minimax agrees with exhaustive one-ply evaluation");
        PC ai("TestAI", "biale", 198, 1);
        check(ai.pobierzRuch(opening, white_turn, nullptr) > 0, "AI makes legal opening move");
        check(count(opening, " ") == 395 && count(opening, white) == 4, "AI board transition");
        std::cout << "PASS: initial position, legal and illegal moves, 8 directions, pass, terminal, minimax, AI move\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
