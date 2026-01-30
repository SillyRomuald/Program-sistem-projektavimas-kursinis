#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>

using namespace std;

// ============================================
// PAGALBINĖ FUNKCIJA TESTAMS (vietoj assert)
// ============================================

void TEST_ASSERT(bool condition, const string &message)
{
    if (!condition)
    {
        throw runtime_error(message);
    }
}

// ============================================
// PAGRINDINĖS KLASĖS (supaprastintos testams)
// ============================================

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

class Robot
{
private:
    int x, y;
    int keys;
    int visionRange;
    bool alive;

public:
    Robot(int startX, int startY)
        : x(startX), y(startY), keys(0), visionRange(3), alive(true) {}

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

// UNIT TESTAI

// TEST 1: Roboto gyvybės būsenos pasikeitimas po spąstų
void test_robot_dies_in_trap()
{
    cout << "TEST 1: Roboto mirtis spastuose...\n";

    // Arrange
    Robot robot(5, 5);
    Trap trap(6, 5);

    // Assert pradinis
    TEST_ASSERT(robot.isAlive() == true, "Robotas turi būti gyvas pradžioje");

    // Act
    robot.move(1, 0);
    if (robot.getX() == trap.getX() && robot.getY() == trap.getY())
    {
        robot.die();
    }

    // Assert galutinis
    TEST_ASSERT(robot.isAlive() == false, "Robotas turi būti miręs po spąstų");
    TEST_ASSERT(robot.getX() == trap.getX(), "Robotas turi būti spąstų pozicijoje");

    cout << "  ✓ PRAEJO: Robotas tinkamai miršta spąstuose\n";
}

// TEST 2: Raktų skaičiavimo logika
void test_key_collection_count()
{
    cout << "TEST 2: Raktu rinkimo skaiciavimas...\n";

    // Arrange
    Robot robot(0, 0);
    Key key1(1, 0);
    Key key2(2, 0);
    Key key3(3, 0);

    // Assert pradinė būsena
    TEST_ASSERT(robot.getKeys() == 0, "Robotas neturi raktų pradžioje");

    // Act - Renka 3 raktus
    robot.move(1, 0);
    key1.collect();
    robot.collectKey();

    TEST_ASSERT(robot.getKeys() == 1, "Robotas turi turėti 1 raktą");
    TEST_ASSERT(key1.isCollected() == true, "Pirmas raktas turi būti surinktas");

    robot.move(1, 0);
    key2.collect();
    robot.collectKey();

    TEST_ASSERT(robot.getKeys() == 2, "Robotas turi turėti 2 raktus");

    robot.move(1, 0);
    key3.collect();
    robot.collectKey();

    // Assert galutinė būsena
    TEST_ASSERT(robot.getKeys() == 3, "Robotas turi turėti 3 raktus");
    TEST_ASSERT(key1.isCollected() && key2.isCollected() && key3.isCollected(),
                "Visi raktai turi būti surinkti");

    cout << "  ✓ PRAEJO: Raktų skaičiavimas veikia teisingai\n";
}

// TEST 3: Durų atrakynimas su raktu
void test_door_unlocking_with_key()
{
    cout << "TEST 3: Duru atrakynimas su raktu...\n";

    // Arrange
    Robot robot(5, 5);
    Door door(6, 5);
    Key key(4, 5);

    // Pradžioje durys užrakintos, robotas neturi raktų
    TEST_ASSERT(door.isLocked() == true, "Durys turi būti užrakintos pradžioje");
    TEST_ASSERT(robot.getKeys() == 0, "Robotas neturi raktų");

    // Act - Renka raktą
    robot.move(-1, 0);
    key.collect();
    robot.collectKey();

    TEST_ASSERT(robot.hasKeys() == true, "Robotas turi turėti raktų");
    TEST_ASSERT(robot.getKeys() == 1, "Robotas turi turėti 1 raktą");

    // Act - Bando atrakinti duris
    robot.move(2, 0);

    if (robot.getX() == door.getX() && robot.getY() == door.getY())
    {
        if (robot.hasKeys())
        {
            door.unlock();
            robot.useKey();
        }
    }

    // Assert
    TEST_ASSERT(door.isLocked() == false, "Durys turi būti atrakintos");
    TEST_ASSERT(door.getSymbol() == 'd', "Durų simbolis turi pasikeisti į 'd'");
    TEST_ASSERT(robot.getKeys() == 0, "Raktas turi būti panaudotas");

    cout << "  ✓ PRAEJO: Durų atrakynimas su raktu veikia\n";
}

// TEST 4: Bandymas atrakinti duris be rakto
void test_door_locked_without_key()
{
    cout << "TEST 4: Bandymas atrakinti duris be rakto...\n";

    // Arrange
    Robot robot(5, 5);
    Door door(6, 5);

    // Pradžioje durys užrakintos, robotas neturi raktų
    TEST_ASSERT(door.isLocked() == true, "Durys turi būti užrakintos");
    TEST_ASSERT(robot.getKeys() == 0, "Robotas neturi raktų");

    // Act - Bando atrakinti be rakto
    robot.move(1, 0);

    bool doorOpened = false;
    if (robot.getX() == door.getX() && robot.getY() == door.getY())
    {
        if (robot.hasKeys())
        {
            door.unlock();
            doorOpened = true;
        }
    }

    // Assert - Durys lieka užrakintos
    TEST_ASSERT(doorOpened == false, "Durys neturėjo atsirakinti");
    TEST_ASSERT(door.isLocked() == true, "Durys turi likti užrakintos");
    TEST_ASSERT(door.getSymbol() == 'D', "Durų simbolis neturi pasikeisti");
    TEST_ASSERT(robot.getKeys() == 0, "Raktų kiekis neturi pasikeisti");

    cout << "  ✓ PRAEJO: Durys neatsirakinan be rakto\n";
}

// TEST 5: Roboto judėjimo ir pozicijos validacija
void test_robot_movement_and_position()
{
    cout << "TEST 5: Roboto judejimo logika...\n";

    // Arrange
    Robot robot(10, 10);

    // Pradinė pozicija
    TEST_ASSERT(robot.getX() == 10 && robot.getY() == 10,
                "Roboto pradinė pozicija neteisinga");

    // Act - Juda aukštyn
    robot.move(0, -1);
    TEST_ASSERT(robot.getX() == 10 && robot.getY() == 9,
                "Judėjimas aukštyn neteisingas");

    // Act - Juda dešinėn
    robot.move(1, 0);
    TEST_ASSERT(robot.getX() == 11 && robot.getY() == 9,
                "Judėjimas dešinėn neteisingas");

    // Act - Juda žemyn
    robot.move(0, 1);
    TEST_ASSERT(robot.getX() == 11 && robot.getY() == 10,
                "Judėjimas žemyn neteisingas");

    // Act - Juda kairėn
    robot.move(-1, 0);
    TEST_ASSERT(robot.getX() == 10 && robot.getY() == 10,
                "Judėjimas kairėn neteisingas");

    // Act - Kompleksinis judėjimas
    robot.move(5, 3);
    TEST_ASSERT(robot.getX() == 15 && robot.getY() == 13,
                "Kompleksinis judėjimas neteisingas");

    cout << "  ✓ PRAEJO: Roboto judėjimas veikia teisingai\n";
}

// ============================================
// TESTŲ PALEIDIMAS
// ============================================

int main()
{
    cout << "============================================\n";
    cout << "    POŽEMIŲ ROBOTAS - UNIT TESTAI         \n";
    cout << "============================================\n\n";

    int testsPassed = 0;
    int totalTests = 5;

    // TEST 1
    try
    {
        test_robot_dies_in_trap();
        testsPassed++;
        cout << "\n";
    }
    catch (const exception &e)
    {
        cout << "  ✗ NEPRAEJO: " << e.what() << "\n\n";
    }

    // TEST 2
    try
    {
        test_key_collection_count();
        testsPassed++;
        cout << "\n";
    }
    catch (const exception &e)
    {
        cout << "  ✗ NEPRAEJO: " << e.what() << "\n\n";
    }

    // TEST 3
    try
    {
        test_door_unlocking_with_key();
        testsPassed++;
        cout << "\n";
    }
    catch (const exception &e)
    {
        cout << "  ✗ NEPRAEJO: " << e.what() << "\n\n";
    }

    // TEST 4
    try
    {
        test_door_locked_without_key();
        testsPassed++;
        cout << "\n";
    }
    catch (const exception &e)
    {
        cout << "  ✗ NEPRAEJO: " << e.what() << "\n\n";
    }

    // TEST 5
    try
    {
        test_robot_movement_and_position();
        testsPassed++;
        cout << "\n";
    }
    catch (const exception &e)
    {
        cout << "  ✗ NEPRAEJO: " << e.what() << "\n\n";
    }

    cout << "============================================\n";
    cout << "  REZULTATAI: " << testsPassed << "/" << totalTests << " testai praėjo\n";
    cout << "============================================\n";

    if (testsPassed == totalTests)
    {
        cout << "\n  🎉 VISI TESTAI PRAĖJO! Kodas veikia teisingai!\n\n";
    }
    else
    {
        cout << "\n  ⚠️  " << (totalTests - testsPassed) << " testai nepraėjo. Pataisyk klaidas!\n\n";
    }

    return (testsPassed == totalTests) ? 0 : 1;
}