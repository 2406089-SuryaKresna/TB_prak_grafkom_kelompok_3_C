#include <GL/glut.h>

// Struktur posisi 3D
struct Vector {
    float x, y, z;
    Vector(float x, float y, float z) : x(x), y(y), z(z) {}
};

// Posisi cahaya
GLfloat light_position[] = { 2.0, 2.0, 2.0, 1.0 };

// Kelas Cube
class Cube {
private:
    GLfloat angley = 0.0;
    Vector *pos;

public:
    Cube(Vector *position) : pos(position) {}

    void onTick() {
        angley += 0.01; // kecepatan rotasi
        if (angley > 360) angley -= 360;
    }

    void generate() {
        glPushMatrix();
        glTranslatef(pos->x, pos->y, pos->z);
        glRotatef(angley, 1.0, 1.0, 0.0);

        // Warna kubus abu-abu
        glColor3f(0.7, 0.7, 0.7);

        glBegin(GL_QUADS);

        // Muka depan
        glNormal3f(0.0, 0.0, 1.0);
        glVertex3f(-1.0, -1.0,  1.0);
        glVertex3f( 1.0, -1.0,  1.0);
        glVertex3f( 1.0,  1.0,  1.0);
        glVertex3f(-1.0,  1.0,  1.0);

        // Muka belakang
        glNormal3f(0.0, 0.0, -1.0);
        glVertex3f(-1.0, -1.0, -1.0);
        glVertex3f(-1.0,  1.0, -1.0);
        glVertex3f( 1.0,  1.0, -1.0);
        glVertex3f( 1.0, -1.0, -1.0);

        // Muka atas
        glNormal3f(0.0, 1.0, 0.0);
        glVertex3f(-1.0, 1.0, -1.0);
        glVertex3f(-1.0, 1.0,  1.0);
        glVertex3f( 1.0, 1.0,  1.0);
        glVertex3f( 1.0, 1.0, -1.0);

        // Muka bawah
        glNormal3f(0.0, -1.0, 0.0);
        glVertex3f(-1.0, -1.0, -1.0);
        glVertex3f( 1.0, -1.0, -1.0);
        glVertex3f( 1.0, -1.0,  1.0);
        glVertex3f(-1.0, -1.0,  1.0);

        // Muka kanan
        glNormal3f(1.0, 0.0, 0.0);
        glVertex3f(1.0, -1.0, -1.0);
        glVertex3f(1.0,  1.0, -1.0);
        glVertex3f(1.0,  1.0,  1.0);
        glVertex3f(1.0, -1.0,  1.0);

        // Muka kiri
        glNormal3f(-1.0, 0.0, 0.0);
        glVertex3f(-1.0, -1.0, -1.0);
        glVertex3f(-1.0, -1.0,  1.0);
        glVertex3f(-1.0,  1.0,  1.0);
        glVertex3f(-1.0,  1.0, -1.0);

        glEnd();
        glPopMatrix();
    }
};

// Objek kubus global
Cube *object;

// Fungsi idle (rotasi otomatis)
void idle() {
    object->onTick();
    glutPostRedisplay();
}

// Fungsi display utama
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Kamera
    gluLookAt(4.0, 4.0, 8.0,
              0.0, 0.0, 0.0,
              0.0, 1.0, 0.0);

    // Garis posisi cahaya (merah)
    glDisable(GL_LIGHTING);
    glBegin(GL_LINES);
        glColor3f(0.7, 0.7, 0.7);
        glVertex3f(0.0, 0.0, 0.0);
        glVertex3f(light_position[0], light_position[1], light_position[2]);
    glEnd();
    glEnable(GL_LIGHTING);

    // Set posisi cahaya
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    // Gambar kubus
    object->generate();

    glutSwapBuffers();
}

// Fungsi reshape
void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / (float)h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 1.0, 50.0);
    glMatrixMode(GL_MODELVIEW);
}

// Kontrol cahaya (WASDQE)
void myKeyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'a': light_position[0] -= 0.2; break;
        case 'd': light_position[0] += 0.2; break;
        case 'w': light_position[1] += 0.2; break;
        case 's': light_position[1] -= 0.2; break;
        case 'q': light_position[2] -= 0.2; break;
        case 'e': light_position[2] += 0.2; break;
    }
    glutPostRedisplay();
}

// Inisialisasi pencahayaan
void initSimulation() {
    GLfloat light_ambient[]  = { 0.2, 0.2, 0.2, 1.0 };
    GLfloat light_diffuse[]  = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat light_specular[] = { 1.0, 1.0, 1.0, 1.0 };

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    glLightfv(GL_LIGHT0, GL_AMBIENT,  light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    glShadeModel(GL_SMOOTH);
    glClearColor(0.0, 0.0, 0.0, 1.0);

    object = new Cube(new Vector(0.0, 0.0, 0.0));
}

// Main program
int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Solid Cube (Grey) With Light");

    initSimulation();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(myKeyboard);
    glutMainLoop();
    return 0;
}

