
#ifndef HEIST_H
#define HEIST_H

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// Stores the word rows used by the game.
enum WordRow
{
    WORD_1 = 0,
    WORD_2 = 1
};

// Represents the current game state.
enum class GameState
{
    Menu,
    Playing,
    Won,
    Lost,
    Exit
};

// Represents the available menu options.
enum class MenuChoice
{
    NewGame = 1,
    LeaderBoard = 2,
    About = 3,
    Rules = 4,
    Exit = 5
};

// Defines console display colors.
enum ConsoleColor
{
    COLOR_NORMAL,
    COLOR_BANNER,
    COLOR_BANNER_GOOD,
    COLOR_GOOD,
    COLOR_BAD,
    COLOR_INFO,
    COLOR_WARN
};

// Base class for all game-related errors.
class GameException
{
protected:
    string message;

public:
    // Initializes the error message with a common prefix.
    // Provides a standard message for all derived exceptions.
    GameException(const string& msg)
        : message(string("HEIST ERROR: ") + msg)
    {
    }

    virtual ~GameException() {}

    // Returns the formatted error message.
    virtual string what() const
    {
        return message;
    }

    // Determines whether the error consumes a game turn.
    virtual bool usesTurn() const
    {
        return true;
    }
};

// Handles invalid user input.
class InvalidInputException : public GameException
{
public:
    InvalidInputException(const string& m) : GameException(m) {}

    virtual bool usesTurn() const
    {
        return false;
    }
};

// Handles incorrect word entries.
class InvalidWordException : public GameException
{
public:
    InvalidWordException(const string& m) : GameException(m) {}

    virtual bool usesTurn() const
    {
        return false;
    }
};

// Handles incomplete words.
class WordIncompleteException : public GameException
{
public:
    WordIncompleteException(const string& m) : GameException(m) {}
};

// Handles invalid board positions.
class InvalidPositionException : public GameException
{
public:
    InvalidPositionException(const string& m) : GameException(m) {}
};

// Handles already occupied board slots.
class FilledSlotException : public GameException
{
public:
    FilledSlotException(const string& m) : GameException(m) {}
};

// Handles a full tile rack.
class RackFullException : public GameException
{
public:
    RackFullException(const string& m) : GameException(m) {}
};

// Handles an empty tile rack.
class RackEmptyException : public GameException
{
public:
    RackEmptyException(const string& m) : GameException(m) {}
};

// Handles low player credibility.
class CredibilityException : public GameException
{
public:
    CredibilityException(const string& m) : GameException(m) {}
};

// Handles file-related errors.
class FileException : public GameException
{
public:
    FileException(const string& m) : GameException(m) {}

    virtual bool usesTurn() const
    {
        return false;
    }
};

// Stores one letter on the board or in the rack.
struct Tile
{
    char tileLetter;
    bool filled;

    Tile() : tileLetter(' '), filled(false) {}

    Tile(char letter, bool isFilled)
        : tileLetter(letter), filled(isFilled)
    {
    }

    friend ostream& operator<<(ostream& os, const Tile& t);
};

bool operator==(const Tile& a, const Tile& b);

// Stores a clue discovered during the game.
struct Clue
{
    char clueLetter;
    int cluePosition;
    WordRow clueRow;

    Clue() : clueLetter('?'), cluePosition(0), clueRow(WORD_1) {}

    Clue(char l, int p, WordRow r)
        : clueLetter(l), cluePosition(p), clueRow(r)
    {
    }
};

// Stores information about a cottage location.
struct Location
{
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;

    Location()
        : locName(""), letterClueLoc('?'), boardPosLoc(0),
        locRow(WORD_1), locSearchFlag(false)
    {
    }

    friend ostream& operator<<(ostream& os, const Location& l);
};

// Handles console output, colors and user input.
class Console
{
public:
    static const int BANNER_WIDTH = 40;
    static const int BANNER_INDENT = 25;

    // Initializes the console settings.
    // Prepares the display for the game.
    static void init();

    // Clears the console screen.
    // Provides a fresh display area.
    static void clear();

    // Changes the current console color.
    // Uses the selected color category.
    static void setColor(ConsoleColor c);

    // Restores the default console color.
    // Prevents colors from affecting later output.
    static void resetColor();

    // Waits for user input before continuing.
    // Allows the player to read displayed information.
    static void pause();

    // Displays a formatted game banner.
    // Supports normal and success banner styles.
    static void banner(const string& text, bool good = false);

    // Displays text in the center of the console.
    // Helps maintain a consistent layout.
    static void centerText(const string& text);

    // Displays a section heading.
    // Separates different parts of the game interface.
    static void section(const string& title);

    // Displays a message using the selected color.
    // Helps distinguish different message types.
    static void message(const string& text, ConsoleColor c);

    // Reads a complete line from the player.
    // Returns the entered text.
    static string readLine(const string& prompt);

    // Reads an integer from the player.
    // Handles the requested numeric input.
    static int readInt(const string& prompt);

    // Reads a yes or no response.
    // Returns the player's selected answer.
    static bool readYesNo(const string& prompt);

    // Converts a string into uppercase.
    // Returns the converted string.
    static string toUpper(const string& s);

    // Formats a string for display.
    // Improves the appearance of displayed text.
    static string prettify(const string& s);

    // Adds spaces to the right of a string.
    // Helps align console output.
    static string padRight(const string& s, int width);
};

// A dynamic array used by different game classes.
template <typename T>
class DynamicArray
{
private:
    T* data;
    int capacity;
    int count;

public:
    // Creates an array with the requested capacity.
    // Initializes its pointer and element count.
    DynamicArray(int cap = 0)
        : data(0), capacity(cap), count(0)
    {
        if (capacity > 0)
        {
            data = new T[capacity];
        }
    }

    // Creates an independent copy of another array.
    // Copies all existing elements into new memory.
    DynamicArray(const DynamicArray& other)
        : data(0), capacity(other.capacity), count(other.count)
    {
        if (capacity > 0)
        {
            data = new T[capacity];

            for (int i = 0; i < count; i++)
            {
                data[i] = other.data[i];
            }
        }
    }

   
    DynamicArray& operator=(const DynamicArray& other)
    {
        if (this != &other)
        {
            T* fresh = 0;

            if (other.capacity > 0)
            {
                fresh = new T[other.capacity];

                for (int i = 0; i < other.count; i++)
                {
                    fresh[i] = other.data[i];
                }
            }

            delete[] data;

            data = fresh;
            capacity = other.capacity;
            count = other.count;
        }

        return *this;
    }

    
    ~DynamicArray()
    {
        delete[] data;
    }

    
    T& operator[](int index)
    {
        if (index < 0 || index >= capacity)
        {
            throw InvalidPositionException("Index is outside the array.");
        }

        return data[index];
    }

    
    const T& operator[](int index) const
    {
        if (index < 0 || index >= capacity)
        {
            throw InvalidPositionException("Index is outside the array.");
        }

        return data[index];
    }

  
    void add(const T& item)
    {
        if (count >= capacity)
        {
            throw GameException("DynamicArray is full.");
        }

        data[count++] = item;
    }

  
    void removeLast()
    {
        if (count == 0)
        {
            throw GameException("DynamicArray is empty.");
        }

        count--;
    }

   
    void clear()
    {
        count = 0;
    }

    
    int getCount() const
    {
        return count;
    }

   
    int getCapacity() const
    {
        return capacity;
    }
};

class GameEngine;

class Character
{
    friend class GameEngine;

protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
    bool interviewed;

public:
    Character(const string& name = "", const string& role = "", const string& nat = "");

    virtual ~Character();

    virtual void display() const = 0;

    virtual int requiredCredibility() const
    {
        return 0;
    }

    virtual Clue getClue() const
    {
        return Clue();
    }

    virtual void setClueData(char, int) {}

    string getName() const
    {
        return characterName;
    }

    string getRole() const
    {
        return characterRole;
    }

    string getNationality() const
    {
        return nationality;
    }

    bool getIsCulprit() const
    {
        return isCulprit;
    }

    bool isInterviewed() const
    {
        return interviewed;
    }

    friend ostream& operator<<(ostream& os, const Character& c);
};

class Detective : public Character
{
private:
    int credibility;
    int turns;

public:
  
    Detective(const string& name = "Detective");

    virtual ~Detective();

   
    void startNewCase(const string& name, int startingCredibility);

    
    void loseCredibility(int amount);

    
    void useTurn();

    int getCredibility() const
    {
        return credibility;
    }

    int getTurns() const
    {
        return turns;
    }

    virtual void display() const;
};

class Victim : public Character
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Victim(const string& name, const string& role, const string& nat);

    virtual ~Victim();

    virtual void display() const;

    virtual int requiredCredibility() const
    {
        return 80;
    }

    virtual Clue getClue() const;
    virtual void setClueData(char letter, int pos);
};

class Suspect : public Character
{
protected:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Suspect(const string& name, const string& role, const string& nat);

    virtual ~Suspect();

    virtual Clue getClue() const;
    virtual void setClueData(char letter, int pos);
};

class BusinessRelations : virtual public Suspect
{
public:
    BusinessRelations(const string& n, const string& r, const string& nat)
        : Suspect(n, r, nat)
    {
    }

    virtual ~BusinessRelations() {}

    virtual int requiredCredibility() const
    {
        return 50;
    }
};

class HouseHelp : public Suspect
{
public:
    HouseHelp(const string& n, const string& r, const string& nat)
        : Suspect(n, r, nat)
    {
    }

    virtual ~HouseHelp() {}
};

class CloseRelations : virtual public Suspect
{
public:
    CloseRelations(const string& n, const string& r, const string& nat)
        : Suspect(n, r, nat)
    {
    }

    virtual ~CloseRelations() {}

    virtual int requiredCredibility() const
    {
        return 75;
    }
};

class Partner : public BusinessRelations
{
public:
    Partner(const string& n, const string& r, const string& nat);

    virtual ~Partner();

    virtual void display() const;
};

class PA : public BusinessRelations, public CloseRelations
{
public:
    PA(const string& n, const string& r, const string& nat);

    virtual ~PA();

    virtual void display() const;

    virtual int requiredCredibility() const
    {
        return 35;
    }
};

 class Cook : public HouseHelp
{
public:
    Cook(const string& n, const string& r, const string& nat);

    virtual ~Cook();

    virtual void display() const;
};

class Guard : public HouseHelp
{
public:
    Guard(const string& n, const string& r, const string& nat);

    virtual ~Guard();

    virtual void display() const;
};

class Servant : public HouseHelp
{
public:
    Servant(const string& n, const string& r, const string& nat);

    virtual ~Servant();

    virtual void display() const;
};

class Child : public CloseRelations
{
public:
    Child(const string& n, const string& r, const string& nat);

    virtual ~Child();

    virtual void display() const;
};

class TileRack
{
private:
    DynamicArray<Tile> tiles;
    DynamicArray<int> positions;

public:
    static const int RACK_CAPACITY = 8;

    TileRack(int cap = RACK_CAPACITY);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

   
    void addTile(char letter, int position);

    
    Tile removeTile();

   
    void clear();

    int getCount() const
    {
        return tiles.getCount();
    }

    bool isFull() const
    {
        return tiles.getCount() >= tiles.getCapacity();
    }

    bool isEmpty() const
    {
        return tiles.getCount() == 0;
    }

   
    void display() const;

    
    string operator+(const TileRack& other) const;
};

class Scrabble
{
private:
    DynamicArray<Tile> board[2];
    DynamicArray<Tile> answer[2];
    bool solved[2];

public:
    static const int WORD1_LENGTH = 7;
    static const int WORD2_LENGTH = 8;

    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

  
    void loadWords(const string& word1, const string& word2);

  
    void placeLetter(const Clue& clue);

    
    bool isRowComplete(WordRow row) const;

   
    bool checkWord(WordRow row, const string& guess);

    bool isSolved(WordRow row) const
    {
        return solved[row];
    }

    bool bothSolved() const
    {
        return solved[0] && solved[1];
    }

    void displayRow(WordRow row) const;

    
    void displayBoard() const;

    friend ostream& operator<<(ostream& os, const Scrabble& s);
};
class Cottage
{
private:
    DynamicArray<Location> LocCach;

public:
    static const int LOCATION_COUNT = 7;

    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    
    void loadFromFile(const string& fileName, int culpritColumn);


    int getLocationCount() const;

   
    bool isSearched(int index) const;

   
    string getLocationName(int index) const;

  
    Clue peekLocation(int index) const;

   
    void markSearched(int index);

   
    void displayLocations() const;
};


class GameRules
{
private:
    int maxTurns;
    int startCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;
    string winCondition;
    string loseCondition;

public:
    GameRules();

   
    void setDefaults();

   
    void loadFromFile(const string& fileName);

    int getMaxTurns() const
    {
        return maxTurns;
    }

    int getStartCredibility() const
    {
        return startCredibility;
    }

    int getWrongTurnPenalty() const
    {
        return wrongTurnPenalty;
    }

    int getWrongWordPenalty() const
    {
        return wrongWordPenalty;
    }


    void display() const;
};

class ScoreBoard
{
private:
    string fileName;

public:
    ScoreBoard(const string& file);

   
    void addScore(const string& detective, const string& result,
        int credibility, int turnsLeft, const string& culprit);


    void displayScores() const;

   
    static string todayDate();
};

class GameEngine
{
private:
    static GameEngine* instance;

    static const int MAX_PEOPLE = 8;
    static const int MAX_SUSPECTS = 7;

    Detective detective;
    Cottage cottage;
    Scrabble scrabble;

    TileRack locationRack;
    TileRack peopleRack;

    ScoreBoard* scoreBoard;

    GameRules rules;

    Character* people[MAX_PEOPLE];

    GameState state;

    int culpritColumn;

    string culpritRole;
    string culpritName;
    string culpritNationality;
    string endReason;

    GameEngine();

    
    GameEngine(const GameEngine&);

    GameEngine& operator=(const GameEngine&);

   
    ~GameEngine();

    void loadClueFile(const string& file, string roles[],
        string word1[], string word2[]);

    
    void loadCharacters(const string& file, int column);

    
    Character* createCharacter(const string& role,
        const string& name,
        const string& nat);

   
    void mainMenuStep();

    
    void gameTurnStep();

   
    void startNewGame();

   
    void showAbout();

    
    void showRules();

   
    void showStatus() const;

  
    void visitLocation();

  
    void interviewPerson();

   
    void viewBoard();

    
    void formWord();

    
    void accuseSuspect();

   
    void quitGame();

    
    void showClueFound(const Clue& c);

   
    void checkEndConditions();

 
    void endGame();

    void clearPeople();

public:
   
    static GameEngine& getInstance();

    static void destroyInstance();

   
    void setScoreBoard(ScoreBoard* sb)
    {
        scoreBoard = sb;
    }

    
    GameState getState() const
    {
        return state;
    }

   
    void showSplash();

   
    void step();

    
    void handleGameException(const GameException& e);
};

#endif
