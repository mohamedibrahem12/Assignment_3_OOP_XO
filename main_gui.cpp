// Qt launcher: one button per game. Each game only needs a GameSpec
// (board, smart player, how the human enters a move).
#include <QApplication>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include <functional>
#include <vector>

#include "GameWindow.h"

#include "Diamond_Game.h"
#include "FiveByFive_Game.h"
#include "FourByFour.h"
#include "FourInRow_Game.h"
#include "Infinity_Game.h"
#include "MemoryTicTacToe.h"
#include "Misere_Game.h"
#include "NumericalTicTacToe.h"
#include "Pyramid.h"
#include "SUS_Game.h"
#include "WordXO_Game.h"

using gui::InputMode;

struct Entry {
    QString title;
    std::function<void(QWidget*)> launch;
};

template <typename T>
Entry make_entry(gui::GameSpec<T> spec) {
    QString title = spec.title;
    return Entry{title, [spec](QWidget* parent) {
        gui::SetupDialog dlg(spec.title, spec.tags, parent);
        if (dlg.exec() != QDialog::Accepted) return;
        auto* w = new gui::GameWindow<T>(spec, {dlg.name(0), dlg.name(1)},
                                         {dlg.type(0), dlg.type(1)});
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
    }};
}

template <typename T, typename BoardT, typename AIT>
gui::GameSpec<T> make_spec(const QString& title, const QString& hint, InputMode mode,
                           std::array<T, 2> symbols, std::array<QString, 2> tags) {
    gui::GameSpec<T> s;
    s.title = title;
    s.hint = hint;
    s.mode = mode;
    s.symbols = symbols;
    s.tags = tags;
    s.make_board = [] { return std::make_shared<BoardT>(); };
    s.make_ai = [](const std::string& name, T sym) { return std::make_shared<AIT>(name, sym); };
    return s;
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    std::vector<Entry> entries;

    auto sus = make_spec<char, SUSBoard, SUSMinimaxPlayer>(
        "SUS", "Click a cell. Every S-U-S you create scores a point; most points wins.",
        InputMode::CELL, {'S', 'U'}, {"S", "U"});
    sus.info = [](const bgf::Board<char>& b) {
        auto* s = dynamic_cast<const SUSBoard*>(&b);
        return s ? QString("Score  S: %1   |   U: %2").arg(s->get_score('S')).arg(s->get_score('U'))
                 : QString();
    };
    entries.push_back(make_entry(sus));

    entries.push_back(make_entry(make_spec<char, FourInRowBoard, FourInRowMinimaxPlayer>(
        "Four In A Row", "Click a column, the piece falls to the lowest empty square.",
        InputMode::COLUMN, {'X', 'O'}, {"X", "O"})));

    auto five = make_spec<char, FiveByFiveBoard, FiveByFiveMinimaxPlayer>(
        "Five By Five", "Fill 24 cells. The player with more 3-in-a-rows wins.",
        InputMode::CELL, {'X', 'O'}, {"X", "O"});
    five.info = [](const bgf::Board<char>& b) {
        auto* f = dynamic_cast<const FiveByFiveBoard*>(&b);
        return f ? QString("Threes  X: %1   |   O: %2").arg(f->count_three('X')).arg(f->count_three('O'))
                 : QString();
    };
    entries.push_back(make_entry(five));

    entries.push_back(make_entry(make_spec<char, WordXOBoard, WordMinimaxPlayer>(
        "Word XO", "Choose a letter, then click a cell. Make a 3-letter word (any direction, even backwards).",
        InputMode::LETTER, {'A', 'B'}, {"letters", "letters"})));

    entries.push_back(make_entry(make_spec<char, MisereBoard, MisereMinimaxPlayer>(
        "Misere", "Click a cell. Making three in a row makes you LOSE.",
        InputMode::CELL, {'X', 'O'}, {"X", "O"})));

    entries.push_back(make_entry(make_spec<char, DiamondBoard, DiamondSmartPlayer>(
        "Diamond", "Make a line of 3 and a line of 4 in different directions that share a cell.",
        InputMode::CELL, {'X', 'O'}, {"X", "O"})));

    entries.push_back(make_entry(make_spec<char, FourByFourBoard, FourByFourAIPlayer>(
        "Four By Four", "Click your piece, then an empty cell next to it. Three in a row wins.",
        InputMode::PIECE, {'X', 'O'}, {"X", "O"})));

    entries.push_back(make_entry(make_spec<char, PyramidBoard, PyramidAIPlayer>(
        "Pyramid", "Click a cell. Three in a row wins.",
        InputMode::CELL, {'X', 'O'}, {"X", "O"})));

    entries.push_back(make_entry(make_spec<int, NumericalBoard, NumericalMinimaxPlayer>(
        "Numerical Tic Tac Toe", "Pick a number, then click a cell. A line that sums to 15 wins.",
        InputMode::NUMBER, {1, 2}, {"Odd", "Even"})));

    entries.push_back(make_entry(make_spec<char, InfinityBoard, InfinityMinimaxPlayer>(
        "Infinity", "After 6 marks the oldest one disappears (shown in lowercase). Three in a row wins.",
        InputMode::CELL, {'X', 'O'}, {"X", "O"})));

    entries.push_back(make_entry(make_spec<char, MemoryBoard, MemoryMinimaxPlayer>(
        "Memory Tic Tac Toe", "Marks are hidden (#). Remember where everything is!",
        InputMode::CELL, {'X', 'O'}, {"X", "O"})));

    QWidget launcher;
    launcher.setWindowTitle("Board Games");
    auto* root = new QVBoxLayout(&launcher);
    auto* title = new QLabel("Choose a game");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size:22px;font-weight:bold;");
    root->addWidget(title);

    auto* grid = new QGridLayout;
    for (int i = 0; i < static_cast<int>(entries.size()); ++i) {
        auto* b = new QPushButton(entries[i].title);
        b->setMinimumSize(190, 60);
        grid->addWidget(b, i / 3, i % 3);
        QObject::connect(b, &QPushButton::clicked, &launcher,
                         [&entries, &launcher, i] { entries[i].launch(&launcher); });
    }
    root->addLayout(grid);

    launcher.show();
    return app.exec();
}
