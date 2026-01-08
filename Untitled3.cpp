#include <GL/glut.h>
#include <math.h>

float objects = 10.0;
float PI = 3.1416;
float radius = 40.0;
float rotationAngle = 0.0;
float aspect;

// Fungsi untuk menangani perubahan ukuran window
void reshape(int w, int h)
{
    if (h == 0)
        h = 1;
    aspect = (float)w / (float)h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 1.0, 200.0);
    gluLookAt(20.0, 7.0, 70.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Fungsi untuk menangani input keyboard
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27: // ESC
        exit(0);
        break;
    }
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPushMatrix();

    glColor3ub(254, 236, 55);
    glRotatef(rotationAngle, 0.0, 1.0, 0.0);

    // Objek utama (bola & kubus)
    glPushMatrix();
        glTranslatef(0.0f, 0.0f, 0.0f);
        glutWireSphere(10.0, 30, 30);
    glPopMatrix();

    glPushMatrix();
        glutWireCube(8.0);
    glPopMatrix();

    // Objek berputar melingkar
    for (int i = 0; i < objects; ++i)
    {
        float angle = (i * (360.0f / objects) * (PI / 180.0f)) + rotationAngle;
        float x = radius * cos(angle);
        float z = radius * sin(angle);

        // Tetrahedron
        glPushMatrix();
            glTranslatef(x, 0.0f, z);
            glutWireTetrahedron();
        glPopMatrix();

        // Dodecahedron
        glPushMatrix();
            glTranslatef(x + 12.0f, 4.0f, z + 12.0f);
            glutWireDodecahedron();
        glPopMatrix();

        // Icosahedron
        glPushMatrix();
            glTranslatef(x - 10.0f, -6.0f, z - 10.0f);
            glutWireIcosahedron();
        glPopMatrix();
    }

    // Ring kedua
    glPushMatrix();
        glRotatef(5.0, 1.0, 0.0, 0.5);
        for (int i = 0; i < objects; ++i)
        {
            float angle = (i * (360.0f / objects) * (PI / 180.0f)) - rotationAngle;
            float x = (radius + 15.0f) * cos(angle);
            float z = (radius + 15.0f) * sin(angle);

            glPushMatrix();
                glTranslatef(x, 0.0f, z);
                glutWireOctahedron();
            glPopMatrix();
        }
    glPopMatrix();

    glPopMatrix();
    glutSwapBuffers();

    // Rotasi animasi
    rotationAngle += 0.0001f;
    if (rotationAngle > 360.0f)
        rotationAngle -= 360.0f;
}

void init()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glClearColor(0.1, 0.1, 0.1, 1.0);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Polyhedra Model - Fixed Version");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutIdleFunc(display);

    glutMainLoop();
    return 0;
}

