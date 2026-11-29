
/*
===============================================================================

                         T H E   L O C K E R   H E I S T
                              THE ULTIMATE MYSTERY

===============================================================================

    PROJECT      : The Locker Heist
    FILE         : heist.cpp
    DESCRIPTION  : Implementation of classes and functions used in the game.
    GENRE        : Detective Mystery / Console Game
    LANGUAGE     : C++

-------------------------------------------------------------------------------

    "Every clue matters. Every secret has a price.
                         Can you uncover the truth?"

===============================================================================
*/
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

#include "heist.h"

static const bool LIGHT_THEME = true;

static const char* ROLE_ORDER[7] = {
    "Cook", "Guard", "Servant", "Partner_1", "Partner_2", "PA", "Child"
};

static const char* PEOPLE_ORDER[8] = {
    "Victim", "Cook", "Guard", "Servant", "Child", "Partner_1", "Partner_2", "PA"
};

static string trimText(const string& s) {
    size_t start = 0, end = s.length();

    while (start < end &&
        (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n'))
        start++;

    while (end > start &&
        (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n'))
        end--;

    return s.substr(start, end - start);
}

static bool parseNumber(const string& s, int& out) {
    if (s.empty()) return false;

    size_t i = 0;
    bool negative = false;

    if (s[0] == '-') {
        negative = true;
        i = 1;
    }

    if (i >= s.length() || s.length() - i > 6)
        return false;

    int value = 0;

    for (; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9')
            return false;

        value = value * 10 + (s[i] - '0');
    }

    out = negative ? -value : value;
    return true;
}

static int splitLine(const string& line, string parts[], int maxParts) {
    int count = 0;
    string current = "";

    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] == '|') {
            if (count < maxParts)
                parts[count] = trimText(current);

            count++;
            current = "";
        }
        else {
            current += line[i];
        }
    }

    if (count < maxParts)
        parts[count] = trimText(current);

    count++;
    return count;
}

static string twoDigits(int n) {
    string digits = "";

    if (n == 0)
        digits = "0";

    int temp = n;

    while (temp > 0) {
        digits = char('0' + temp % 10) + digits;
        temp /= 10;
    }

    return (n < 10) ? "0" + digits : digits;
}

static string numberToText(int n) {
    if (n == 0)
        return "0";

    bool negative = n < 0;

    if (negative)
        n = -n;

    string digits = "";

    while (n > 0) {
        digits = char('0' + n % 10) + digits;
        n /= 10;
    }

    return negative ? "-" + digits : digits;
}

void Console::init() {
#ifdef _WIN32
    SetConsoleTitleA("THE LOCKER HEIST");

    if (LIGHT_THEME)
        system("color F0");
#endif
}

void Console::clear() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void Console::setColor(ConsoleColor c) {
#ifdef _WIN32
    int bg = LIGHT_THEME ? 15 : 0;
    int fg = LIGHT_THEME ? 0 : 7;

    switch (c) {
    case COLOR_BANNER:
        bg = 4;
        fg = 15;
        break;

    case COLOR_BANNER_GOOD:
        bg = 2;
        fg = 15;
        break;

    case COLOR_GOOD:
        fg = LIGHT_THEME ? 2 : 10;
        break;

    case COLOR_BAD:
        fg = LIGHT_THEME ? 4 : 12;
        break;

    case COLOR_INFO:
        fg = LIGHT_THEME ? 1 : 11;
        break;

    case COLOR_WARN:
        fg = LIGHT_THEME ? 5 : 14;
        break;

    default:
        break;
    }

    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE),
        (WORD)((bg << 4) | fg)
    );

#else
    switch (c) {
    case COLOR_BANNER:
        cout << "\033[41;97m";
        break;

    case COLOR_BANNER_GOOD:
        cout << "\033[42;97m";
        break;

    case COLOR_GOOD:
        cout << "\033[32m";
        break;

    case COLOR_BAD:
        cout << "\033[31m";
        break;

    case COLOR_INFO:
        cout << "\033[34m";
        break;

    case COLOR_WARN:
        cout << "\033[35m";
        break;

    default:
        cout << "\033[0m";
        break;
    }
#endif
}

void Console::resetColor() {
    setColor(COLOR_NORMAL);
}

void Console::pause() {
    readLine("\nPRESS ENTER TO CONTINUE...");
}

void Console::banner(const string& text, bool good) {
    string indent(BANNER_INDENT, ' ');
    string bar(BANNER_WIDTH, '=');

    int left = (BANNER_WIDTH - (int)text.length() - 2) / 2;

    if (left < 0)
        left = 0;

    cout << "\n\n" << indent << bar << "\n\n";
    cout << indent << string(left, ' ');

    setColor(good ? COLOR_BANNER_GOOD : COLOR_BANNER);

    cout << " " << text << " ";

    resetColor();

    cout << "\n\n" << indent << bar << "\n\n";
}

void Console::centerText(const string& text) {
    int left = (BANNER_WIDTH - (int)text.length()) / 2;

    if (left < 0)
        left = 0;

    cout << "\n" << string(BANNER_INDENT + left, ' ')
        << text << "\n\n";
}

void Console::section(const string& title) {
    setColor(COLOR_INFO);

    cout << "\n==================== "
        << title
        << " ====================\n";

    resetColor();
}

void Console::message(const string& text, ConsoleColor c) {
    setColor(c);
    cout << text << "\n";
    resetColor();
}

string Console::readLine(const string& prompt) {
    cout << prompt << " ";

    string line;

    if (!getline(cin, line)) {
        resetColor();
        cout << "\nInput closed. Exiting the game.\n";
        exit(0);
    }

    return line;
}

int Console::readInt(const string& prompt) {
    string line = trimText(readLine(prompt));

    int value = 0;

    if (!parseNumber(line, value))
        throw InvalidInputException("Please type a valid number.");

    return value;
}

bool Console::readYesNo(const string& prompt) {
    string line = toUpper(trimText(readLine(prompt)));

    if (line == "Y" || line == "YES")
        return true;

    if (line == "N" || line == "NO")
        return false;

    throw InvalidInputException("Please answer with Y or N.");
}

string Console::toUpper(const string& s) {
    string result = s;

    for (size_t i = 0; i < result.length(); i++) {
        if (result[i] >= 'a' && result[i] <= 'z')
            result[i] = char(result[i] - 'a' + 'A');
    }

    return result;
}

string Console::prettify(const string& s) {
    string result = s;

    for (size_t i = 0; i < result.length(); i++) {
        if (result[i] == '_')
            result[i] = ' ';
    }

    return result;
}

string Console::padRight(const string& s, int width) {
    string result = s;

    while ((int)result.length() < width)
        result += ' ';

    return result;
}

ostream& operator<<(ostream& os, const Tile& t) {
    if (t.filled)
        os << "[" << t.tileLetter << "]";
    else
        os << "[ ]";

    return os;
}

bool operator==(const Tile& a, const Tile& b) {
    return a.tileLetter == b.tileLetter;
}

ostream& operator<<(ostream& os, const Location& l) {
    os << Console::padRight(
        Console::prettify(l.locName), 14
    ) << (l.locSearchFlag ? "SEARCHED" : "NOT SEARCHED");

    return os;
}

Character::Character(const string& name, const string& role, const string& nat)
    : characterName(name),
    characterRole(role),
    nationality(nat),
    isCulprit(false),
    interviewed(false) {
}

Character::~Character() {}

ostream& operator<<(ostream& os, const Character& c) {
    os << c.characterName << " (" << c.characterRole << ")";
    return os;
}

Detective::Detective(const string& name)
    : Character(name, "Detective", "Malay"),
    credibility(100),
    turns(0) {
}

Detective::~Detective() {}

void Detective::startNewCase(const string& name, int startingCredibility) {
    characterName = name;
    credibility = startingCredibility;
    turns = 0;
}

void Detective::loseCredibility(int amount) {
    credibility -= amount;

    if (credibility < 0)
        credibility = 0;
}

void Detective::useTurn() {
    turns++;
}

void Detective::display() const {
    cout << "  Detective " << characterName
        << " | Credibility: " << credibility
        << " | Turns used: " << turns << "\n";
}

Victim::Victim(const string& name, const string& role, const string& nat)
    : Character(name, role, nat),
    clueRowChar(WORD_2),
    letterClueChar('?'),
    boardPosChar(0) {
}

Victim::~Victim() {}

void Victim::display() const {
    cout << "  " << characterName
        << " (" << nationality << " Business Owner - VICTIM)\n";

    cout << "  \"My locker was emptied during my own party! Please, find the thief.\"\n";
}

Clue Victim::getClue() const {
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}

void Victim::setClueData(char letter, int pos) {
    letterClueChar = letter;
    boardPosChar = pos;
}

Suspect::Suspect(const string& name, const string& role, const string& nat)
    : Character(name, role, nat),
    clueRowChar(WORD_2),
    letterClueChar('?'),
    boardPosChar(0) {
}

Suspect::~Suspect() {}

Clue Suspect::getClue() const {
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}

void Suspect::setClueData(char letter, int pos) {
    letterClueChar = letter;
    boardPosChar = pos;
}

Partner::Partner(const string& n, const string& r, const string& nat)
    : Suspect(n, r, nat),
    BusinessRelations(n, r, nat) {
}

Partner::~Partner() {}

void Partner::display() const {
    cout << "  " << characterName
        << " (" << nationality << " " << characterRole << ")\n";

    cout << "  \"I was discussing contracts at the party. I have nothing to hide.\"\n";
}

PA::PA(const string& n, const string& r, const string& nat)
    : Suspect(n, r, nat),
    BusinessRelations(n, r, nat),
    CloseRelations(n, r, nat) {
}

PA::~PA() {}

void PA::display() const {
    cout << "  " << characterName
        << " (" << nationality << " Personal Assistant - Owner's right hand)\n";

    cout << "  \"I know all of my boss's secrets, and I hired you to uncover the truth.\"\n";
}

Cook::Cook(const string& n, const string& r, const string& nat)
    : HouseHelp(n, r, nat) {
}

Cook::~Cook() {}

void Cook::display() const {
    cout << "  " << characterName << " (" << nationality << " Cook)\n";
    cout << "  \"I never left the kitchen. The dinner would have burned!\"\n";
}

Guard::Guard(const string& n, const string& r, const string& nat)
    : HouseHelp(n, r, nat) {
}

Guard::~Guard() {}

void Guard::display() const {
    cout << "  " << characterName << " (" << nationality << " Guard)\n";
    cout << "  \"I watched the garden gate all night. Nobody suspicious passed me.\"\n";
}

Servant::Servant(const string& n, const string& r, const string& nat)
    : HouseHelp(n, r, nat) {
}

Servant::~Servant() {}

void Servant::display() const {
    cout << "  " << characterName << " (" << nationality << " Servant)\n";
    cout << "  \"I served drinks all evening. I saw people wandering upstairs.\"\n";
}

Child::Child(const string& n, const string& r, const string& nat)
    : Suspect(n, r, nat),
    CloseRelations(n, r, nat) {
}

Child::~Child() {}

void Child::display() const {
    cout << "  " << characterName
        << " (" << nationality << " Owner's teenage Child)\n";

    cout << "  \"I am scared... I heard footsteps near the study room!\"\n";
}

TileRack::TileRack(int cap)
    : tiles(cap), positions(cap) {
}

TileRack::TileRack(const TileRack& other)
    : tiles(other.tiles), positions(other.positions) {
}

TileRack& TileRack::operator=(const TileRack& other) {
    if (this != &other) {
        tiles = other.tiles;
        positions = other.positions;
    }

    return *this;
}

TileRack::~TileRack() {}

void TileRack::addTile(char letter, int position) {
    if (isFull())
        throw RackFullException("The rack is full. No more letters can be stored.");

    tiles.add(Tile(letter, true));
    positions.add(position);
}

Tile TileRack::removeTile() {
    if (isEmpty())
        throw RackEmptyException("The rack is empty. There is no letter to remove.");

    Tile last = tiles[tiles.getCount() - 1];

    tiles.removeLast();
    positions.removeLast();

    return last;
}

void TileRack::clear() {
    tiles.clear();
    positions.clear();
}

void TileRack::display() const {
    if (isEmpty()) {
        cout << "(empty)";
        return;
    }

    for (int i = 0; i < tiles.getCount(); i++) {
        cout << tiles[i].tileLetter
            << "(" << positions[i] << ") ";
    }
}

string TileRack::operator+(const TileRack& other) const {
    string merged = "";

    for (int i = 0; i < tiles.getCount(); i++)
        merged += tiles[i].tileLetter;

    merged += " ";

    for (int i = 0; i < other.tiles.getCount(); i++)
        merged += other.tiles[i].tileLetter;

    return merged;
}

Scrabble::Scrabble() {
    board[WORD_1] = DynamicArray<Tile>(WORD1_LENGTH);
    board[WORD_2] = DynamicArray<Tile>(WORD2_LENGTH);

    answer[WORD_1] = DynamicArray<Tile>(WORD1_LENGTH);
    answer[WORD_2] = DynamicArray<Tile>(WORD2_LENGTH);

    solved[0] = solved[1] = false;
}

Scrabble::Scrabble(const Scrabble& other) {
    for (int r = 0; r < 2; r++) {
        board[r] = other.board[r];
        answer[r] = other.answer[r];
        solved[r] = other.solved[r];
    }
}

Scrabble& Scrabble::operator=(const Scrabble& other) {
    if (this != &other) {
        for (int r = 0; r < 2; r++) {
            board[r] = other.board[r];
            answer[r] = other.answer[r];
            solved[r] = other.solved[r];
        }
    }

    return *this;
}

Scrabble::~Scrabble() {}

void Scrabble::loadWords(const string& word1, const string& word2) {
    if ((int)word1.length() != WORD1_LENGTH ||
        (int)word2.length() != WORD2_LENGTH) {

        throw InvalidWordException(
            "A clue word has the wrong length (Word 1 = 7 letters, Word 2 = 8 letters)."
        );
    }

    board[WORD_1] = DynamicArray<Tile>(WORD1_LENGTH);
    board[WORD_2] = DynamicArray<Tile>(WORD2_LENGTH);

    answer[WORD_1] = DynamicArray<Tile>(WORD1_LENGTH);
    answer[WORD_2] = DynamicArray<Tile>(WORD2_LENGTH);

    for (int i = 0; i < WORD1_LENGTH; i++)
        answer[WORD_1][i] = Tile(word1[i], true);

    for (int i = 0; i < WORD2_LENGTH; i++)
        answer[WORD_2][i] = Tile(word2[i], true);

    solved[0] = solved[1] = false;
}

void Scrabble::placeLetter(const Clue& clue) {
    int length = board[clue.clueRow].getCapacity();

    if (clue.cluePosition < 1 || clue.cluePosition > length)
        throw InvalidPositionException("That letter has an impossible board position.");

    int index = clue.cluePosition - 1;

    if (board[clue.clueRow][index].filled)
        throw FilledSlotException("That slot on the Scrabble board is already filled.");

    board[clue.clueRow][index] = Tile(clue.clueLetter, true);
}

bool Scrabble::isRowComplete(WordRow row) const {
    for (int i = 0; i < board[row].getCapacity(); i++) {
        if (!board[row][i].filled)
            return false;
    }

    return true;
}

bool Scrabble::checkWord(WordRow row, const string& guess) {
    if (!isRowComplete(row))
        throw WordIncompleteException("That row is not complete yet. Collect all its letters first.");

    if ((int)guess.length() != answer[row].getCapacity())
        return false;

    for (int i = 0; i < (int)guess.length(); i++) {
        Tile typed(guess[i], true);

        if (!(typed == answer[row][i]))
            return false;
    }

    solved[row] = true;
    return true;
}

void Scrabble::displayRow(WordRow row) const {
    cout << "  Word " << (row + 1) << ": ";

    for (int i = 0; i < board[row].getCapacity(); i++) {
        if (board[row][i].filled)
            Console::setColor(COLOR_GOOD);

        cout << board[row][i];

        Console::resetColor();
        cout << " ";
    }

    if (solved[row])
        Console::message(" -> SOLVED", COLOR_GOOD);
    else if (isRowComplete(row))
        Console::message(" -> COMPLETE", COLOR_WARN);
    else
        cout << "\n";
}

void Scrabble::displayBoard() const {
    cout << "Scrabble:\n";

    displayRow(WORD_1);
    displayRow(WORD_2);
}

ostream& operator<<(ostream& os, const Scrabble& s) {
    for (int r = 0; r < 2; r++) {
        os << "Word " << (r + 1) << ": ";

        for (int i = 0; i < s.board[r].getCapacity(); i++)
            os << s.board[r][i] << " ";

        os << "\n";
    }

    return os;
}

Cottage::Cottage()
    : LocCach(LOCATION_COUNT) {
}

Cottage::Cottage(const Cottage& other)
    : LocCach(other.LocCach) {
}

Cottage& Cottage::operator=(const Cottage& other) {
    if (this != &other)
        LocCach = other.LocCach;

    return *this;
}

Cottage::~Cottage() {}

void Cottage::loadFromFile(const string& fileName, int culpritColumn) {
    ifstream in(fileName.c_str());

    if (!in)
        throw FileException(fileName + " was not found.");

    string line;

    if (!getline(in, line) || trimText(line).substr(0, 5) != "Place")
        throw FileException(fileName + " is corrupted (header line is wrong).");

    DynamicArray<Location> temp(LOCATION_COUNT);

    while (getline(in, line)) {
        if (trimText(line).empty())
            continue;

        string f[10];

        if (splitLine(line, f, 10) != 9)
            throw FileException(fileName + " is corrupted (wrong number of columns).");

        int pos = 0;

        if (!parseNumber(f[1], pos) ||
            pos < 1 ||
            pos > Scrabble::WORD1_LENGTH ||
            f[2 + culpritColumn].length() != 1) {

            throw FileException(fileName + " is corrupted (bad position or letter).");
        }

        if (temp.getCount() >= LOCATION_COUNT)
            throw FileException(fileName + " has too many lines.");

        Location loc;

        loc.locName = f[0];
        loc.boardPosLoc = pos;
        loc.letterClueLoc = f[2 + culpritColumn][0];
        loc.locRow = WORD_1;
        loc.locSearchFlag = false;

        temp.add(loc);
    }

    if (temp.getCount() != LOCATION_COUNT)
        throw FileException(fileName + " must contain exactly 7 locations.");

    LocCach = temp;
}

int Cottage::getLocationCount() const {
    return LocCach.getCount();
}

bool Cottage::isSearched(int index) const {
    return LocCach[index].locSearchFlag;
}

string Cottage::getLocationName(int index) const {
    return LocCach[index].locName;
}

Clue Cottage::peekLocation(int index) const {
    return Clue(
        LocCach[index].letterClueLoc,
        LocCach[index].boardPosLoc,
        LocCach[index].locRow
    );
}

void Cottage::markSearched(int index) {
    LocCach[index].locSearchFlag = true;
}

void Cottage::displayLocations() const {
    for (int i = 0; i < LocCach.getCount(); i++) {
        cout << (i + 1) << "- ";

        Console::setColor(
            LocCach[i].locSearchFlag ? COLOR_GOOD : COLOR_WARN
        );

        cout << LocCach[i] << "\n";

        Console::resetColor();
    }
}

GameRules::GameRules() {
    setDefaults();
}

void GameRules::setDefaults() {
    maxTurns = 25;
    startCredibility = 100;
    wrongTurnPenalty = 5;
    wrongWordPenalty = 10;

    winCondition = "Accuse_Correct_Culprit";
    loseCondition = "Credibility_Zero_Or_Turns_Exhausted";
}

void GameRules::loadFromFile(const string& fileName) {
    ifstream in(fileName.c_str());

    if (!in)
        throw FileException(fileName + " was not found.");

    GameRules temp;

    int found = 0;
    string line;

    while (getline(in, line)) {
        line = trimText(line);

        if (line.empty())
            continue;

        size_t eq = line.find('=');

        if (eq == string::npos)
            throw FileException(fileName + " is corrupted (missing '=').");

        string key = trimText(line.substr(0, eq));
        string value = trimText(line.substr(eq + 1));

        int n = 0;

        if (key == "Max_Turns") {
            if (!parseNumber(value, n) || n <= 0)
                throw FileException(fileName + " is corrupted (Max_Turns).");

            temp.maxTurns = n;
            found++;
        }
        else if (key == "Starting_Credibility") {
            if (!parseNumber(value, n) || n <= 0)
                throw FileException(fileName + " is corrupted (Starting_Credibility).");

            temp.startCredibility = n;
            found++;
        }
        else if (key == "Every_Wrong_Turn") {
            if (!parseNumber(value, n))
                throw FileException(fileName + " is corrupted (Every_Wrong_Turn).");

            temp.wrongTurnPenalty = (n < 0) ? -n : n;
            found++;
        }
        else if (key == "Every_Wrong_Word") {
            if (!parseNumber(value, n))
                throw FileException(fileName + " is corrupted (Every_Wrong_Word).");

            temp.wrongWordPenalty = (n < 0) ? -n : n;
            found++;
        }
        else if (key == "Win_Condition") {
            temp.winCondition = value;
            found++;
        }
        else if (key == "Lose_Condition") {
            temp.loseCondition = value;
            found++;
        }
    }

    if (found < 6)
        throw FileException(fileName + " is corrupted (some rules are missing).");

    *this = temp;
}

void GameRules::display() const {
    cout << "  Maximum turns ............ " << maxTurns << "\n";
    cout << "  Starting credibility ..... " << startCredibility << "\n";
    cout << "  Every wrong turn ......... -" << wrongTurnPenalty << " credibility\n";
    cout << "  Every wrong word ......... -" << wrongWordPenalty << " credibility\n";

    cout << "  WIN  : " << Console::prettify(winCondition) << "\n";
    cout << "  LOSE : " << Console::prettify(loseCondition) << "\n";
}

ScoreBoard::ScoreBoard(const string& file)
    : fileName(file) {
}

string ScoreBoard::todayDate() {
    time_t now = time(0);
    tm* local = localtime(&now);

    char buffer[16];

    strftime(buffer, sizeof(buffer), "%d-%m-%y", local);

    return string(buffer);
}

void ScoreBoard::addScore(
    const string& detective,
    const string& result,
    int credibility,
    int turnsLeft,
    const string& culprit) {

    ifstream test(fileName.c_str());

    bool existed = test.good();

    test.close();

    ofstream out(fileName.c_str(), ios::app);

    if (!out) {
#ifdef _WIN32
        system("mkdir leader >nul 2>&1");
#else
        system("mkdir -p leader");
#endif

        out.open(fileName.c_str(), ios::app);
    }

    if (!out)
        throw FileException(fileName + " could not be written.");

    if (!existed)
        out << "Detective|Result|Credibility|Turns_Left|Culprit|Date\n";

    out << detective << "|"
        << result << "|"
        << credibility << "|"
        << twoDigits(turnsLeft) << "|"
        << culprit << "|"
        << todayDate() << "\n";
}

void ScoreBoard::displayScores() const {
    ifstream in(fileName.c_str());

    if (!in)
        throw FileException(fileName + " was not found.");

    string line;

    if (!getline(in, line) || trimText(line).substr(0, 9) != "Detective")
        throw FileException(fileName + " is corrupted (header line is wrong).");

    cout << Console::padRight("DETECTIVE", 18)
        << Console::padRight("RESULT", 8)
        << Console::padRight("CREDIBILITY", 13)
        << Console::padRight("TURNS LEFT", 12)
        << Console::padRight("CULPRIT", 12)
        << "DATE\n";

    cout << string(70, '-') << "\n";

    int rows = 0;

    while (getline(in, line)) {
        if (trimText(line).empty())
            continue;

        string f[7];

        if (splitLine(line, f, 7) != 6)
            throw FileException(fileName + " is corrupted (wrong number of columns).");

        Console::setColor(f[1] == "WIN" ? COLOR_GOOD : COLOR_BAD);

        cout << Console::padRight(f[0], 18)
            << Console::padRight(f[1], 8)
            << Console::padRight(f[2], 13)
            << Console::padRight(f[3], 12)
            << Console::padRight(f[4], 12)
            << f[5] << "\n";

        Console::resetColor();

        rows++;
    }

    if (rows == 0)
        cout << "  No games have been played yet.\n";
}

GameEngine* GameEngine::instance = 0;

GameEngine::GameEngine()
    : detective("Detective"),
    locationRack(Cottage::LOCATION_COUNT),
    peopleRack(MAX_PEOPLE),
    scoreBoard(0),
    state(GameState::Menu),
    culpritColumn(0) {

    for (int i = 0; i < MAX_PEOPLE; i++)
        people[i] = 0;
}

GameEngine::~GameEngine() {
    clearPeople();
}

void GameEngine::clearPeople() {
    for (int i = 0; i < MAX_PEOPLE; i++) {
        delete people[i];
        people[i] = 0;
    }
}

GameEngine& GameEngine::getInstance() {
    if (instance == 0)
        instance = new GameEngine();

    return *instance;
}

void GameEngine::destroyInstance() {
    delete instance;
    instance = 0;
}

void GameEngine::showSplash() {
    Console::clear();

    Console::banner("WELCOME TO THE LOCKER HEIST!");

    Console::centerText("A Detective Game backed by Principles of OOP");

    cout << "A wealthy business owner's locker was robbed during a party.\n";
    cout << "Eight people were in the cottage and one of them is the culprit.\n";
    cout << "Visit the locations, interview everyone, solve the two words\n";
    cout << "on the Scrabble board and accuse the right person!\n";

    Console::pause();
}

void GameEngine::step() {
    switch (state) {
    case GameState::Menu:
        mainMenuStep();
        break;

    case GameState::Playing:
        gameTurnStep();
        break;

    case GameState::Won:
    case GameState::Lost:
        endGame();
        break;

    case GameState::Exit:
        break;
    }
}

void GameEngine::handleGameException(const GameException& e) {
    Console::message("\n" + e.what(), COLOR_BAD);

    if (state == GameState::Playing) {
        detective.loseCredibility(rules.getWrongTurnPenalty());

        if (e.usesTurn())
            detective.useTurn();

        Console::message(
            "Wrong step! -" + numberToText(rules.getWrongTurnPenalty()) + " credibility.",
            COLOR_BAD
        );

        checkEndConditions();
    }

    Console::pause();
}

void GameEngine::mainMenuStep() {
    Console::clear();

    Console::banner("WELCOME TO THE LOCKER HEIST!");
    Console::centerText("MAIN MENU");

    cout << "1- NEW GAME\n";
    cout << "2- LEADER / SCORE BOARD\n";
    cout << "3- ABOUT\n";
    cout << "4- RULES\n";
    cout << "5- EXIT\n";

    int value = Console::readInt("ENTER THE CHOICE :");

    if (value < 1 || value > 5)
        throw InvalidInputException("Choose a number from 1 to 5.");

    switch (static_cast<MenuChoice>(value)) {
    case MenuChoice::NewGame:
        startNewGame();
        break;

    case MenuChoice::LeaderBoard:
        Console::clear();
        Console::banner("LEADER / SCORE BOARD");

        if (scoreBoard == 0)
            throw FileException("Score board is not connected.");

        scoreBoard->displayScores();
        Console::pause();
        break;

    case MenuChoice::About:
        showAbout();
        break;

    case MenuChoice::Rules:
        showRules();
        break;

    case MenuChoice::Exit:
        Console::clear();
        Console::banner("THANKS FOR PLAYING!");
        state = GameState::Exit;
        break;
    }
}

void GameEngine::showAbout() {
    ifstream in("about.txt");

    if (!in)
        throw FileException("about.txt was not found.");

    Console::clear();

    string line;

    Console::setColor(COLOR_INFO);

    while (getline(in, line))
        cout << line << "\n";

    Console::resetColor();
    Console::pause();
}

void GameEngine::showRules() {
    GameRules shown;

    Console::clear();
    Console::banner("RULES");

    try {
        shown.loadFromFile("rules.txt");
    }
    catch (const GameException& e) {
        Console::message(e.what(), COLOR_BAD);
        Console::message("Default rules are shown instead.\n", COLOR_WARN);
    }

    shown.display();

    cout << "\n  - Every action uses one turn, except viewing the Scrabble board.\n";
    cout << "  - Wrong accusations cost the same credibility as a wrong word.\n";
    cout << "  - Interview limits: Victim >= 80, Child >= 75, Partners >= 50, PA >= 35,\n";
    cout << "    House help (Cook, Guard, Servant) can always be interviewed.\n";

    Console::pause();
}

void GameEngine::loadClueFile(
    const string& file,
    string roles[],
    string word1[],
    string word2[]) {

    ifstream in(file.c_str());

    if (!in)
        throw FileException(file + " was not found.");

    string line;

    if (!getline(in, line) || trimText(line).substr(0, 12) != "Culprit_Role")
        throw FileException(file + " is corrupted (header line is wrong).");

    int count = 0;

    while (getline(in, line)) {
        if (trimText(line).empty())
            continue;

        string f[4];

        if (count >= MAX_SUSPECTS || splitLine(line, f, 4) != 3)
            throw FileException(file + " is corrupted (wrong line count/columns).");

        if (f[0] != ROLE_ORDER[count])
            throw FileException(file + " is corrupted (profiles must follow the order Cook, Guard, Servant, Partner_1, Partner_2, PA, Child).");

        if ((int)f[1].length() != Scrabble::WORD1_LENGTH ||
            (int)f[2].length() != Scrabble::WORD2_LENGTH) {

            throw FileException(file + " is corrupted (Word_1 needs 7 letters, Word_2 needs 8).");
        }

        roles[count] = f[0];
        word1[count] = Console::toUpper(f[1]);
        word2[count] = Console::toUpper(f[2]);

        count++;
    }

    if (count != MAX_SUSPECTS)
        throw FileException(file + " must contain exactly 7 profiles.");
}

Character* GameEngine::createCharacter(
    const string& role,
    const string& name,
    const string& nat) {

    if (role == "Victim")
        return new Victim(name, role, nat);

    if (role == "Cook")
        return new Cook(name, role, nat);

    if (role == "Guard")
        return new Guard(name, role, nat);

    if (role == "Servant")
        return new Servant(name, role, nat);

    if (role == "Child")
        return new Child(name, role, nat);

    if (role == "Partner_1" || role == "Partner_2")
        return new Partner(name, role, nat);

    if (role == "PA")
        return new PA(name, role, nat);

    throw FileException("characters.txt contains an unknown role: " + role);
}

void GameEngine::loadCharacters(const string& file, int column) {
    ifstream in(file.c_str());

    if (!in)
        throw FileException(file + " was not found.");

    string line;

    if (!getline(in, line) || trimText(line).substr(0, 4) != "Name")
        throw FileException(file + " is corrupted (header line is wrong).");

    Character* temp[MAX_PEOPLE];

    for (int i = 0; i < MAX_PEOPLE; i++)
        temp[i] = 0;

    int count = 0;

    try {
        while (getline(in, line)) {
            if (trimText(line).empty())
                continue;

            string f[13];

            if (count >= MAX_PEOPLE || splitLine(line, f, 13) != 12)
                throw FileException(file + " is corrupted (wrong line count/columns).");

            if (f[1] != PEOPLE_ORDER[count])
                throw FileException(file + " is corrupted (people must follow the order Victim, Cook, Guard, Servant, Child, Partner_1, Partner_2, PA).");

            int w2pos = 0;

            if (!parseNumber(f[3], w2pos) ||
                w2pos < 1 ||
                w2pos > Scrabble::WORD2_LENGTH ||
                f[4 + column].length() != 1) {

                throw FileException(file + " is corrupted (bad position or letter).");
            }

            Character* person = createCharacter(f[1], f[0], f[2]);

            temp[count++] = person;

            person->setClueData(f[4 + column][0], w2pos);
        }

        if (count != MAX_PEOPLE)
            throw FileException(file + " must contain exactly 8 people.");
    }
    catch (...) {
        for (int i = 0; i < MAX_PEOPLE; i++)
            delete temp[i];

        throw;
    }

    clearPeople();

    for (int i = 0; i < MAX_PEOPLE; i++) {
        people[i] = temp[i];

        people[i]->isCulprit = (people[i]->getRole() == culpritRole);
        people[i]->interviewed = false;
    }
}

void GameEngine::startNewGame() {
    string roles[MAX_SUSPECTS];
    string word1[MAX_SUSPECTS];
    string word2[MAX_SUSPECTS];

    loadClueFile("clue.txt", roles, word1, word2);

    GameRules newRules;

    try {
        newRules.loadFromFile("rules.txt");
    }
    catch (const GameException& e) {
        Console::message(e.what(), COLOR_BAD);
        Console::message("Falling back to the default rules.", COLOR_WARN);
        newRules.setDefaults();
    }

    int column = rand() % MAX_SUSPECTS;

    Cottage newCottage;
    newCottage.loadFromFile("locations.txt", column);

    Scrabble newScrabble;
    newScrabble.loadWords(word1[column], word2[column]);

    culpritRole = roles[column];

    loadCharacters("characters.txt", column);

    for (int i = 0; i < MAX_PEOPLE; i++) {
        if (people[i]->getIsCulprit()) {
            culpritName = people[i]->getName();
            culpritNationality = people[i]->getNationality();
        }
    }

    culpritColumn = column;

    Console::clear();
    Console::banner("NEW GAME");

    string name;

    while (true) {
        name = trimText(
            Console::readLine("ENTER DETECTIVE NAME (use _ or . instead of a space) :")
        );

        if (name.empty()) {
            Console::message("The name cannot be empty.", COLOR_BAD);
            continue;
        }

        if (name.find(' ') != string::npos || name.find('\t') != string::npos) {
            Console::message(
                "Spaces are not allowed. Use an underscore ( _ ) or a dot ( . ) instead.",
                COLOR_BAD
            );

            continue;
        }

        break;
    }

    rules = newRules;
    cottage = newCottage;
    scrabble = newScrabble;

    locationRack.clear();
    peopleRack.clear();

    detective.startNewCase(name, rules.getStartCredibility());

    endReason = "";
    state = GameState::Playing;

    Console::message(
        "\nA culprit has been secretly chosen. The game begins!\n",
        COLOR_GOOD
    );

    rules.display();
    Console::pause();
}

void GameEngine::showStatus() const {
    Console::setColor(COLOR_INFO);

    cout << "DETECTIVE " << detective.getName();

    Console::resetColor();

    cout << "   |   Credibility: " << detective.getCredibility()
        << "   |   Turns used: " << detective.getTurns()
        << "/" << rules.getMaxTurns() << "\n";

    cout << "Rack - Locations : ";
    locationRack.display();
    cout << "\n";

    cout << "Rack - People    : ";
    peopleRack.display();
    cout << "\n";

    cout << "Merged clue      : " << (locationRack + peopleRack) << "\n\n";

    scrabble.displayBoard();
}

void GameEngine::gameTurnStep() {
    Console::clear();

    showStatus();

    Console::section("GAME MENU");

    cout << "1- VISIT A LOCATION\n";
    cout << "2- INTERVIEW A PERSON\n";
    cout << "3- VIEW SCRABBLE BOARD (FREE - NO TURN)\n";
    cout << "4- FORM A WORD\n";
    cout << "5- ACCUSE A SUSPECT\n";
    cout << "6- QUIT\n";

    cout << "\n--- TURN " << (detective.getTurns() + 1) << " ---\n";

    int choice = Console::readInt("ENTER THE CHOICE :");

    switch (choice) {
    case 1:
        visitLocation();
        break;

    case 2:
        interviewPerson();
        break;

    case 3:
        viewBoard();
        break;

    case 4:
        formWord();
        break;

    case 5:
        accuseSuspect();
        break;

    case 6:
        quitGame();
        break;

    default:
        throw InvalidInputException("Choose a number from 1 to 6.");
    }

    checkEndConditions();
}

void GameEngine::showClueFound(const Clue& c) {
    Console::setColor(COLOR_GOOD);

    cout << "\n  +--------------------------------------------------+\n";

    cout << "  |  Letter " << c.clueLetter
        << " collected at position " << c.cluePosition
        << " of Word " << (c.clueRow + 1) << ".\n";

    cout << "  |  The letter is placed on the Scrabble board.\n";

    cout << "  +--------------------------------------------------+\n";

    Console::resetColor();
}

void GameEngine::visitLocation() {
    Console::section("LOCATION MENU");

    cottage.displayLocations();

    cout << "0- BACK\n";

    int pick = Console::readInt("PICK :");

    if (pick == 0)
        return;

    if (pick < 1 || pick > cottage.getLocationCount())
        throw InvalidPositionException("There is no location with that number.");

    int index = pick - 1;

    string name = Console::prettify(cottage.getLocationName(index));

    if (cottage.isSearched(index)) {
        Console::message(
            "\nYou have already searched the " + name + ".",
            COLOR_WARN
        );

        if (!Console::readYesNo("Search it again? (Y/N) :"))
            return;

        Clue again = cottage.peekLocation(index);

        cout << "\n  Letter " << again.clueLetter
            << " is at position " << again.cluePosition
            << " of Word 1.\n";

        detective.useTurn();
    }
    else {
        Console::message(
            "\nYou have NOT searched the " + name + " yet.",
            COLOR_WARN
        );

        if (!Console::readYesNo("Search? (Y/N) :"))
            return;

        Clue found = cottage.peekLocation(index);

        locationRack.addTile(found.clueLetter, found.cluePosition);

        scrabble.placeLetter(found);

        cottage.markSearched(index);

        showClueFound(found);

        detective.useTurn();
    }

    Console::pause();
}

void GameEngine::interviewPerson() {
    Console::section("CHARACTER MENU");

    for (int i = 0; i < MAX_PEOPLE; i++) {
        cout << (i + 1) << "- "
            << Console::padRight(
                people[i]->getName() + " (" + people[i]->getRole() + ")",
                28
            );

        Console::setColor(
            people[i]->isInterviewed() ? COLOR_GOOD : COLOR_WARN
        );

        cout << (people[i]->isInterviewed()
            ? "INTERVIEWED"
            : "NOT INTERVIEWED");

        Console::resetColor();

        if (people[i]->requiredCredibility() > 0 &&
            !people[i]->isInterviewed()) {

            cout << "  (needs credibility >= "
                << people[i]->requiredCredibility() << ")";
        }

        cout << "\n";
    }

    cout << "0- BACK\n";

    int pick = Console::readInt("PICK :");

    if (pick == 0)
        return;

    if (pick < 1 || pick > MAX_PEOPLE)
        throw InvalidPositionException("There is no person with that number.");

    Character* person = people[pick - 1];

    if (detective.getCredibility() < person->requiredCredibility()) {
        throw CredibilityException(
            person->getName() + " refuses to talk. You need credibility >= " +
            numberToText(person->requiredCredibility()) +
            " (yours: " + numberToText(detective.getCredibility()) + ")."
        );
    }

    if (person->isInterviewed()) {
        Console::message(
            "\nYou have already interviewed " + person->getName() + ".",
            COLOR_WARN
        );

        if (!Console::readYesNo("Interview again? (Y/N) :"))
            return;

        cout << "\n";

        person->display();

        Clue again = person->getClue();

        cout << "\n  Letter " << again.clueLetter
            << " is at position " << again.cluePosition
            << " of Word 2.\n";

        detective.useTurn();
    }
    else {
        Console::message(
            "\nYou have NOT interviewed " + person->getName() + " yet.",
            COLOR_WARN
        );

        if (!Console::readYesNo("Interview? (Y/N) :"))
            return;

        cout << "\n";

        person->display();

        Clue found = person->getClue();

        peopleRack.addTile(found.clueLetter, found.cluePosition);

        scrabble.placeLetter(found);

        person->interviewed = true;

        showClueFound(found);

        detective.useTurn();
    }

    Console::pause();
}

void GameEngine::viewBoard() {
    Console::section("SCRABBLE BOARD");

    cout << "\n";

    scrabble.displayBoard();

    cout << "\nRack - Locations : ";
    locationRack.display();

    cout << "\nRack - People    : ";
    peopleRack.display();

    cout << "\nMerged clue      : " << (locationRack + peopleRack) << "\n";

    Console::pause();
}

void GameEngine::formWord() {
    Console::section("FORM A WORD");

    cout << "1- WORD 1 (LOCATIONS)\n";
    cout << "2- WORD 2 (CHARACTERS)\n";
    cout << "0- BACK\n";

    int pick = Console::readInt("ENTER THE CHOICE :");

    if (pick == 0)
        return;

    if (pick != 1 && pick != 2)
        throw InvalidInputException("Choose 1, 2 or 0.");

    WordRow row = (pick == 1) ? WORD_1 : WORD_2;

    if (scrabble.isSolved(row)) {
        Console::message("That word is already solved.", COLOR_WARN);
        Console::pause();
        return;
    }

    if (!scrabble.isRowComplete(row)) {
        throw WordIncompleteException(
            "Word " + numberToText(pick) +
            " is not complete yet. Collect all its letters first."
        );
    }

    while (true) {
        string guess = Console::toUpper(
            trimText(Console::readLine("TYPE THE WORD (0 TO CANCEL) :"))
        );

        if (guess == "0")
            return;

        if (guess.empty())
            throw InvalidWordException("The word cannot be empty.");

        for (size_t i = 0; i < guess.length(); i++) {
            if (guess[i] < 'A' || guess[i] > 'Z')
                throw InvalidWordException("A word contains letters only.");
        }

        bool correct = scrabble.checkWord(row, guess);

        detective.useTurn();

        if (correct) {
            Console::message(
                "\nCORRECT! Word " + numberToText(pick) + " is " + guess + ".",
                COLOR_GOOD
            );

            if (scrabble.bothSolved()) {
                Console::setColor(COLOR_BANNER_GOOD);

                cout << " BOTH WORDS SOLVED! The words point to: "
                    << culpritNationality << " " << culpritRole << " ";

                Console::resetColor();

                cout << "\n  Culprit: "
                    << culpritName << " (" << culpritRole << ")\n";
            }

            Console::pause();
            return;
        }

        detective.loseCredibility(rules.getWrongWordPenalty());

        Console::message(
            "WRONG WORD! -" + numberToText(rules.getWrongWordPenalty()) +
            " credibility.",
            COLOR_BAD
        );

        checkEndConditions();

        if (state != GameState::Playing)
            return;

        cout << "Credibility left: "
            << detective.getCredibility() << "\n";
    }
}

void GameEngine::accuseSuspect() {
    Console::section("ACCUSE A SUSPECT");

    for (int i = 1; i < MAX_PEOPLE; i++) {
        cout << i << "- " << people[i]->getName()
            << " (" << people[i]->getRole() << ")\n";
    }

    cout << "0- BACK\n";

    int pick = Console::readInt("WHO IS THE CULPRIT? :");

    if (pick == 0)
        return;

    if (pick < 1 || pick >= MAX_PEOPLE)
        throw InvalidPositionException("There is no suspect with that number.");

    Character* suspect = people[pick];

    if (!Console::readYesNo("Accuse " + suspect->getName() + "? (Y/N) :"))
        return;

    detective.useTurn();

    if (suspect->getIsCulprit()) {
        Console::message(
            "\n" + suspect->getName() + " is the culprit!",
            COLOR_GOOD
        );

        endReason = "You caught the culprit.";
        state = GameState::Won;

        Console::pause();
    }
    else {
        detective.loseCredibility(rules.getWrongWordPenalty());

        Console::message(
            "\nWrong accusation! " + suspect->getName() +
            " is innocent. -" +
            numberToText(rules.getWrongWordPenalty()) +
            " credibility.",
            COLOR_BAD
        );

        Console::pause();
    }
}

void GameEngine::quitGame() {
    if (Console::readYesNo("Are you sure you want to quit? (Y/N) :")) {
        endReason = "You abandoned the investigation.";
        state = GameState::Lost;
    }
}

void GameEngine::checkEndConditions() {
    if (state != GameState::Playing)
        return;

    if (detective.getCredibility() <= 0) {
        endReason = "Your credibility reached zero.";
        state = GameState::Lost;
    }
    else if (detective.getTurns() >= rules.getMaxTurns()) {
        endReason = "You ran out of turns.";
        state = GameState::Lost;
    }
}

void GameEngine::endGame() {
    bool won = (state == GameState::Won);

    int turnsLeft = rules.getMaxTurns() - detective.getTurns();

    if (turnsLeft < 0)
        turnsLeft = 0;

    Console::clear();

    Console::banner(
        detective.getName() + (won ? " WIN!" : " LOSE!"),
        won
    );

    cout << "  " << endReason << "\n\n";

    cout << "  Final credibility : "
        << detective.getCredibility() << "\n";

    cout << "  Turns used        : "
        << detective.getTurns() << "\n";

    cout << "  Culprit           : "
        << culpritRole << " "
        << culpritName << " ("
        << culpritNationality << ")\n\n";

    try {
        if (scoreBoard != 0) {
            scoreBoard->addScore(
                detective.getName(),
                won ? "WIN" : "LOSE",
                detective.getCredibility(),
                turnsLeft,
                culpritRole
            );

            Console::message(
                "  Result saved in leader/scoreBoard.txt",
                COLOR_INFO
            );
        }
    }
    catch (const GameException& e) {
        Console::message("  " + e.what(), COLOR_BAD);
    }

    state = GameState::Menu;

    Console::pause();
}
