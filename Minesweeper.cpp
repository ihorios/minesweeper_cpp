#include <iostream>
#include <iomanip>
#include <stdlib.h>
#include <time.h>  

using namespace std;

class App {
private:
    static const int MAX = 100;
    const int ADD_SIZE = 2;
    int sizeX = 8;
    int sizeY = 8;
    const char MINE_EXIST = '@';
    const char MINE_EMPTY = ' ';
    const char MINE_BORDER = '*';
    char userMap[MAX][MAX];
    char minesMap[MAX][MAX];
    int getX() {
        return sizeX + ADD_SIZE;
    }
    int getY() {
        return sizeY + ADD_SIZE;
    }
    int getRandX() {
        return rand() % sizeX + 1;
    }
    int getRandY() {
        return rand() % sizeY + 1;
    }
public:
    bool finish = false;
    int checkMines = 0;
    int minesCount = 10;
    void initMinesMap() {
        for (int y = 0; y < getY(); y++) {
            for (int x = 0; x < getX(); x++) {
                if (x == 0 or y == 0 or x==getX()-1 or y == getY()-1) {
                    minesMap[y][x] = MINE_BORDER;
                }
                else {
                    minesMap[y][x] = MINE_EMPTY;
                }
            }
        }
    }
    void initUserMap() {
        for (int y = 0; y < getY(); y++) {
            for (int x = 0; x < getX(); x++) {
                if (y == 0 and x == 0) {
                    userMap[y][x] = ' ';
                }
                else if (y == getY() - 1 or x == getX() - 1) {
                    userMap[y][x] = ' ';
                }
                else if (y == 0) {
                    userMap[y][x] = 'A' + (x - 1);
                }
                else if (x == 0) {
                    userMap[y][x] = '1' + (y - 1);
                }
                else {
                    userMap[y][x] = '.';
                }
            }
        }
    }
    void printUserMap() {
        for (int y = 0; y < getY(); y++) {
            for (int x = 0; x < getX(); x++) {
                cout << setw(2) << userMap[y][x];
            }
            cout << endl;
        }
    }
    void printMinesMap() {
        for (int y = 0; y < getY(); y++) {
            for (int x = 0; x < getX(); x++) {
                cout << setw(2) << minesMap[y][x];
            }
            cout << endl;
        }
    }
    void mineCount(int y,int x) {
        int counter = 0;
        for (int i = y - 1; i <= y + 1; i++) {
            for (int ii = x - 1; ii <= x + 1; ii++) {
                if ( minesMap[i][ii] == MINE_EXIST) {
                    counter++;
                }
            }
        }
        minesMap[y][x] = '0' + counter;
    }
    void genMines(int startY,int startX) {
        srand(time(NULL));
        int mines = 0;
        while (mines < minesCount) {
            int randX = getRandX();
            int randY = getRandY();
            if (startX == randX and startY == randY) {
                continue;
            }
            if (minesMap[randY][randX] == MINE_EMPTY) {
                minesMap[randY][randX] = MINE_EXIST;
                mines++;
            }
        }
        for (int y = 0; y < getY(); y++) {
            for (int x = 0; x < getX(); x++) {
                if (minesMap[y][x] == MINE_EMPTY) {
                    mineCount(y, x);
                }
            }
        }
    }
    void stepPress(int y,int x) {
        if (minesMap[y][x] != MINE_EXIST) {
            if (minesMap[y][x] == '0') {
                empty(y,x);
            }
            if (userMap[y][x] == 'P') {
                return;
            }
            userMap[y][x] = minesMap[y][x];
        }
        else {
            finish = true;
        }
    }
    void stepCheck(int y, int x) {
        if (userMap[y][x] == '.') {
            userMap[y][x] = 'P';
            if (minesMap[y][x] == MINE_EXIST) {
                checkMines++;
            }
        }
        else if (userMap[y][x] == 'P') {
            userMap[y][x] = '.';
            if (minesMap[y][x] == MINE_EXIST) {
                checkMines--;
            }
        }
    }

    void showMap() {
        for (int y = 0; y < getY(); y++) {
            for (int x = 0; x < getX(); x++) {
                if (minesMap[y][x] == MINE_EXIST) {
                    userMap[y][x] = MINE_EXIST;
                }
            }
        }
    }
    void empty(int y, int x) {
        for (int i = y - 1; i <= y + 1; i++) {
            for (int ii = x - 1; ii <= x + 1; ii++) {
                if (minesMap[i][ii] == '0' and userMap[i][ii]!= '0') {
                    userMap[i][ii] = '0';
                    empty(i,ii);
                }
                else if(minesMap[i][ii] != MINE_BORDER) {
                    userMap[i][ii] = minesMap[i][ii];
                }
            }
        }
    }
};

int main()
{
    int y=0, x=0,choice=0;
    char rawX;
    App app = App();
    app.initUserMap();
    app.printUserMap();
    cout << "Enter coordinates(example:A 1)" << endl;
    cin >> rawX >> y;
    x = rawX - 64;
    cout << endl;
    app.initMinesMap();
    app.genMines(y,x);
    app.stepPress(y, x);
    app.printUserMap();
    app.printMinesMap();

    while (true) {
        cout << "Enter coordinates and choose type of action(0-press,1-check)" << endl;
        cin >> rawX >> y;
        x = rawX - 64;
        cin >> choice;
        if (choice == 0) {
            app.stepPress(y, x);
        }
        else {
            app.stepCheck(y, x);
        }
        cout << endl;         
        if (app.finish == true) {
            app.showMap();
            app.printUserMap();
            cout << "YOU LOST!!!";
            break;
        }
        if (app.checkMines == app.minesCount) {
            app.showMap();
            app.printUserMap();
            cout << "YOU WON!!!";
            break;
        }
        cout << endl;
        app.printUserMap();
        cout << endl;
        app.printMinesMap();
        
    }

    return 0;
}
