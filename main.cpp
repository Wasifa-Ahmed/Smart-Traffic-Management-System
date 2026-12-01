#include <stdlib.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>

const int WIDTH = 800;
const int HEIGHT = 600;

// Traffic signal phases
// 0 = North-South Green
// 1 = North-South Yellow
// 2 = East-West Green
// 3 = East-West Yellow

int phase = 0;

bool autoMode = true;
bool paused = false;

int phaseTime = 0;

float speed = 2.0;

// Two cars in each direction
float upY[2] = {-50, -140};
float downY[2] = {650, 740};

float rightX[2] = {-50, -140};
float leftX[2] = {850, 940};

// Draw rectangle
void drawRect(float x1, float y1,
              float x2, float y2)
{
    glBegin(GL_QUADS);

    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);

    glEnd();
}

// Draw text
void drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);

    for (int i = 0; text[i] != '\0'; i++)
    {
        glutBitmapCharacter(
            GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

// Draw road and intersection
void drawRoad()
{
    // Background
    glColor3f(0.25, 0.65, 0.25);
    drawRect(0, 0, 800, 600);

    // Vertical road
    glColor3f(0.25, 0.25, 0.25);
    drawRect(300, 0, 500, 600);

    // Horizontal road
    drawRect(0, 200, 800, 400);

    // Road lane markings
    glColor3f(1, 1, 1);

    // Vertical dashed line
    for (int y = 0; y < 600; y += 60)
    {
        drawRect(398, y, 402, y + 30);
    }

    // Horizontal dashed line
    for (int x = 0; x < 800; x += 60)
    {
        drawRect(x, 298, x + 30, 302);
    }

    // Stop lines
    glColor3f(1, 1, 1);

    drawRect(320, 190, 380, 195);
    drawRect(420, 405, 480, 410);

    drawRect(290, 220, 295, 280);
    drawRect(505, 320, 510, 380);
}

// Draw vertical car
void drawVerticalCar(float x, float y,
                     float r, float g, float b)
{
    glColor3f(r, g, b);

    drawRect(x - 13, y - 23,
             x + 13, y + 23);

    // Front window
    glColor3f(0.7, 0.9, 1.0);

    drawRect(x - 9, y + 7,
             x + 9, y + 17);
}

// Draw horizontal car
void drawHorizontalCar(float x, float y,
                       float r, float g, float b)
{
    glColor3f(r, g, b);

    drawRect(x - 23, y - 13,
             x + 23, y + 13);

    // Front window
    glColor3f(0.7, 0.9, 1.0);

    drawRect(x + 7, y - 9,
             x + 17, y + 9);
}

// Draw all cars
void drawCars()
{
    // Cars moving upward
    for (int i = 0; i < 2; i++)
    {
        drawVerticalCar(
            350, upY[i], 0.1, 0.3, 1.0);
    }

    // Cars moving downward
    for (int i = 0; i < 2; i++)
    {
        drawVerticalCar(
            450, downY[i], 1.0, 0.2, 0.2);
    }

    // Cars moving right
    for (int i = 0; i < 2; i++)
    {
        drawHorizontalCar(
            rightX[i], 250, 1.0, 0.8, 0.0);
    }

    // Cars moving left
    for (int i = 0; i < 2; i++)
    {
        drawHorizontalCar(
            leftX[i], 350, 0.8, 0.2, 0.8);
    }
}

// Draw one traffic light
void drawTrafficLight(float x, float y,
                      bool active)
{
    // Light box
    glColor3f(0.1, 0.1, 0.1);
    drawRect(x, y, x + 30, y + 85);

    // Red light
    if (active && phase == 0)
        glColor3f(0.3, 0.3, 0.3);
    else
        glColor3f(1, 0, 0);

    drawRect(x + 7, y + 60,
             x + 23, y + 76);

    // Yellow light
    if (active && (phase == 1 || phase == 3))
        glColor3f(1, 1, 0);
    else
        glColor3f(0.3, 0.3, 0.3);

    drawRect(x + 7, y + 34,
             x + 23, y + 50);

    // Green light
    if (active && phase == 2)
        glColor3f(0.3, 0.3, 0.3);
    else
        glColor3f(0, 1, 0);

    drawRect(x + 7, y + 8,
             x + 23, y + 24);
}

// Draw signal information
void drawSignals()
{
    // North-South traffic light
    drawTrafficLight(250, 430, true);

    // East-West traffic light
    drawTrafficLight(520, 430, false);

    glColor3f(1, 1, 1);

    if (phase == 0)
        drawText(20, 560, "North-South: GREEN");

    else if (phase == 1)
        drawText(20, 560, "North-South: YELLOW");

    else if (phase == 2)
        drawText(20, 560, "East-West: GREEN");

    else
        drawText(20, 560, "East-West: YELLOW");

    if (autoMode)
        drawText(20, 530, "Mode: AUTOMATIC");
    else
        drawText(20, 530, "Mode: MANUAL");

    if (paused)
        drawText(20, 500, "SIMULATION PAUSED");
}

// Draw keyboard instructions
void drawInstructions()
{
    glColor3f(1, 1, 1);

    drawText(550, 560, "KEYBOARD CONTROL");
    drawText(550, 530, "A - Automatic");
    drawText(550, 505, "M - Manual");
    drawText(550, 480, "N - Next Signal");
    drawText(550, 455, "SPACE - Pause");
    drawText(550, 430, "+ / - Speed");
    drawText(550, 405, "R - Reset");
    drawText(550, 380, "ESC - Exit");
}

// Display function
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawRoad();
    drawCars();
    drawSignals();
    drawInstructions();

    glutSwapBuffers();
}

// Move cars
void moveCars()
{
    bool nsGreen = (phase == 0);
    bool ewGreen = (phase == 2);

    // Northbound cars
    for (int i = 0; i < 2; i++)
    {
        float next = upY[i];

        if (nsGreen || upY[i] > 185)
            next += speed;
        else if (next < 185)
            next += speed;

        if (!nsGreen && next > 185)
            next = 185;

        if (i > 0 && next > upY[i - 1] - 65)
            next = upY[i - 1] - 65;

        upY[i] = next;

        if (upY[i] > 660)
            upY[i] = -80;
    }

    // Southbound cars
    for (int i = 0; i < 2; i++)
    {
        float next = downY[i];

        if (nsGreen || downY[i] < 415)
            next -= speed;
        else if (next > 415)
            next -= speed;

        if (!nsGreen && next < 415)
            next = 415;

        if (i > 0 && next < downY[i - 1] + 65)
            next = downY[i - 1] + 65;

        downY[i] = next;

        if (downY[i] < -60)
            downY[i] = 660;
    }

    // Eastbound cars
    for (int i = 0; i < 2; i++)
    {
        float next = rightX[i];

        if (ewGreen || rightX[i] > 285)
            next += speed;
        else if (next < 285)
            next += speed;

        if (!ewGreen && next > 285)
            next = 285;

        if (i > 0 && next > rightX[i - 1] - 65)
            next = rightX[i - 1] - 65;

        rightX[i] = next;

        if (rightX[i] > 860)
            rightX[i] = -80;
    }

    // Westbound cars
    for (int i = 0; i < 2; i++)
    {
        float next = leftX[i];

        if (ewGreen || leftX[i] < 515)
            next -= speed;
        else if (next > 515)
            next -= speed;

        if (!ewGreen && next < 515)
            next = 515;

        if (i > 0 && next < leftX[i - 1] + 65)
            next = leftX[i - 1] + 65;

        leftX[i] = next;

        if (leftX[i] < -60)
            leftX[i] = 860;
    }
}

// Change signal phase
void nextPhase()
{
    phase++;

    if (phase > 3)
        phase = 0;

    phaseTime = 0;
}

// Timer function
void timer(int value)
{
    if (!paused)
    {
        moveCars();

        if (autoMode)
        {
            phaseTime += 30;

            // Green = 6 seconds
            // Yellow = 2 seconds
            int duration;

            if (phase == 0 || phase == 2)
                duration = 6000;
            else
                duration = 2000;

            if (phaseTime >= duration)
                nextPhase();
        }
    }

    glutPostRedisplay();

    glutTimerFunc(30, timer, 0);
}

// Reset simulation
void resetSimulation()
{
    phase = 0;

    autoMode = true;
    paused = false;

    phaseTime = 0;
    speed = 2.0;

    upY[0] = -50;
    upY[1] = -140;

    downY[0] = 650;
    downY[1] = 740;

    rightX[0] = -50;
    rightX[1] = -140;

    leftX[0] = 850;
    leftX[1] = 940;
}

// Keyboard function
void keyboard(unsigned char key, int x, int y)
{
    // Exit
    if (key == 27)
    {
        exit(0);
    }

    // Automatic mode
    if (key == 'a' || key == 'A')
    {
        autoMode = true;
        phaseTime = 0;
    }

    // Manual mode
    else if (key == 'm' || key == 'M')
    {
        autoMode = false;
        phaseTime = 0;
    }

    // Next signal phase
    else if (key == 'n' || key == 'N')
    {
        autoMode = false;
        nextPhase();
    }

    // Pause and resume
    else if (key == ' ')
    {
        paused = !paused;
    }

    // Increase speed
    else if (key == '+' || key == '=')
    {
        speed += 0.5;

        if (speed > 6)
            speed = 6;
    }

    // Decrease speed
    else if (key == '-')
    {
        speed -= 0.5;

        if (speed < 0.5)
            speed = 0.5;
    }

    // Reset
    else if (key == 'r' || key == 'R')
    {
        resetSimulation();
    }

    glutPostRedisplay();
}

// Main function
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(WIDTH, HEIGHT);

    glutInitWindowPosition(100, 50);

    glutCreateWindow(
        "Smart Traffic Management System");

    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, WIDTH, 0, HEIGHT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glutDisplayFunc(display);

    // Keyboard control
    glutKeyboardFunc(keyboard);

    // Automatic movement and signal timer
    glutTimerFunc(30, timer, 0);

    glutMainLoop();

    return 0;
}
