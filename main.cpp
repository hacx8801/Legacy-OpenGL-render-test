//
// Programming Assignment #3 CPSC4050/6050
//
//
/***************************************************************************/

/* C++ library includes */
#include <iostream>
#include <string>
#include <math.h>

/* include OpenGL libs */
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>   

#include "cube.hpp"

const short INIT_WIDTH = 800;
const short INIT_HEIGHT = 600;
// default fov of 100 degrees for perspective projection
const short FOV_DEFAULT = 120;
const short FOV_MAX = 175;
// place camera at this point in WC
const short INIT_XCAM = 0;
const short INIT_YCAM = 0;
const short INIT_ZCAM = 15;
// the camera starts looking at WC origin
const short INIT_XFOCUS = 0;
const short INIT_YFOCUS = 0;
const short INIT_ZFOCUS = 0;

// constants for doing object transform
const short TRANSLATE_STEP = 2;
const short CAMERA_STEP = 2;
const short FOV_STEP = 5;
const short ROTATE_STEP = 15;
const float SCALE_UP = 1.1;
const float SCALE_DOWN = 0.909;

using namespace std;

cube myCube1(10, vec3{1,0,0}, vec3{0,1,0}, vec3{0,0,1}, vec3{0,0,0});

int currentWidth = INIT_WIDTH;
int currentHeight = INIT_HEIGHT;
int windowHandle;
// perspective fov in degrees
float currentFov = FOV_DEFAULT;
bool isPerspective = true;

void drawCube();
void resetTransforms();
void rotateObject(float xRotate, float yRotate, float zRotate);
void scaleObject(float xOffset, float yOffset, float zOffset);
void setCamera(float xOffset, float yOffset, float zOffset, bool reset);
void setPerspective(float fovDesired);
void translateObject(float xOffset, float yOffset, float zOffset);
void updateView(bool toggle);

#define AXIS_LINE 200

void display(void)   
{
	// clear before redrawing
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// work with the modelview matrix to transform objects
	// differently as they are rendered.
	glMatrixMode(GL_MODELVIEW);

	// save the current transform matrix
	// includes whatever transformations have
	// been applied to the scene object
	glPushMatrix();
	// reset the transform so the axes are
	// always drawn in the middle of the scene.
	glLoadIdentity();
	glBegin(GL_LINES);
	glColor3f(1.0,0,0);	
        glVertex3f(-AXIS_LINE, 0,0);
		glVertex3f(AXIS_LINE, 0,0);
	glColor3f(0,1.0,0);	
        glVertex3f(0, -AXIS_LINE,0);
        glVertex3f(0, AXIS_LINE,0);
	glColor3f(0,1.0,1.0);	
        glVertex3f(0, 0,AXIS_LINE);
        glVertex3f(0, 0,-AXIS_LINE);
	glEnd();

	// restore the current transformations so
	// the object is drawn correctly.
	glPopMatrix();

	drawCube();

	// scene finished
	glutSwapBuffers();
}

void drawCube()
{
	const short NUM_FACES = 6;
	const short VERTEX_PER_FACE = 6;
	const float colors[NUM_FACES][3] = {{1,0,0},
										{0,1,0},
										{0,0,1},
										{0,1,1},
										{1,0,1},
										{1,1,0}};

	std::vector<vec3> vert = myCube1.getVertexList();

	// get the transform for the current
	// object and push/pop so it only applies for
	// positioning this cube
	float arr[16];
	myCube1.getObjTransform(arr);

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glMultMatrixf(arr);

	glShadeModel(GL_FLAT);
	glBegin(GL_TRIANGLES);

	// systematically assign a color to each face
	for(unsigned i = 0; i < NUM_FACES; i++)
	{
		for(unsigned j = 0; j < VERTEX_PER_FACE; j++)
		{
			glColor3f(colors[i][0], colors[i][1], colors[i][2]);
			glVertex3f(vert.at(NUM_FACES*i+j).x, vert.at(NUM_FACES*i+j).y, vert.at(NUM_FACES*i+j).z);
		}
	}
	glEnd();

	glPopMatrix();
}

void handleScreenResize(int newWidth, int newHeight)
{
	// update the (very safe and good practice)
	// global variables that represent the current
	// viewport window dimensions
	currentWidth = newWidth;
	currentHeight = newHeight;

	// keep the perspective matrix at the bottom
	// of the stack before applying the camera again
	glMatrixMode(GL_PROJECTION);

	// update the view so the aspect ratio
	// of the viewport matches the new window aspect ratio
	updateView(false);

	setCamera(0, 0, 0, false);

	glViewport(0, 0, newWidth, newHeight);
}

void initWindow()
{
    glClearColor(0.0,0.0,0.0,0.0);
	glShadeModel(GL_FLAT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glPushMatrix();

	updateView(false);

	setCamera(0, 0, 0, false);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

}

void keyboard(unsigned char key, int x, int y)  
{
	#define ESCAPE_KEY 27

	switch (key)
	{
		case 't':
			// toggle view mode between orthographic and perspective
			cout << "Toggled camera mode\n";
			updateView(true);
			break;
		case 's':
		{
			cout << "Move camera farther\n";
			// move the camera a fixed distance forward along the z-axis
			// in the world coordinate system. From the viewer's perspective,
			// this moves the scene backward
			setCamera(0, 0, CAMERA_STEP, false);
			break;
		}
		case 'w':
		{
			cout << "Move camera closer\n";
			// move the camera a fixed distance forward along the z-axis
			// in the world coordinate system. From the viewer's perspective,
			// this moves the scene backward
			setCamera(0, 0, -CAMERA_STEP, false);
			break;
		}
		case 'a':
		{
			cout << "Move camera left\n";
			// move the camera a fixed distance forward along the z-axis
			// in the world coordinate system. From the viewer's perspective,
			// this moves the scene backward
			setCamera(-CAMERA_STEP, 0, 0, false);
			break;
		}
		case 'd':
		{
			cout << "Move camera right\n";
			// move the camera a fixed distance forward along the z-axis
			// in the world coordinate system. From the viewer's perspective,
			// this moves the scene backward
			setCamera(CAMERA_STEP, 0, 0, false);
			break;
		}
		case 'q':
		{
			cout << "Move camera up\n";
			// move the camera a fixed distance forward along the z-axis
			// in the world coordinate system. From the viewer's perspective,
			// this moves the scene backward
			setCamera(0, CAMERA_STEP, 0, false);
			break;
		}
		case 'e':
		{
			cout << "Move camera down\n";
			// move the camera a fixed distance forward along the z-axis
			// in the world coordinate system. From the viewer's perspective,
			// this moves the scene backward
			setCamera(0, -CAMERA_STEP, 0, false);
			break;
		}
		case 'k':
		{
			cout << "Move object closer\n";
			// move the object up the z axis toward the origin
			translateObject(0,0,TRANSLATE_STEP);
			break;
		}
		case 'i':
		{
			cout << "Move object away\n";
			// move the object down the z axis away from the origin
			translateObject(0,0,-TRANSLATE_STEP);
			break;
		}
		case 'j':
		{
			cout << "Move object left\n";
			// move the object down the x axis left of the origin
			translateObject(-TRANSLATE_STEP,0,0);
			break;
		}
		case 'l':
		{
			cout << "Move object right\n";
			// move the object up the x axis right of the origin
			translateObject(TRANSLATE_STEP,0,0);
			break;
		}
		case 'u':
		{
			cout << "Move object up\n";
			// move the object up the y axis above the origin
			translateObject(0,TRANSLATE_STEP,0);
			break;
		}
		case 'o':
		{
			cout << "Move object down\n";
			// move the object down the y axis below the origin
			translateObject(0,-TRANSLATE_STEP,0);
			break;
		}
		case 'm':
		{
			// rotate CCW with respect to x-axis
			cout << "Rotate anticlockwise about x-axis\n";
			rotateObject(-ROTATE_STEP, 0, 0);
			break;
		}
		case ',':
		{
			// rotate CCW with respect to y-axis
			cout << "Rotate anticlockwise about y-axis\n";
			rotateObject(0, ROTATE_STEP, 0);
			break;
		}
		case '.':
		{
			// rotate CCW with respect to z-axis
			cout << "Rotate anticlockwise about z-axis\n";
			rotateObject(0, 0, ROTATE_STEP);
			break;
		}
		case '0':
		{
			// scale up along x-axis
			cout << "Scale up x-axis\n";
			scaleObject(SCALE_UP, 1, 1);
			break;
		}
		case 'p':
		{
			// scale up down x-axis
			cout << "Scale down x-axis\n";
			scaleObject(SCALE_DOWN, 1, 1);
			break;
		}
		case '-':
		{
			// scale up along y-axis
			cout << "Scale up y-axis\n";
			scaleObject(1, SCALE_UP, 1);
			break;
		}
		case '[':
		{
			// scale down along y-axis
			cout << "Scale down y-axis\n";
			scaleObject(1, SCALE_DOWN, 1);
			break;
		}
		case '=':
		{
			// scale up along z-axis
			cout << "Scale up z-axis\n";
			scaleObject(1, 1, SCALE_UP);
			break;
		}
		case ']':
		{
			// scale down along z-axis
			cout << "Scale down z-axis\n";
			scaleObject(1, 1, SCALE_DOWN);
			break;
		}
		case 'r':
		{
			// Reset all object and camera transformations
			cout << "Transformations and FOV reset!\n";
			resetTransforms();
			break;
		}
		case 'z':
		{
			// decrease the fov if not at minimum already
			if ((currentFov - FOV_STEP) > 0)
			{
				currentFov -= FOV_STEP;
				cout << "FOV decreased to " << currentFov << endl;
				updateView(false);
			}
			else
			{
				cout << "FOV already at minimum of " << currentFov << endl;
			}
			
			break;
		}
		case 'x':
		{
			// increase the fov if not at max already
			if ((currentFov + FOV_STEP) <= FOV_MAX)
			{
				currentFov += FOV_STEP;
				cout << "FOV increased to " << currentFov << endl;
				updateView(false);
			}
			else
			{
				cout << "FOV already at maximum of " << currentFov << endl;
			}

			break;
		}
		case ESCAPE_KEY:
		{
			cout << "Goodbye!\n";
			glutDestroyWindow(windowHandle);
			exit(0);
			break;
		}
		default:
		{
			break;
		}
	}
}

void resetTransforms()
{
	// all transforms in this scene are done by multiplying
	// the GL_MODELVIEW matrix appropriately and globally since
	// the scene only has a single object at a time

	// since the camera transform is in the GL_PROJECTION
	// matrix, all we need to do is clear GL_MODELVIEW to reset
	// everything

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	// reset the fov and update the projection
	currentFov = FOV_DEFAULT;
	// if the current display is orthographic,
	// reset to perspective
	updateView(!isPerspective);

	setCamera(0, 0, 0, true);

}

void rotateObject(float xRotate, float yRotate, float zRotate)
{
	// make sure we operate on the modelview matrix
	glMatrixMode(GL_MODELVIEW);

	GLfloat currentMatrix[16];
	glGetFloatv(GL_MODELVIEW_MATRIX, currentMatrix);

	// clear the current modelview matrix we just stored
	glLoadIdentity();

	// we want to left-multiply the old transform with the
	// new rotation, but dont want to write code for that
	// because it's hard.

	// load the matrix for the transform we want
	if (xRotate != 0)
	{
		glRotatef(xRotate, 1, 0, 0);
	}
	if (yRotate != 0)
	{
		glRotatef(yRotate, 0, 1, 0);
	}
	if (zRotate != 0)
	{
		glRotatef(zRotate, 0, 0, 1);
	}

	// make opengl right-multiply the transform by the old
	// modelview matrix, getting what we want:
	glMultMatrixf(currentMatrix);
}

void scaleObject(float xOffset, float yOffset, float zOffset)
{
	// make sure we operate on the modelview matrix
	glMatrixMode(GL_MODELVIEW);

	GLfloat currentMatrix[16];
	glGetFloatv(GL_MODELVIEW_MATRIX, currentMatrix);

	// clear the current modelview matrix we just stored
	glLoadIdentity();

	// we want to left-multiply the old transform with the
	// new scale, but dont want to write code for that
	// because it's hard.

	// load the matrix for the transform we want
	glScalef(xOffset, yOffset, zOffset);

	// make opengl right-multiply the transform by the old
	// modelview matrix, getting what we want:
	glMultMatrixf(currentMatrix);
}

void setCamera(float xOffset, float yOffset, float zOffset, bool reset)
{
	glMatrixMode(GL_PROJECTION);
	// clear the top matrix with the
	// old camera transform in it
	glPopMatrix();
	// make a new copy of the original
	// projection matrix saved before
	// the old camera was added to it.
	glPushMatrix();

	// set initial camera position
	static float xPos = INIT_XCAM;
	static float yPos = INIT_YCAM;
	static float zPos = INIT_ZCAM;
	static float xFocus = INIT_XFOCUS;
	static float yFocus = INIT_YFOCUS;
	static float zFocus = INIT_XFOCUS;

	// if the camera is being reset, skip adding any offset
	if(reset)
	{
		// restore the original camera state
		xPos = INIT_XCAM;
		yPos = INIT_YCAM;
		zPos = INIT_ZCAM;
		xFocus = INIT_XFOCUS;
		yFocus = INIT_YFOCUS;
		zFocus = INIT_XFOCUS;
	}
	else
	{
		// add offset values to current camera WC
		xPos += xOffset;
		yPos += yOffset;
		zPos += zOffset;
		xFocus +=xOffset;
		yFocus +=yOffset;
		zFocus +=zOffset;
	}

	// apply camera transformation 
	gluLookAt(xPos,yPos,zPos,xFocus,yFocus,zFocus,0,1,0);
}

void setOrthographic()
{
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glLoadIdentity();

	// we want left, right, bottom, and top
	// of the near plane to be proportional
	// to the viewport, but they dont need to be that big.
	#define SCALE_FACTOR 20
	#define VIEW_DIST 500
	
	float top = (float)currentHeight / (2 * SCALE_FACTOR);
	float bottom = -top;
	float right = (float)currentWidth / (2 * SCALE_FACTOR);
	float left = -right;
	float near = 1;

	float far = near + VIEW_DIST;

	glOrtho(left, right, bottom, top, near, far);
	glPushMatrix();

	#undef SCALE_FACTOR
	#undef VIEW_DIST
}

void setPerspective(float fovDesired)
{
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glLoadIdentity();
	// we want left, right, bottom, and top
	// of the near plane to be proportional
	// to the viewport, but they dont need to be that big.
	#define SCALE_FACTOR 100
	#define VIEW_DIST 500

	/* 
	 *	note to author: THESE TINY LITTLE NUMBERS DEFINE
	 * 	THE _NEAR_ PLANE OF A _FRUSTUM_ STOP THINKING ABOUT IT
	 */

	// use the current viewport width and height
	// to derive the new near clipping plane dimensions.
	float top = (float)currentHeight / (2 * SCALE_FACTOR);
	float bottom = -top;
	float right = (float)currentWidth / (2 * SCALE_FACTOR);
	float left = -right;

	// find the distance of the near clipping plane from
	// the camera to keep the FOV (in degrees) we want
	// after changing the other bounds of the near
	// plane to preserve the aspect ratio.
	float near = top / tan((fovDesired*M_PI) / (180.0 * 2));
	float far = near + VIEW_DIST;

	// set the new perspective view
	glFrustum(left, right, bottom, top, near, far);
	glPushMatrix();

	#undef SCALE_FACTOR
	#undef VIEW_DIST
}

void translateObject(float xOffset, float yOffset, float zOffset)
{
	// make sure we operate on the modelview matrix
	glMatrixMode(GL_MODELVIEW);

	GLfloat currentMatrix[16];
	glGetFloatv(GL_MODELVIEW_MATRIX, currentMatrix);

	// clear the current modelview matrix we just stored
	glLoadIdentity();

	// we want to left-multiply the old transform with the
	// new translation, but dont want to write code for that
	// because it's hard.

	// load the matrix for the transform we want
	glTranslatef(xOffset, yOffset, zOffset);

	// make opengl right-multiply the transform by the old
	// modelview matrix, getting what we want:
	glMultMatrixf(currentMatrix);
}

void updateView(bool toggle)
{	

	// switch the projection type when updateView
	// has been told to toggle
	if(toggle) isPerspective = !isPerspective;

	if(isPerspective)
	{
		setPerspective(currentFov);
		isPerspective = true;
	}
	else
	{
		setOrthographic();
		isPerspective = false;
	}

	setCamera(0, 0, 0, false);
}

int main (int argc, char *argv[])
{
	glutInit(&argc, argv); 
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH); 
	glutInitWindowSize(INIT_WIDTH, INIT_HEIGHT); 
	windowHandle = glutCreateWindow("CPSC 4050: Assignment#03");
	glutDisplayFunc(display);  
	glutIdleFunc(display);
	glutKeyboardFunc(keyboard);
	glutReshapeFunc(handleScreenResize);
	initWindow();				       
	glEnable(GL_DEPTH_TEST);
	
	glutMainLoop();
}
