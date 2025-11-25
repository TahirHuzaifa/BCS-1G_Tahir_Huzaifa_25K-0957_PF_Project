#include <conio.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>


#define HEIGHT 20
#define WIDTH 40

#define Red 12
#define Green 10
#define Yellow 14
#define Blue 3
#define White 15

int snakeTailX[1000], snakeTailY[1000];
int snakeTailLen;
int gameover, key, score, Highscore;
int x, y, fruitx, fruity;
int delay = 150;  // initial speed
int dir = 0;      // current direction
int victory = 0;

HANDLE hConsole; // Windows console control

// Function to hide the blinking cursor
void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 100;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// Function to move the cursor to (x,y)
void setCursorPosition(int x, int y) {
    COORD coord = {x, y};
    SetConsoleCursorPosition(hConsole, coord);
}

// Function to set text color
void setColor(int color) {
    SetConsoleTextAttribute(hConsole, color);
}

int isObstacle(int x, int y) {
      if(score>50 && score<100){
        if(y==HEIGHT/2 &&  x>10 && x< WIDTH-10){
            return 1;
        }
      }   //To form a horizontal wall in the middle

      if(score>=100){
        if ((x == 10 || x == WIDTH - 10) && y > 4 && y < HEIGHT - 4) {
            return 1;
      }  // to form a vertical walls on sides
      }

    return 0; 
}

void LoadHighscore(){
   FILE *file = fopen("highscore.txt", "r");
    if (file == NULL) {
        Highscore = 0;
        return;
    }
    else{
    fscanf(file, "%d", &Highscore);
    fclose(file);
  }
}
void saveHighscore(){
     if(score>Highscore){
         Highscore = score;
         
          FILE *file = fopen("highscore.txt", "w");
          fprintf(file, "%d", Highscore);
          fclose(file);
        }
     }
void menuscreen(){
    system("cls");
    
    setColor(Green);
    printf("  ____  _   _    _    _  _______ \n");
    printf(" / ___|| \\ | |  / \\  | |/ / ____|\n");
    printf(" \\___ \\|  \\| | / _ \\ | ' /|  _|  \n");
    printf("  ___) | |\\  |/ ___ \\| . \\| |___ \n");
    printf(" |____/|_| \\_/_/   \\_\\_|\\_\\_____|\n");
    printf("                                 \n");
    setColor(Blue);
    printf("   ____    _    __  __ _____     \n");
    printf("  / ___|  / \\  |  \\/  | ____|    \n");
    printf(" | |  _  / _ \\ | |\\/| |  _|      \n");
    printf(" | |_| |/ ___ \\| |  | | |___     \n");
    printf("  \\____/_/   \\_\\_|  |_|_____|    \n");
    printf("\n");

    setColor(Yellow);
    printf("Current Highscore: %d\n", Highscore);

    setColor(White);
    ("\n");
    printf("Use W, A, S, D OR ARROW KEYS to move the snake.\n");
    printf("Press X anytime to quit the game.\n");
    printf("Eat the '*' to grow your snake and earn points!\n");    

    setColor(Red);
    printf("\nPress any key to continue...\n");
    getch();
}

void generatefruit(){
     int collision;
    
     do{
         collision = 0;
         
         //generate fruit
         fruitx = 1 + rand() % (WIDTH-1);
         fruity = 1 + rand() % (HEIGHT-1);
         if(fruitx==0) fruitx=1;
         if(fruity==0) fruity=1;
        
         //check for fruit with head
         if(fruitx == x && fruity ==y){
            collision = 1;
         }
        
         // check for fruit with obstacles
         if(isObstacle(fruitx, fruity)){
            collision = 1;
         }
         
         // check for fruit with tail
         for( int i =0; i< snakeTailLen; i++){
            if(snakeTailX[i] == fruitx && snakeTailY[i] == fruity){
                collision = 1;
                break;
            }
         }

     }while(collision==1);  // till collision is not resolved
}

void setup() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    gameover = 0;
    dir = 0;
    x = WIDTH / 2;
    y = HEIGHT / 2;
    generatefruit();
    score = 0;
    snakeTailLen = 0;

    delay = 150;
}

void draw() {
    // Instead of clearing screen, move cursor to top-left
    setCursorPosition(0, 0);

    // Top wall (pass through)
    setColor(Blue);
    for (int i = 0; i < WIDTH + 2; i++)
        printf("-");
    printf("\n");
  
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j <= WIDTH; j++) {
            if (j == 0 || j == WIDTH) {
                setColor(Blue);
            printf("#");
            }    
else if (i == y && j == x) {    
    setColor(Green);
    switch(dir) {
        
        case 1: printf("<"); break; // Left
        case 2: printf(">"); break; // Right
        case 3: printf("^"); break; // Up
        case 4: printf("v"); break;// Down
        default: printf("O"); break; // Idle
    }
}
            else if (i == fruity && j == fruitx){
                   setColor(Red);
                printf("*");
            }

            else if (isObstacle(j, i)) {
                setColor(Yellow);
                printf("#");
            }


            else {
                int prTail = 0;
                for (int k = 0; k < snakeTailLen; k++) {
                    if (snakeTailX[k] == j && snakeTailY[k] == i) {
                        setColor(Green);
                        printf("o");
                        prTail = 1;
                        break;
                    }
                }
                if (!prTail)
                    printf(" ");
            }
        }
        printf("\n");
    }

    // Bottom wall (pass through)
    for (int i = 0; i < WIDTH + 2; i++)
        printf("-");
    printf("\n");

    setColor(White);
    printf("Score = %d\n", score);

setColor(Yellow);
    if(score < 50) printf("[Level 1]");
    else if(score < 100) printf("[Level 2]");
    else printf("[Level 3]");
    printf("\n");
setColor(White);
    printf("Press W, A, S, D OR ARROW KEYS to move. Press X to quit.\n");
}

void input() {
      
    if((GetAsyncKeyState(VK_UP) & 0x8000) || GetAsyncKeyState('W') & 0x8000){
        if(dir!=4){
            key = 3;
        }
    }

    else if((GetAsyncKeyState(VK_DOWN) & 0x8000) || GetAsyncKeyState('S') & 0x8000){
        if(dir!=3){
            key = 4;
        }
    }

    
    else if((GetAsyncKeyState(VK_LEFT) & 0x8000) || GetAsyncKeyState('A') & 0x8000){
        if(dir!= 2){
            key = 1;
        }
    }
    else if((GetAsyncKeyState(VK_RIGHT) & 0x8000) || GetAsyncKeyState('D') & 0x8000){
        if(dir!= 1){
            key = 2;
        }
    } 

    else if ((GetAsyncKeyState('X') & 0x8000)){
        gameover = 1;
    }
}
    

void logic() {
    int prevX = snakeTailX[0];
    int prevY = snakeTailY[0];
    int prev2X, prev2Y;

    snakeTailX[0] = x;
    snakeTailY[0] = y;

    for (int i = 1; i < snakeTailLen; i++) {
        prev2X = snakeTailX[i];
        prev2Y = snakeTailY[i];
        snakeTailX[i] = prevX;
        snakeTailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    dir = key;
    switch (dir) {
    case 1: x--; break;
    case 2: x++; break;
    case 3: y--; break;
    case 4: y++; break;
    }

    // Vertical pass-through (---)
    if (y < 0) y = HEIGHT - 1;
    else if (y >= HEIGHT) y = 0;

    // Horizontal walls (##) cause game over
    if (x <= 0 || x >= WIDTH){
        gameover = 1;
        Beep(800, 200);
        Beep(600, 200);
        Beep(400, 200);
    }

if (isObstacle(x, y)) {
        gameover = 1;
        Beep(800, 200); Beep(600, 200); Beep(400, 200);
    }


    // Tail collision
    for (int i = 0; i < snakeTailLen; i++)
        if (snakeTailX[i] == x && snakeTailY[i] == y){
            gameover = 1;
            Beep(800, 200);
            Beep(600, 200);
            Beep(400, 200);
        }    

    // Eat fruit
    if (x == fruitx && y == fruity) {
        Beep(2093, 10);
        
        score += 10;
        snakeTailLen++;

        if(snakeTailLen>=350){
            Beep(1500,500); 
            Beep(1200,500); 
            Beep(900,500);  
            Beep(600,500);

            victory = 1;
            gameover = 1;
            setColor(Green);
            printf("\n=== CONGRATULATIONS! YOU WIN! ===\n");
            setColor(White);

            printf("Final Score: %d\n", score);

            return;
        }
        generatefruit();

        if (delay > 50)
            delay -= 3;
    } 
}

int main() {

    srand((unsigned)time(NULL));

    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    hideCursor();
    
    int AppRunning=1;

    Beep(659, 80);   
        Sleep(40);      
        Beep(659, 80); 
        Sleep(80);      
        Beep(659, 80);   
        Sleep(80);       
        Beep(523, 80);   
        Beep(659, 80);   
        Sleep(80);      
        Beep(784, 300);  
        Sleep(100);
        Beep(392, 300); 

    while(AppRunning){
    LoadHighscore(); 
    menuscreen();
    setup();
    system("cls");
    Beep(523, 200);
    Beep(659, 200);
    Beep(784, 200);
    Beep(1046, 400);
    DWORD lastTime = GetTickCount();
    DWORD currentTime;

    while (!gameover) {

        input();
        currentTime = GetTickCount();
        int currentDelay = delay;

        if(dir==1||dir==2){
            currentDelay= delay/2;
        }

        if(currentTime - lastTime > currentDelay){
            logic();
            draw();
            lastTime = currentTime;
        }

        Sleep(10);
    }
    
    system("cls");
    setColor(Red);
    printf("\n=== GAME OVER ===\n");
    setColor(White);
    printf("Final Score: %d\n", score);
    setColor(Yellow);
    printf("Press R to Restart || Press X to Quit \n");
    setColor(White);

    while (1){

//RESTARTS

    if((GetAsyncKeyState('R') & 0x8000) || (GetAsyncKeyState('r') & 0x8000)){
        saveHighscore();    
        break;
    }
//EXITS 
    else if((GetAsyncKeyState('X') & 0x8000)|| (GetAsyncKeyState(VK_ESCAPE) & 0x8000) || (GetAsyncKeyState('x') & 0x8000)){

        Beep(1000,100);
        Beep(500,200);
       
       //removes Keyboard input
        HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
        FlushConsoleInputBuffer(hInput);
        
        saveHighscore();
        AppRunning = 0;
        return 0;
    }
    Sleep(50);
  }
}
}