#include Adafruit_GFX.h 
#include Adafruit_SSD1306.h

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define PLAYER_WIDTH 4
#define PLAYER_HEIGHT 8
#define BALL_WIDTH 4
#define BALL_HEIGHT 4
#define PLAYER_STEP 4
#define BALL_STEP 4

#define BUT_UP 8
#define BUT_DOWN 7

typedef struct {
    int x; 
    int y;
} Position;

typedef struct {
    int Player1; 
    int Player2;
} Score;

Score score = {0, 0};

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

class Player {
private
    Position position;
    int step = PLAYER_STEP;
    int width = PLAYER_WIDTH;
    int height = PLAYER_HEIGHT;

public
    Player(int startPosition_x, int startPosition_y) {
        position.x = startPosition_x;
        position.y = startPosition_y;
    }

    void draw() {
        display.fillRect(position.x, position.y, width, height, WHITE);
    }

    void move(bool up, bool down) {
        if (up && position.y  0) {
            position.y -= step;
        }
        if (down && position.y + height  SCREEN_HEIGHT) {
            position.y += step;
        }
    }

    void moveAI(int ballY) {
    int chance = random(0, 100);
    if (chance  5) {
        if (position.y + height  2  ballY && position.y  0) {
            position.y -= step;
        } else if (position.y + height  2  ballY && position.y + height  SCREEN_HEIGHT) {
            position.y += step;
        }
    } else {
        if (position.y + height  2  ballY && position.y + height  SCREEN_HEIGHT) {
            position.y += step;
        } else if (position.y + height  2  ballY && position.y  0) {
            position.y -= step;
        }
    }
    }

    Position getPos() {
        return position;
    }
};

class Ball {
private
    Position position;
    int stepX = BALL_STEP;
    int stepY = BALL_STEP;
    int width = BALL_WIDTH;
    int height = BALL_HEIGHT;

public
    Ball(int startPosition_x, int startPosition_y) {
        position.x = startPosition_x;
        position.y = startPosition_y;
    }

    void draw() {
        display.fillRect(position.x, position.y, width, height, WHITE);
    }

    void move() {
        position.x += stepX;
        position.y += stepY;

        
        if (position.y = 0  position.y + height = SCREEN_HEIGHT) {
            stepY = -stepY;
        }
    }

    void checkCol(Position p1, Position p2) {
        
        if (position.x = p1.x + PLAYER_WIDTH &&
            position.y + height = p1.y &&
            position.y = p1.y + PLAYER_HEIGHT) {
            stepX = BALL_STEP;
        }

        
        if (position.x + width = p2.x &&
            position.y + height = p2.y &&
            position.y = p2.y + PLAYER_HEIGHT) {
            stepX = -BALL_STEP;
        }
    }

    void reset(bool playerScored) {
        position.x = SCREEN_WIDTH  2;
        position.y = SCREEN_HEIGHT  2;
        stepX = playerScored  BALL_STEP  -BALL_STEP;
        stepY = BALL_STEP;
    }

    bool isOutLeft() {
        return position.x  0;
    }

    bool isOutRight() {
        return position.x  SCREEN_WIDTH;
    }

    int getY() {
        return position.y;
    }
};

void drawScore() {
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(SCREEN_WIDTH  2 - 20, 0);
    display.print(score.Player1);
    display.setCursor(SCREEN_WIDTH  2 + 12, 0);
    display.print(score.Player2);
}

void drawGame() {
    for (int i = 0; i  SCREEN_HEIGHT; i += 4) {
        display.drawFastVLine(SCREEN_WIDTH  2, i, 2, WHITE);
    }
    drawScore();
}

void scoreCheck(Ball &ball) {
    if (ball.isOutLeft()) {
        score.Player2++;
        ball.reset(false);
    } else if (ball.isOutRight()) {
        score.Player1++;
        ball.reset(true);
    }
}


Player player1(0, SCREEN_HEIGHT  2 - PLAYER_HEIGHT  2);
Player player2(SCREEN_WIDTH - PLAYER_WIDTH, SCREEN_HEIGHT  2 - PLAYER_HEIGHT  2);
Ball ball(SCREEN_WIDTH  2, SCREEN_HEIGHT  2);

void setup() {
    pinMode(BUT_UP, INPUT_PULLUP);    
    pinMode(BUT_DOWN, INPUT_PULLUP);  

    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    display.clearDisplay();
    display.display();
}

void loop() {
    display.clearDisplay();

    bool upPressed = digitalRead(BUT_UP) == LOW;
    bool downPressed = digitalRead(BUT_DOWN) == LOW;

    drawGame();

    ball.checkCol(player1.getPos(), player2.getPos());
    scoreCheck(ball);

    player1.move(upPressed, downPressed);
    player2.moveAI(ball.getY());

    ball.move();
    ball.draw();
    player1.draw();
    player2.draw();

    display.display();
    delay(50);  
}