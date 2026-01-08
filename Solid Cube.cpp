#include <GL/glut.h>
#include <math.h>
#include <stdbool.h>

float rotX = 0.0f, rotY = 0.0f;
int windowWidth = 800, windowHeight = 600;

// Posisi burung dewasa (mengikuti kursor)
float birdX = 0.0f, birdY = 0.0f, birdZ = -5.0f;

// Posisi anak burung (diam)
float babyX = 1.5f, babyY = 0.0f, babyZ = -5.0f;

// Status makan dan minum
bool isEating = false;
bool isDrinking = false;
bool isFeedingBaby = false;

float wingAngle = 0.0f;  // animasi kepakan sayap

// Fungsi menggambar burung (dewasa atau anak)
void drawBird(float size, bool isBaby) {
    // Badan
    glColor3f(1.0f, 0.8f, 0.0f);
    glPushMatrix();
    glScalef(1.5f * size, 1.0f * size, 0.8f * size);
    glutSolidSphere(0.5f, 20, 20);
    glPopMatrix();

    // Kepala
    glPushMatrix();
    glTranslatef(0.9f * size, 0.1f * size, 0.0f);
    glutSolidSphere(0.25f * size, 20, 20);

    // Mata hitam
    glColor3f(0, 0, 0);
    glPushMatrix();
    glTranslatef(0.1f * size, 0.1f * size, 0.18f * size);
    glutSolidSphere(0.05f * size, 10, 10);
    glPopMatrix();

    glPopMatrix();

    // Paruh
    glColor3f(1.0f, 0.5f, 0.0f);
    glPushMatrix();
    glTranslatef(1.1f * size, 0.0f, 0.0f);
    glRotatef(90, 0, 1, 0);
    glutSolidCone(0.1f * size, 0.3f * size, 10, 10);
    glPopMatrix();

    // Sayap dengan animasi kepakan
    glColor3f(1.0f, 0.6f, 0.0f);
    glPushMatrix();
    glTranslatef(-0.2f * size, 0.0f, 0.0f);
    glRotatef(sin(wingAngle) * 30, 0, 0, 1);
    glScalef(0.8f * size, 0.3f * size, 1.0f * size);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.2f * size, 0.0f, 0.0f);
    glRotatef(-sin(wingAngle) * 30, 0, 0, 1);
    glScalef(0.8f * size, 0.3f * size, 1.0f * size);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Jika baby, pakai warna lain sedikit
    if (isBaby) {
        glColor4f(1, 1, 1, 0.3f);
        glBegin(GL_LINES);
        glVertex3f(-0.5f * size, 0.5f * size, 0);
        glVertex3f(0.5f * size, -0.5f * size, 0);
        glVertex3f(0.5f * size, 0.5f * size, 0);
        glVertex3f(-0.5f * size, -0.5f * size, 0);
        glEnd();
    }
}

void drawTree(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    // Batang pohon
    glColor3f(0.55f, 0.27f, 0.07f);
    glPushMatrix();
    glScalef(0.3f, 2.0f, 0.3f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Daun pohon (bola hijau)
    glColor3f(0.0f, 0.5f, 0.0f);
    glTranslatef(0, 1.2f, 0);
    glutSolidSphere(0.8f, 20, 20);
    glPopMatrix();
}

void drawCloud(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(1, 1, 1);
    glutSolidSphere(0.6f, 20, 20);
    glTranslatef(0.5f, 0.2f, 0);
    glutSolidSphere(0.5f, 20, 20);
    glTranslatef(0.5f, -0.1f, 0);
    glutSolidSphere(0.7f, 20, 20);
    glPopMatrix();
}

// Fungsi untuk mendeteksi jarak burung dewasa dan anak burung
float distance(float x1, float y1, float z1, float x2, float y2, float z2) {
    float dx = x1 - x2;
    float dy = y1 - y2;
    float dz = z1 - z2;
    return sqrtf(dx*dx + dy*dy + dz*dz);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0, 0, 10, 0, 0, 0, 0, 1, 0);

    glRotatef(rotX, 1, 0, 0);
    glRotatef(rotY, 0, 1, 0);

    // Gambar pohon di kiri bawah
    drawTree(-3.0f, -2.0f, -5.0f);
    drawTree(-1.0f, -2.0f, -6.0f);

    // Gambar awan di atas kanan
    drawCloud(2.0f, 2.5f, -6.0f);
    drawCloud(3.5f, 2.8f, -5.0f);

    // Gambar anak burung
    glPushMatrix();
    glTranslatef(babyX, babyY, babyZ);
    drawBird(0.7f, true);
    glPopMatrix();

    // Gambar burung dewasa
    glPushMatrix();
    glTranslatef(birdX, birdY, birdZ);

    // Kalau sedang makan/minum, gerakkan sedikit naik turun
    if (isEating || isDrinking) {
        float bob = sin(wingAngle * 5) * 0.1f;
        glTranslatef(0, bob, 0);
    }

    drawBird(1.0f, false);
    glPopMatrix();

    // Kalau sedang memberi makan ke anak burung (dekat dan mode makan aktif)
    if (isFeedingBaby) {
        // Animasi sederhana: garis dari burung ke anak burung
        glColor3f(1.0f, 0.5f, 0.0f);
        glLineWidth(3);
        glBegin(GL_LINES);
        glVertex3f(birdX, birdY, birdZ);
        glVertex3f(babyX, babyY, babyZ);
        glEnd();
    }

    glutSwapBuffers();
}

void timer(int value) {
    wingAngle += 0.1f;

    float dist = distance(birdX, birdY, birdZ, babyX, babyY, babyZ);
    if (dist < 1.0f && isEating) {
        isFeedingBaby = true;
    } else {
        isFeedingBaby = false;
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'w': case 'W': rotX -= 5; break;
        case 's': case 'S': rotX += 5; break;
        case 'a': case 'A': rotY -= 5; break;
        case 'd': case 'D': rotY += 5; break;
        case 'm': case 'M': // makan toggle
            isEating = !isEating;
            if (isEating) isDrinking = false;
            break;
        case 'n': case 'N': // minum toggle
            isDrinking = !isDrinking;
            if (isDrinking) isEating = false;
            break;
        case 27: exit(0); break;  // ESC exit
    }
    glutPostRedisplay();
}

void passiveMotion(int x, int y) {
    birdX = ((float)x / windowWidth) * 6.0f - 3.0f;
    birdY = -(((float)y / windowHeight) * 4.5f - 2.25f);
}

void reshape(int w, int h) {
    windowWidth = w; windowHeight = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (float)w/h, 1.0, 50.0);
    glMatrixMode(GL_MODELVIEW);
}

void init() {
    glClearColor(0.6f, 0.9f, 1.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Burung Terbang dengan Pohon dan Awan");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutPassiveMotionFunc(passiveMotion);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}

