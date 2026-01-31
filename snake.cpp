// g++ snake.cpp -o snake -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 && ./snake

#include <raylib.h>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <raymath.h>
#include <iostream>

Color green = {173, 204, 96, 255};
Color darkgreen = {43, 51, 24, 255};

const int cellSize = 30;
const int cellCount = 25;
double lastUpdateTime = 0;
int offSet = 75;

bool ElemntInDeque(Vector2 element, std::deque<Vector2> deque)
{
    for (unsigned int i = 0; i < deque.size(); i++)
    {
        if (Vector2Equals(deque[i], element))
        {
            return true;
        }
    }
    return false;
}

bool eventTriggered(double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

class Food
{
public:
    Vector2 position;
    Texture2D texture;

    Food(std::deque<Vector2> snakeBody)
    {
        position = {(float)(rand() % cellCount), (float)(rand() % cellCount)};
        Image image = LoadImage("fruit.png");
        texture = LoadTextureFromImage(image);
        UnloadImage(image);
    }
    ~Food()
    {
        UnloadTexture(texture);
    }
    void draw()
    {
        DrawTexture(texture, offSet + position.x * cellSize, offSet + position.y * cellSize, WHITE);
    }

    Vector2 GenerateRandomCell()
    {
        float x = GetRandomValue(0, cellCount - 1);
        float y = GetRandomValue(0, cellCount - 1);
        return Vector2{x, y};
    }

    Vector2 GenerateRandomPos(std::deque<Vector2> snakeBody)
    {

        Vector2 position = GenerateRandomCell();
        while (ElemntInDeque(position, snakeBody))
        {
            position = GenerateRandomCell();
        }
        return position;
    }
};

class Snake
{
public:
    std::deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
    Vector2 direction = {1, 0};
    bool addSegment = false;
    bool canChangeDirection = true;

    void draw()
    {
        for (int i = 0; i < body.size(); i++)
        {
            float x = body[i].x;
            float y = body[i].y;
            Rectangle segment = Rectangle{offSet + x * cellSize, offSet + y * cellSize, float(cellSize), float(cellSize)};
            DrawRectangleRounded(segment, 0.5, 6, darkgreen);
        }
    }
    void update()
    {
        body.push_front(Vector2Add(body[0], direction));
        bool canChangeDirection = true;
        if (addSegment == true)
        {
            addSegment = false;
        }
        else
        {
            body.pop_back();
        }
    }
    void Reset()
    {
        body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
        direction = {1, 0};
    }
};

class Game
{
public:
    Snake snake = Snake();
    Food food = Food(snake.body);
    bool running = true;
    int score = 0;

    void Draw()
    {
        food.draw();
        snake.draw();
    }
    void Update()
    {
        if (running)
        {
            snake.update();
            ChechCollinsionWithFood();
            CheckCollisionWithEdges();
            ceckCollisionWithTail();
        }
    }
    void ChechCollinsionWithFood()
    {
        if (Vector2Equals(snake.body[0], food.position))
        {
            food.position = food.GenerateRandomPos(snake.body);
            snake.addSegment = true;
            score++;
        }
    }

    void CheckCollisionWithEdges()
    {
        if (snake.body[0].x >= cellCount || snake.body[0].x < 0)
        {
            GameOver();
        }
        if (snake.body[0].y >= cellCount || snake.body[0].y < 0)
        {
            GameOver();
        }
    }

    void GameOver()
    {
        snake.Reset();
        food.position = food.GenerateRandomPos(snake.body);
        running = false;
        score = 0;
    }

    void ceckCollisionWithTail()
    {
        std::deque<Vector2> headlessBody = snake.body;
        headlessBody.pop_front();
        if (ElemntInDeque(snake.body[0], headlessBody))
        {
            GameOver();
        }
    }
};

int main()
{
    srand(time(NULL));
    InitWindow(2 * offSet + cellCount * cellSize, 2 * offSet + cellCount * cellSize, "Mein Snake Spiel");
    SetTargetFPS(60);
    Game game;

    while (WindowShouldClose() == false)
    {
        BeginDrawing();

        if (eventTriggered(0.2))
        {
            game.Update();
        }

        if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1)
        {
            game.snake.direction = {0, -1};
            game.snake.canChangeDirection = false;
            game.running = true;
        }
        if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1)
        {
            game.snake.direction = {0, 1};
            game.snake.canChangeDirection = false;
            game.running = true;
        }
        if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1)
        {
            game.snake.direction = {-1, 0};
            game.snake.canChangeDirection = false;
            game.running = true;
        }
        if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1)
        {
            game.snake.direction = {1, 0};
            game.snake.canChangeDirection = false;
            game.running = true;
        }

        ClearBackground(green);
        DrawRectangleLinesEx(Rectangle{(float)offSet - 5, (float)offSet - 5, cellSize * cellCount + 10, cellSize * cellCount + 10}, 5, darkgreen);
        DrawText("Mein Snake Spiel", offSet - 5, 20, 40, darkgreen);
        DrawText(TextFormat("Score: %i", game.score), offSet - 5, offSet + cellSize * cellCount + 10, 40, darkgreen);
        game.Draw();
        EndDrawing();
    }

    CloseWindow();

    return 0;
}