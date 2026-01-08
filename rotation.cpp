#include <gl/glut.h>

void display()
{
	glClear(GL_COLOR_BUFFER_BIT);
	glColor3f(0.0, 0.0, 0.5);
	glRotatef(15.0, 0, 0, 1.0);
	//(xPos, yPos, 1.0);
	glRecti(-10.0, -10.0, 10.0, 10.0);
	glFlush();
	
}

void makecube()
{
	glRecti(-10, -10, 10, 10);
}

void mykeyboard(unsigned char key, int x, int y)
{
	switch(key)
	{
		case 'r':
			glutPostRedisplay();
			break;
	}
	
}

void myinit(const char *title)
{
	glutCreateWindow(title);
	glutDisplayFunc(display);
	glutKeyboardFunc(mykeyboard);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-50.0, 50.0, -50.0, 50.0);
	glMatrixMode(GL_MODELVIEW);
	glClearColor(1.0, 1.0, 1.0, 1.0);
	glColor3f(0.0, 0.0, 0.0);
}

int main(int argc, char **argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(400, 400);
	glutInitWindowPosition(100, 100);
	myinit("code 3 - happyyy rotationnnn");
	glutDisplayFunc(display);
	glutKeyboardFunc(mykeyboard);
	makecube();
//	myinit(const char *title)
//	glFlush();
	glutMainLoop();
	return 0;
}

