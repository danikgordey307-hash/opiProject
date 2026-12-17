#include "world.h"
#include "screen.h"
#include <cstdlib>

static int grassBack[W];
static int grassFront[W];

static int clampValue(int value, int low, int high)
{
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static void makeGrass()
{
    int h1 = 10;
    int h2 = 7;
    for (int x = 0; x < W; x++)
    {
        h1 = clampValue(h1 + (std::rand() % 3) - 1, 8, 13);
        grassBack[x] = h1;

        h2 = clampValue(h2 + (std::rand() % 3) - 1, 5, 9);
        grassFront[x] = h2;
    }
}

void initWorld()
{
    makeGrass();
}

void drawBackground()
{
    clearScreen(SKY);

    for (int x = 7; x <= 13; x++) setPixel(x, 4, CLOUD);
    for (int x = 8; x <= 12; x++) setPixel(x, 3, CLOUD);
    for (int x = 32; x <= 39; x++) setPixel(x, 6, CLOUD);
    for (int x = 34; x <= 37; x++) setPixel(x, 5, CLOUD);

    for (int x = 0; x < W; x++)
    {
        for (int y = H - grassBack[x]; y < H; y++)
        {
            setPixel(x, y, GRASS_BACK);
        }
    }
}
static void drawCloudRow(int x0, int x1, int y)
{
    for (int x = x0; x <= x1; x++)
    {
        if (x >= 0 && x < W)
        {
            setPixel(x, y, CLOUD);
        }
    }
}
void drawBackground()
{
    clearScreen(SKY);

    static int frame = 0;
    static int leftCloudX = 7;
    static int rightCloudX = 32;

    frame++;

    // Левое облака двигается чуть быстрее
    if (frame % 7 == 0)
    {
        leftCloudX++;

        // Ширина левого облака 7 пикселей
        if (leftCloudX >= W)
        {
            leftCloudX = -7;
        }
    }

    // Правое облака двигается медленнее
    if (frame % 11 == 0)
    {
        rightCloudX++;

        // Ширина правого облака 8 пикселей
        if (rightCloudX >= W)
        {
            rightCloudX = -8;
        }
    }

    // Левое облако
    drawCloudRow(leftCloudX, leftCloudX + 6, 4);
    drawCloudRow(leftCloudX + 1, leftCloudX + 5, 3);

    // Правое облако
    drawCloudRow(rightCloudX, rightCloudX + 7, 6);
    drawCloudRow(rightCloudX + 2, rightCloudX + 5, 5);

    for (int x = 0; x < W; x++)
    {
        for (int y = H - grassBack[x]; y < H; y++)
        {
            setPixel(x, y, GRASS_BACK);
        }
    }
}
