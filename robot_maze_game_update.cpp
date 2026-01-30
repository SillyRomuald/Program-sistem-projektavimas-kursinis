#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <string>

using namespace std;

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

class GameObject
{
protected:
    int x, y;
    char symbol;

public:
    GameObject(int px, int py, char s) : x(px), y(py), symbol(s) {}
    virtual ~GameObject() {}

    int getX() const { return x; }
    int getY() const { return y; }
    char getSymbol() const { return symbol; }

    virtual void draw() const
    {
        cout << symbol;
    }
};

class Wall : public GameObject
{
public:
    Wall(int x, int y) : GameObject(x, y, '#') {}
};

class Key : public GameObject
{
private:
    bool collected;

public:
    Key(int x, int y) : GameObject(x, y, 'K'), collected(false) {}

    bool isCollected() const { return collected; }
    void collect() { collected = true; }
};

class Door : public GameObject
{
private:
    bool locked;

public:
    Door(int x, int y) : GameObject(x, y, 'D'), locked(true) {}

    bool isLocked() const { return locked; }
    void unlock()
    {
        locked = false;
        symbol = 'd';
    }
};

class Trap : public GameObject
{
public:
    Trap(int x, int y) : GameObject(x, y, 'X') {}
};

class Exit : public GameObject
{
public:
    Exit(int x, int y) : GameObject(x, y, 'E') {}
};

class GameObjectFactory
{
public:
    static GameObject *create(char type, int x, int y)
    {
        switch (type)
        {
        case '#':
            return new Wall(x, y);
        case 'K':
            return new Key(x, y);
        case 'D':
            return new Door(x, y);
        case 'X':
            return new Trap(x, y);
        case 'E':
            return new Exit(x, y);
        default:
            return nullptr;
        }
    }
};

class Robot
{
private:
    int x, y;
    int keys;
    int visionRange;
    bool alive;

public:
    Robot(int startX, int startY) : x(startX), y(startY), keys(0),
                                    visionRange(3), alive(true) {}

    int getX() const { return x; }
    int getY() const { return y; }
    int getKeys() const { return keys; }
    bool isAlive() const { return alive; }
    int getVisionRange() const { return visionRange; }

    void move(int dx, int dy)
    {
        x += dx;
        y += dy;
    }

    void collectKey() { keys++; }
    void die() { alive = false; }

    bool hasKeys() const { return keys > 0; }
    void useKey()
    {
        if (keys > 0)
            keys--;
    }
};

class GameBoard
{
private:
    int width, height;
    vector<vector<char>> board;
    vector<vector<bool>> explored;
    vector<Wall *> walls;
    vector<Key *> keys;
    vector<Door *> doors;
    vector<Trap *> traps;
    Exit *exitPoint;
    Robot *robot;
    bool gameWon;

public:
    GameBoard(int w, int h) : width(w), height(h), gameWon(false)
    {
        board.resize(height, vector<char>(width, '.'));
        explored.resize(height, vector<bool>(width, false));

        robot = new Robot(1, 1);
        generateLevel();
    }

    ~GameBoard()
    {
        delete robot;
        delete exitPoint;
        for (auto w : walls)
            delete w;
        for (auto k : keys)
            delete k;
        for (auto d : doors)
            delete d;
        for (auto t : traps)
            delete t;
    }

    void generateLevel()
    {
        for (int i = 0; i < width; i++)
        {
            walls.push_back(new Wall(i, 0));
            walls.push_back(new Wall(i, height - 1));
            board[0][i] = '#';
            board[height - 1][i] = '#';
        }
        for (int i = 0; i < height; i++)
        {
            walls.push_back(new Wall(0, i));
            walls.push_back(new Wall(width - 1, i));
            board[i][0] = '#';
            board[i][width - 1] = '#';
        }

        for (int i = 0; i < 15; i++)
        {
            int wx = rand() % (width - 2) + 1;
            int wy = rand() % (height - 2) + 1;
            if (board[wy][wx] == '.')
            {
                auto wall = static_cast<Wall *>(GameObjectFactory::create('#', wx, wy));
                walls.push_back(wall);
                board[wy][wx] = '#';
            }
        }

        for (int i = 0; i < 3; i++)
        {
            int kx, ky;
            do
            {
                kx = rand() % (width - 2) + 1;
                ky = rand() % (height - 2) + 1;
            } while (board[ky][kx] != '.');

            auto key = static_cast<Key *>(GameObjectFactory::create('K', kx, ky));
            keys.push_back(key);
            board[ky][kx] = 'K';
        }

        for (int i = 0; i < 2; i++)
        {
            int dx, dy;
            do
            {
                dx = rand() % (width - 2) + 1;
                dy = rand() % (height - 2) + 1;
            } while (board[dy][dx] != '.');

            doors.push_back(new Door(dx, dy));
            board[dy][dx] = 'D';
        }

        for (int i = 0; i < 8; i++)
        {
            int tx, ty;
            do
            {
                tx = rand() % (width - 2) + 1;
                ty = rand() % (height - 2) + 1;
            } while (board[ty][tx] != '.');

            auto trap = static_cast<Trap *>(GameObjectFactory::create('X', tx, ty));
            traps.push_back(trap);
            board[ty][tx] = 'X';
        }

        int ex, ey;
        do
        {
            ex = rand() % (width - 2) + 1;
            ey = rand() % (height - 2) + 1;
        } while (board[ey][ex] != '.' || (abs(ex - 1) + abs(ey - 1)) < 10);

        exitPoint = new Exit(ex, ey);
        board[ey][ex] = 'E';
    }

    void draw()
    {
        clearScreen();

        cout << "================================================\n";
        cout << "   POZEMINIU ROBOTAS - Fog of War             \n";
        cout << "================================================\n";
        cout << "Raktai: " << robot->getKeys() << " | Valdymas: w/a/s/d | q - Iseiti\n\n";

        int rx = robot->getX();
        int ry = robot->getY();
        int range = robot->getVisionRange();

        for (int y = max(0, ry - range); y <= min(height - 1, ry + range); y++)
        {
            for (int x = max(0, rx - range); x <= min(width - 1, rx + range); x++)
            {
                explored[y][x] = true;
            }
        }

        for (int y = 0; y < height; y++)
        {
            cout << "  ";
            for (int x = 0; x < width; x++)
            {
                if (x == rx && y == ry)
                {
                    cout << 'R' << ' ';
                }
                else if (abs(x - rx) <= range && abs(y - ry) <= range)
                {
                    cout << board[y][x] << ' ';
                }
                else if (explored[y][x])
                {
                    cout << ". ";
                }
                else
                {
                    cout << "? ";
                }
            }
            cout << '\n';
        }

        cout << "\n  Legenda:\n";
        cout << "  R - Robotas  K - Raktas  D - Uzrakinta durys\n";
        cout << "  d - Atrakinta  X - Spastai  E - Isejimas  # - Siena\n";
        cout << "  ? - Netyrinet  . - Tyrinet, bet nematoma\n";
    }

    bool moveRobot(int dx, int dy)
    {
        int newX = robot->getX() + dx;
        int newY = robot->getY() + dy;

        if (newX < 0 || newX >= width || newY < 0 || newY >= height)
            return false;

        char cell = board[newY][newX];

        if (cell == '#')
            return false;

        if (cell == 'D')
        {
            if (robot->hasKeys())
            {
                for (auto door : doors)
                {
                    if (door->getX() == newX && door->getY() == newY && door->isLocked())
                    {
                        door->unlock();
                        board[newY][newX] = 'd';
                        robot->useKey();
                        draw();
                        cout << "\n  > Durys atrakintos! Panaudotas raktas.\n";
                        cout << "  Spauskite Enter...";
                        cin.ignore();
                        cin.get();
                        break;
                    }
                }
            }
            else
            {
                draw();
                cout << "\n  > Durys uzrakintos! Reikia rakto.\n";
                cout << "  Spauskite Enter...";
                cin.ignore();
                cin.get();
                return false;
            }
        }

        robot->move(dx, dy);

        if (cell == 'K')
        {
            for (auto key : keys)
            {
                if (key->getX() == newX && key->getY() == newY && !key->isCollected())
                {
                    key->collect();
                    robot->collectKey();
                    board[newY][newX] = '.';
                    draw();
                    cout << "\n  > Surastas raktas!\n";
                    cout << "  Spauskite Enter...";
                    cin.ignore();
                    cin.get();
                    break;
                }
            }
        }

        if (cell == 'X')
        {
            robot->die();
            draw();
            cout << "\n  > Robotas pateko i spastus!\n";
            cout << "  Spauskite Enter...";
            cin.ignore();
            cin.get();
        }

        if (cell == 'E')
        {
            gameWon = true;
            draw();
            cout << "\n  > Sveikiname! Pasiekete isejima!\n";
            cout << "  Spauskite Enter...";
            cin.ignore();
            cin.get();
        }

        return true;
    }

    bool isGameOver() const
    {
        return !robot->isAlive() || gameWon;
    }

    bool hasWon() const { return gameWon; }
};

class Game
{
private:
    GameBoard *board;
    bool running;

public:
    Game() : running(true)
    {
        srand(time(0));
        board = new GameBoard(25, 15);
    }

    ~Game()
    {
        delete board;
    }

    void run()
    {
        while (running && !board->isGameOver())
        {
            board->draw();
            handleInput();
        }

        board->draw();

        if (board->hasWon())
        {
            cout << "\n  ==========================================\n";
            cout << "  ||  LAIMEJOTE! Isejimas rastas!        ||\n";
            cout << "  ==========================================\n";
        }
        else
        {
            cout << "\n  ==========================================\n";
            cout << "  ||  PRALAIMEJOTE! Robotas zuvo.       ||\n";
            cout << "  ==========================================\n";
        }

        cout << "\n  Spauskite Enter...";
        cin.ignore();
        cin.get();
    }

    void handleInput()
    {
        cout << "\n  Jusu ejimas (w/a/s/d arba q): ";
        char key;
        cin >> key;

        switch (key)
        {
        case 'w':
        case 'W':
            board->moveRobot(0, -1);
            break;
        case 's':
        case 'S':
            board->moveRobot(0, 1);
            break;
        case 'a':
        case 'A':
            board->moveRobot(-1, 0);
            break;
        case 'd':
        case 'D':
            board->moveRobot(1, 0);
            break;
        case 'q':
        case 'Q':
            running = false;
            break;
        }
    }
};

int main()
{
    cout << "================================================\n";
    cout << "       Sveiki atvyke i POZEMINIU ROBOTAS!      \n";
    cout << "================================================\n";
    cout << "\nTikslas: Rinkite raktus (K), atrakinkite duris (D)\n";
    cout << "ir raskite isejima (E), vengdami spastu (X)!\n\n";
    cout << "Spauskite Enter, kad pradetumete...";
    cin.get();

    Game game;
    game.run();

    return 0;
}